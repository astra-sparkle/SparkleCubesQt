#pragma once

#include "core/CoreClient.h"

namespace scqt {

// Persistent display-preview client: serves fictional in-memory data for every
// CoreClient method so the QML interface can be launched without a Core D-Bus
// service. Test-only; never used by the production executable.
class MockCoreClient : public CoreClient {
public:
    explicit MockCoreClient(QObject *parent = nullptr);

    QString coreVersion() const override;

    void loadPlugins(StringListCallback callback) override;
    void reloadProviders(StringListCallback callback) override;
    void listSources(StringListCallback callback) override;
    void refreshPackages(PackageListCallback callback) override;
    void refreshUpdates(UpdateListCallback callback) override;
    void searchPackages(
        const QString &query,
        const QString &source,
        PackageListCallback callback
    ) override;
    void resolvePackage(
        const QString &packageId,
        const QString &source,
        OptionalPackageCallback callback
    ) override;
    void install(
        const QString &packageId,
        const QString &source,
        StringListCallback callback
    ) override;
    void uninstall(
        const QString &packageId,
        const QString &source,
        StringListCallback callback
    ) override;
    void applyUpdates(
        const QStringList &exclude,
        StringListCallback callback
    ) override;
    void listPlugins(PluginListCallback callback) override;
    void installPlugin(
        const QString &pluginId,
        OptionalRecordCallback callback
    ) override;
    void installPluginFromUrl(
        const QString &url,
        const QString &sha256,
        bool confirmed,
        const QString &name,
        OptionalRecordCallback callback
    ) override;
    void uninstallPlugin(
        const QString &pluginId,
        BoolCallback callback
    ) override;
    void reloadPlugins(
        const QString &pluginId,
        StringListCallback callback
    ) override;

private:
    QVector<Package> catalog_;
    QVector<Package> installed_;
    QVector<UpdateItem> updates_;
    QVector<BackendStatus> plugins_;
};

} // namespace scqt
