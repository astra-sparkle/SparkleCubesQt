#pragma once

#include <QDBusConnection>
#include <QHash>
#include <QJsonObject>
#include <QJsonValue>
#include <QString>

#include "CoreClient.h"

class QDBusServiceWatcher;

namespace scqt {

class DbusCoreClient : public CoreClient {
    Q_OBJECT

public:
    explicit DbusCoreClient(QObject *parent = nullptr);
    ~DbusCoreClient() override = default;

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

private slots:
    void handleOperationFinished(
        const QString &operationId,
        const QString &resultJson
    );
    void handleWarning(
        const QString &source,
        const QString &operation,
        const QString &message
    );

private:
    using EnvelopeCallback =
        std::function<void(const CoreResult<QJsonValue> &)>;
    using ObjectCallback =
        std::function<void(const QJsonObject &, const QString &)>;

    void callJsonMethod(
        const QString &method,
        const QVariantList &arguments,
        ObjectCallback callback
    );
    void queryEnvelope(
        const QString &method,
        const QVariantList &arguments,
        EnvelopeCallback callback
    );
    void startOperation(
        const QString &method,
        const QVariantList &arguments,
        EnvelopeCallback callback
    );
    void waitForOperation(
        const QString &operationId,
        EnvelopeCallback callback
    );
    void failPendingOperations(const QString &error);
    void fetchServiceVersion();

    QDBusConnection bus_;
    QDBusServiceWatcher *watcher_ = nullptr;
    QString serviceVersion_;
    QHash<QString, EnvelopeCallback> pendingOperations_;
};

} // namespace scqt
