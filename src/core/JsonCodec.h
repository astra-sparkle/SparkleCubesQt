#pragma once

#include <QJsonObject>
#include <QJsonValue>
#include <QString>

#include "Types.h"

namespace scqt::json {

bool parseObject(const QString &payload, QJsonObject *object, QString *error);
QString errorField(const QJsonObject &object);
CoreResult<QJsonValue> envelope(const QJsonObject &object);

CoreResult<QStringList> parseStringList(const CoreResult<QJsonValue> &envelope);
CoreResult<QVector<Package>> parsePackages(
    const CoreResult<QJsonValue> &envelope
);
CoreResult<QVector<UpdateItem>> parseUpdates(
    const CoreResult<QJsonValue> &envelope
);
CoreResult<QVector<BackendStatus>> parsePlugins(
    const CoreResult<QJsonValue> &envelope
);
CoreResult<std::optional<Package>> parseOptionalPackage(
    const CoreResult<QJsonValue> &envelope
);
CoreResult<std::optional<BackendRecord>> parseOptionalRecord(
    const CoreResult<QJsonValue> &envelope
);
CoreResult<bool> parseBool(const CoreResult<QJsonValue> &envelope);

Package packageFromJson(const QJsonObject &object);
UpdateItem updateFromJson(const QJsonObject &object);
BackendStatus statusFromJson(const QJsonObject &object);
BackendRecord recordFromJson(const QJsonObject &object);

} // namespace scqt::json
