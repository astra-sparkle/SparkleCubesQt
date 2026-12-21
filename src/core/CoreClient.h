#pragma once

#include <QObject>
#include <functional>

#include "Types.h"

namespace scqt {

class CoreClient : public QObject {
    Q_OBJECT

public:
    using StringListCallback =
        std::function<void(const CoreResult<QStringList> &)>;
    using PackageListCallback =
        std::function<void(const CoreResult<QVector<Package>> &)>;
    using UpdateListCallback =
        std::function<void(const CoreResult<QVector<UpdateItem>> &)>;
    using PluginListCallback =
        std::function<void(const CoreResult<QVector<BackendStatus>> &)>;
    using OptionalPackageCallback =
        std::function<void(const CoreResult<std::optional<Package>> &)>;
    using OptionalRecordCallback =
        std::function<void(const CoreResult<std::optional<BackendRecord>> &)>;
    using BoolCallback = std::function<void(const CoreResult<bool> &)>;

    explicit CoreClient(QObject *parent = nullptr) : QObject(parent) {}
    ~CoreClient() override = default;

    virtual QString coreVersion() const = 0;

    virtual void loadPlugins(StringListCallback callback) = 0;
    virtual void reloadProviders(StringListCallback callback) = 0;
    virtual void listSources(StringListCallback callback) = 0;
    virtual void refreshPackages(PackageListCallback callback) = 0;
    virtual void refreshUpdates(UpdateListCallback callback) = 0;
    virtual void searchPackages(
        const QString &query,
        const QString &source,
        PackageListCallback callback
    ) = 0;
    virtual void resolvePackage(
        const QString &packageId,
        const QString &source,
        OptionalPackageCallback callback
    ) = 0;
    virtual void install(
        const QString &packageId,
        const QString &source,
        StringListCallback callback
    ) = 0;
    virtual void uninstall(
        const QString &packageId,
        const QString &source,
        StringListCallback callback
    ) = 0;
    virtual void applyUpdates(
        const QStringList &exclude,
        StringListCallback callback
    ) = 0;
    virtual void listPlugins(PluginListCallback callback) = 0;
    virtual void installPlugin(
        const QString &pluginId,
        OptionalRecordCallback callback
    ) = 0;
    virtual void installPluginFromUrl(
        const QString &url,
        const QString &sha256,
        bool confirmed,
        const QString &name,
        OptionalRecordCallback callback
    ) = 0;
    virtual void uninstallPlugin(
        const QString &pluginId,
        BoolCallback callback
    ) = 0;
    virtual void reloadPlugins(
        const QString &pluginId,
        StringListCallback callback
    ) = 0;

signals:
    void coreVersionChanged();
    void warningReceived(
        const QString &source,
        const QString &operation,
        const QString &message
    );
};

} // namespace scqt
