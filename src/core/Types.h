#pragma once

#include <QString>
#include <QStringList>
#include <QVector>
#include <optional>

namespace scqt {

template <typename T>
struct CoreResult {
    T data{};
    QString error;

    bool ok() const { return error.isEmpty(); }
};

struct Package {
    QString id;
    QString name;
    QString version;
    QString source;
    QString description;
    std::optional<qint64> installSize;
    std::optional<qint64> downloadSize;
    QString author;
    QString lastUpdate;
    QString sourceWarning;
};

struct UpdateItem {
    QString packageId;
    QString name;
    QString oldVersion;
    QString newVersion;
    QString source;
    std::optional<qint64> downloadSize;
};

struct BackendStatus {
    QString id;
    QString name;
    QString description;
    QString repository;
    QString version;
    QString kind;
    QString installedVersion;
    bool compatible = false;
    bool installable = false;
    QString reason;
    QString role;
    QStringList features;

    bool installed() const { return !installedVersion.isEmpty(); }
};

struct BackendRecord {
    QString id;
    QString name;
    QString version;
    QString entrypoint;
    QString repository;
    QString path;
    QString installedAt;
    QString kind;
    QString role;
    QStringList features;
};

} // namespace scqt
