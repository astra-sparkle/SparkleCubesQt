#include "JsonCodec.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>

namespace scqt::json {

namespace {

QString stringValue(const QJsonObject &object, const char *key) {
    const QJsonValue value = object.value(QLatin1String(key));
    return value.isString() ? value.toString() : QString();
}

std::optional<qint64> optionalSize(const QJsonObject &object, const char *key) {
    const QJsonValue value = object.value(QLatin1String(key));
    if (!value.isDouble()) {
        return std::nullopt;
    }
    return static_cast<qint64>(value.toDouble());
}

QStringList stringListValue(const QJsonObject &object, const char *key) {
    QStringList values;
    const QJsonValue value = object.value(QLatin1String(key));
    if (!value.isArray()) {
        return values;
    }
    for (const QJsonValue &entry : value.toArray()) {
        if (entry.isString()) {
            values.append(entry.toString());
        }
    }
    return values;
}

template <typename T, typename Mapper>
CoreResult<QVector<T>> parseArray(
    const CoreResult<QJsonValue> &envelope,
    Mapper mapper
) {
    CoreResult<QVector<T>> result;
    result.error = envelope.error;
    if (!envelope.data.isArray()) {
        if (envelope.data.isNull() || envelope.data.isUndefined()) {
            return result;
        }
        if (result.error.isEmpty()) {
            result.error = QStringLiteral("Core 返回的数据不是数组");
        }
        return result;
    }
    for (const QJsonValue &entry : envelope.data.toArray()) {
        if (!entry.isObject()) {
            continue;
        }
        result.data.append(mapper(entry.toObject()));
    }
    return result;
}

} // namespace

bool parseObject(const QString &payload, QJsonObject *object, QString *error) {
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(
        payload.toUtf8(),
        &parseError
    );
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        if (error != nullptr) {
            *error = QStringLiteral("Core 返回了无效的 JSON：%1")
                         .arg(parseError.errorString());
        }
        return false;
    }
    if (object != nullptr) {
        *object = document.object();
    }
    return true;
}

QString errorField(const QJsonObject &object) {
    const QJsonValue value = object.value(QStringLiteral("error"));
    if (value.isNull() || value.isUndefined()) {
        return {};
    }
    return value.isString() ? value.toString() : value.toVariant().toString();
}

CoreResult<QJsonValue> envelope(const QJsonObject &object) {
    CoreResult<QJsonValue> result;
    result.data = object.value(QStringLiteral("data"));
    result.error = errorField(object);
    return result;
}

CoreResult<QStringList> parseStringList(const CoreResult<QJsonValue> &envelope) {
    CoreResult<QStringList> result;
    result.error = envelope.error;
    if (envelope.data.isNull() || envelope.data.isUndefined()) {
        return result;
    }
    if (!envelope.data.isArray()) {
        if (result.error.isEmpty()) {
            result.error = QStringLiteral("Core 返回的数据不是数组");
        }
        return result;
    }
    for (const QJsonValue &entry : envelope.data.toArray()) {
        if (entry.isString()) {
            result.data.append(entry.toString());
        }
    }
    return result;
}

CoreResult<QVector<Package>> parsePackages(
    const CoreResult<QJsonValue> &envelope
) {
    return parseArray<Package>(envelope, packageFromJson);
}

CoreResult<QVector<UpdateItem>> parseUpdates(
    const CoreResult<QJsonValue> &envelope
) {
    return parseArray<UpdateItem>(envelope, updateFromJson);
}

CoreResult<QVector<BackendStatus>> parsePlugins(
    const CoreResult<QJsonValue> &envelope
) {
    return parseArray<BackendStatus>(envelope, statusFromJson);
}

CoreResult<std::optional<Package>> parseOptionalPackage(
    const CoreResult<QJsonValue> &envelope
) {
    CoreResult<std::optional<Package>> result;
    result.error = envelope.error;
    if (envelope.data.isNull() || envelope.data.isUndefined()) {
        return result;
    }
    if (!envelope.data.isObject()) {
        if (result.error.isEmpty()) {
            result.error = QStringLiteral("Core 返回的软件包数据格式错误");
        }
        return result;
    }
    result.data = packageFromJson(envelope.data.toObject());
    return result;
}

CoreResult<std::optional<BackendRecord>> parseOptionalRecord(
    const CoreResult<QJsonValue> &envelope
) {
    CoreResult<std::optional<BackendRecord>> result;
    result.error = envelope.error;
    if (envelope.data.isNull() || envelope.data.isUndefined()) {
        return result;
    }
    if (!envelope.data.isObject()) {
        if (result.error.isEmpty()) {
            result.error = QStringLiteral("Core 返回的插件数据格式错误");
        }
        return result;
    }
    result.data = recordFromJson(envelope.data.toObject());
    return result;
}

CoreResult<bool> parseBool(const CoreResult<QJsonValue> &envelope) {
    CoreResult<bool> result;
    result.error = envelope.error;
    if (envelope.data.isBool()) {
        result.data = envelope.data.toBool();
    } else if (!envelope.data.isNull() && !envelope.data.isUndefined()) {
        if (result.error.isEmpty()) {
            result.error = QStringLiteral("Core 返回的布尔值格式错误");
        }
    }
    return result;
}

Package packageFromJson(const QJsonObject &object) {
    Package package;
    package.id = stringValue(object, "id");
    package.name = stringValue(object, "name");
    package.version = stringValue(object, "version");
    package.source = stringValue(object, "source");
    package.description = stringValue(object, "description");
    package.installSize = optionalSize(object, "install_size");
    package.downloadSize = optionalSize(object, "download_size");
    package.author = stringValue(object, "author");
    package.lastUpdate = stringValue(object, "last_update");
    package.sourceWarning = stringValue(object, "source_warning");
    return package;
}

UpdateItem updateFromJson(const QJsonObject &object) {
    UpdateItem item;
    item.packageId = stringValue(object, "package_id");
    item.name = stringValue(object, "name");
    item.oldVersion = stringValue(object, "old_version");
    item.newVersion = stringValue(object, "new_version");
    item.source = stringValue(object, "source");
    item.downloadSize = optionalSize(object, "download_size");
    return item;
}

BackendStatus statusFromJson(const QJsonObject &object) {
    BackendStatus status;
    status.id = stringValue(object, "id");
    status.name = stringValue(object, "name");
    status.description = stringValue(object, "description");
    status.repository = stringValue(object, "repository");
    status.version = stringValue(object, "version");
    status.kind = stringValue(object, "kind");
    status.installedVersion = stringValue(object, "installed_version");
    status.compatible = object.value(QStringLiteral("compatible")).toBool(false);
    status.installable = object.value(QStringLiteral("installable")).toBool(false);
    status.reason = stringValue(object, "reason");
    status.role = object.value(QStringLiteral("role"))
                      .toString(QStringLiteral("backend"));
    status.features = stringListValue(object, "features");
    return status;
}

BackendRecord recordFromJson(const QJsonObject &object) {
    BackendRecord record;
    record.id = stringValue(object, "id");
    record.name = stringValue(object, "name");
    record.version = stringValue(object, "version");
    record.entrypoint = stringValue(object, "entrypoint");
    record.repository = stringValue(object, "repository");
    record.path = stringValue(object, "path");
    record.installedAt = stringValue(object, "installed_at");
    record.kind = object.value(QStringLiteral("kind"))
                      .toString(QStringLiteral("third_party"));
    record.role = object.value(QStringLiteral("role"))
                      .toString(QStringLiteral("backend"));
    record.features = stringListValue(object, "features");
    return record;
}

} // namespace scqt::json
