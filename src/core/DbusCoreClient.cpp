#include "DbusCoreClient.h"

#include <QDBusError>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>
#include <QDBusVariant>
#include <utility>

#include "JsonCodec.h"

namespace scqt {

namespace {

const QString kServiceName = QStringLiteral("org.sparklecubes.Service");
const QString kObjectPath = QStringLiteral("/org/sparklecubes/Service");
const QString kInterfaceName = QStringLiteral("org.sparklecubes.Service");

CoreResult<QJsonValue> errorResult(const QString &error) {
    CoreResult<QJsonValue> result;
    result.error = error;
    return result;
}

} // namespace

DbusCoreClient::DbusCoreClient(QObject *parent)
    : CoreClient(parent)
    , bus_(QDBusConnection::sessionBus())
{
    bus_.connect(
        kServiceName,
        kObjectPath,
        kInterfaceName,
        QStringLiteral("OperationFinished"),
        this,
        SLOT(handleOperationFinished(QString, QString))
    );
    bus_.connect(
        kServiceName,
        kObjectPath,
        kInterfaceName,
        QStringLiteral("Warning"),
        this,
        SLOT(handleWarning(QString, QString, QString))
    );

    watcher_ = new QDBusServiceWatcher(
        kServiceName,
        bus_,
        QDBusServiceWatcher::WatchForRegistration
            | QDBusServiceWatcher::WatchForUnregistration,
        this
    );
    connect(
        watcher_,
        &QDBusServiceWatcher::serviceRegistered,
        this,
        [this](const QString &) { fetchServiceVersion(); }
    );
    connect(
        watcher_,
        &QDBusServiceWatcher::serviceUnregistered,
        this,
        [this](const QString &) {
            failPendingOperations(QStringLiteral("Core 服务已断开"));
        }
    );

    fetchServiceVersion();
}

QString DbusCoreClient::coreVersion() const {
    return serviceVersion_;
}

void DbusCoreClient::fetchServiceVersion() {
    QDBusMessage message = QDBusMessage::createMethodCall(
        kServiceName,
        kObjectPath,
        QStringLiteral("org.freedesktop.DBus.Properties"),
        QStringLiteral("Get")
    );
    message << kInterfaceName << QStringLiteral("ServiceVersion");
    const QDBusPendingCall pending = bus_.asyncCall(message);
    auto *watcher = new QDBusPendingCallWatcher(pending, this);
    connect(
        watcher,
        &QDBusPendingCallWatcher::finished,
        this,
        [this](QDBusPendingCallWatcher *self) {
            self->deleteLater();
            const QDBusPendingReply<QDBusVariant> reply = *self;
            if (reply.isError()) {
                return;
            }
            const QString version = reply.value().variant().toString();
            if (!version.isEmpty() && version != serviceVersion_) {
                serviceVersion_ = version;
                emit coreVersionChanged();
            }
        }
    );
}

void DbusCoreClient::callJsonMethod(
    const QString &method,
    const QVariantList &arguments,
    ObjectCallback callback
) {
    QDBusMessage message = QDBusMessage::createMethodCall(
        kServiceName,
        kObjectPath,
        kInterfaceName,
        method
    );
    message.setArguments(arguments);
    const QDBusPendingCall pending = bus_.asyncCall(message);
    auto *watcher = new QDBusPendingCallWatcher(pending, this);
    connect(
        watcher,
        &QDBusPendingCallWatcher::finished,
        this,
        [callback = std::move(callback)](QDBusPendingCallWatcher *self) {
            self->deleteLater();
            const QDBusPendingReply<QString> reply = *self;
            if (reply.isError()) {
                callback({}, reply.error().message());
                return;
            }
            QJsonObject object;
            QString parseError;
            if (!json::parseObject(reply.value(), &object, &parseError)) {
                callback({}, parseError);
                return;
            }
            callback(object, {});
        }
    );
}

void DbusCoreClient::queryEnvelope(
    const QString &method,
    const QVariantList &arguments,
    EnvelopeCallback callback
) {
    callJsonMethod(
        method,
        arguments,
        [callback = std::move(callback)](
            const QJsonObject &object,
            const QString &transportError
        ) {
            if (!transportError.isEmpty()) {
                callback(errorResult(transportError));
                return;
            }
            callback(json::envelope(object));
        }
    );
}

void DbusCoreClient::startOperation(
    const QString &method,
    const QVariantList &arguments,
    EnvelopeCallback callback
) {
    callJsonMethod(
        method,
        arguments,
        [this, callback = std::move(callback)](
            const QJsonObject &object,
            const QString &transportError
        ) {
            if (!transportError.isEmpty()) {
                callback(errorResult(transportError));
                return;
            }
            const QString startError = json::errorField(object);
            if (!startError.isEmpty()) {
                callback(errorResult(startError));
                return;
            }
            const QString operationId =
                object.value(QStringLiteral("operation_id")).toString();
            if (operationId.isEmpty()) {
                callback(errorResult(QStringLiteral("Core 未返回操作 ID")));
                return;
            }
            waitForOperation(operationId, callback);
        }
    );
}

void DbusCoreClient::waitForOperation(
    const QString &operationId,
    EnvelopeCallback callback
) {
    pendingOperations_.insert(operationId, callback);
    callJsonMethod(
        QStringLiteral("GetOperation"),
        {operationId},
        [this, operationId](const QJsonObject &object, const QString &error) {
            if (!pendingOperations_.contains(operationId)) {
                return;
            }
            if (!error.isEmpty()) {
                auto pending = pendingOperations_.take(operationId);
                pending(errorResult(error));
                return;
            }
            const QString state = object.value(QStringLiteral("state")).toString();
            if (state == QStringLiteral("finished")) {
                auto pending = pendingOperations_.take(operationId);
                const QJsonObject resultObject =
                    object.value(QStringLiteral("result")).toObject();
                CoreResult<QJsonValue> result;
                result.data = resultObject.value(QStringLiteral("data"));
                result.error = json::errorField(resultObject);
                pending(result);
            } else if (state == QStringLiteral("unknown")) {
                auto pending = pendingOperations_.take(operationId);
                pending(errorResult(
                    QStringLiteral("未知操作：%1").arg(operationId)
                ));
            }
        }
    );
}

void DbusCoreClient::failPendingOperations(const QString &error) {
    const auto pending = std::exchange(pendingOperations_, {});
    for (const auto &callback : pending) {
        if (callback) {
            callback(errorResult(error));
        }
    }
}

void DbusCoreClient::handleOperationFinished(
    const QString &operationId,
    const QString &resultJson
) {
    if (!pendingOperations_.contains(operationId)) {
        return;
    }
    auto callback = pendingOperations_.take(operationId);
    if (!callback) {
        return;
    }
    QJsonObject object;
    QString parseError;
    if (!json::parseObject(resultJson, &object, &parseError)) {
        callback(errorResult(parseError));
        return;
    }
    CoreResult<QJsonValue> result;
    result.data = object.value(QStringLiteral("data"));
    result.error = json::errorField(object);
    callback(result);
}

void DbusCoreClient::handleWarning(
    const QString &source,
    const QString &operation,
    const QString &message
) {
    emit warningReceived(source, operation, message);
}

void DbusCoreClient::loadPlugins(StringListCallback callback) {
    queryEnvelope(
        QStringLiteral("LoadPlugins"),
        {},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseStringList(result));
        }
    );
}

void DbusCoreClient::reloadProviders(StringListCallback callback) {
    queryEnvelope(
        QStringLiteral("ReloadProviders"),
        {},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseStringList(result));
        }
    );
}

void DbusCoreClient::listSources(StringListCallback callback) {
    queryEnvelope(
        QStringLiteral("ListSources"),
        {},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseStringList(result));
        }
    );
}

void DbusCoreClient::refreshPackages(PackageListCallback callback) {
    queryEnvelope(
        QStringLiteral("RefreshPackages"),
        {},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parsePackages(result));
        }
    );
}

void DbusCoreClient::refreshUpdates(UpdateListCallback callback) {
    queryEnvelope(
        QStringLiteral("RefreshUpdates"),
        {},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseUpdates(result));
        }
    );
}

void DbusCoreClient::searchPackages(
    const QString &query,
    const QString &source,
    PackageListCallback callback
) {
    queryEnvelope(
        QStringLiteral("SearchPackages"),
        {query, source},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parsePackages(result));
        }
    );
}

void DbusCoreClient::resolvePackage(
    const QString &packageId,
    const QString &source,
    OptionalPackageCallback callback
) {
    queryEnvelope(
        QStringLiteral("ResolvePackage"),
        {packageId, source},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseOptionalPackage(result));
        }
    );
}

void DbusCoreClient::install(
    const QString &packageId,
    const QString &source,
    StringListCallback callback
) {
    startOperation(
        QStringLiteral("Install"),
        {packageId, source},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseStringList(result));
        }
    );
}

void DbusCoreClient::uninstall(
    const QString &packageId,
    const QString &source,
    StringListCallback callback
) {
    startOperation(
        QStringLiteral("Uninstall"),
        {packageId, source},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseStringList(result));
        }
    );
}

void DbusCoreClient::applyUpdates(
    const QStringList &exclude,
    StringListCallback callback
) {
    Q_UNUSED(exclude);
    CoreResult<QStringList> result;
    result.error = QStringLiteral(
        "Core D-Bus 服务尚未提供批量更新接口"
    );
    callback(result);
}

void DbusCoreClient::listPlugins(PluginListCallback callback) {
    queryEnvelope(
        QStringLiteral("ListPlugins"),
        {},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parsePlugins(result));
        }
    );
}

void DbusCoreClient::installPlugin(
    const QString &pluginId,
    OptionalRecordCallback callback
) {
    startOperation(
        QStringLiteral("InstallPlugin"),
        {pluginId},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseOptionalRecord(result));
        }
    );
}

void DbusCoreClient::installPluginFromUrl(
    const QString &url,
    const QString &sha256,
    bool confirmed,
    const QString &name,
    OptionalRecordCallback callback
) {
    startOperation(
        QStringLiteral("InstallPluginFromUrl"),
        {url, sha256, confirmed, name},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseOptionalRecord(result));
        }
    );
}

void DbusCoreClient::uninstallPlugin(
    const QString &pluginId,
    BoolCallback callback
) {
    startOperation(
        QStringLiteral("UninstallPlugin"),
        {pluginId},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseBool(result));
        }
    );
}

void DbusCoreClient::reloadPlugins(
    const QString &pluginId,
    StringListCallback callback
) {
    queryEnvelope(
        QStringLiteral("ReloadPlugins"),
        {pluginId},
        [callback = std::move(callback)](const CoreResult<QJsonValue> &result) {
            callback(json::parseStringList(result));
        }
    );
}

} // namespace scqt
