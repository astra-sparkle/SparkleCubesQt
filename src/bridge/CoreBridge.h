#pragma once

#include <QObject>
#include <QStringList>
#include <functional>

#include "ListModels.h"
#include "core/CoreClient.h"

namespace scqt {

class CoreBridge : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString topPage READ topPage NOTIFY stateChanged)
    Q_PROPERTY(QString installSubpage READ installSubpage NOTIFY stateChanged)
    Q_PROPERTY(QString searchMode READ searchMode NOTIFY stateChanged)
    Q_PROPERTY(QString searchQuery READ searchQuery NOTIFY stateChanged)
    Q_PROPERTY(QString sourceFilter READ sourceFilter NOTIFY stateChanged)
    Q_PROPERTY(QStringList sources READ sources NOTIFY stateChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY stateChanged)
    Q_PROPERTY(QString statusKind READ statusKind NOTIFY stateChanged)
    Q_PROPERTY(QString statusText READ statusText NOTIFY stateChanged)
    Q_PROPERTY(QObject *packageModel READ packageModel CONSTANT)
    Q_PROPERTY(QObject *searchModel READ searchModel CONSTANT)
    Q_PROPERTY(QObject *installedModel READ installedModel CONSTANT)
    Q_PROPERTY(QObject *updateModel READ updateModel CONSTANT)
    Q_PROPERTY(QObject *pluginModel READ pluginModel CONSTANT)
    Q_PROPERTY(int selectedUpdateCount READ selectedUpdateCount NOTIFY stateChanged)
    Q_PROPERTY(int excludedUpdateCount READ excludedUpdateCount NOTIFY stateChanged)
    Q_PROPERTY(int updateCount READ updateCount NOTIFY stateChanged)
    Q_PROPERTY(bool warningVisible READ warningVisible NOTIFY warningChanged)
    Q_PROPERTY(QString warningTitle READ warningTitle NOTIFY warningChanged)
    Q_PROPERTY(QString warningMessage READ warningMessage NOTIFY warningChanged)
    Q_PROPERTY(bool warningCanReload READ warningCanReload NOTIFY warningChanged)
    Q_PROPERTY(bool confirmVisible READ confirmVisible NOTIFY confirmChanged)
    Q_PROPERTY(QString confirmName READ confirmName NOTIFY confirmChanged)
    Q_PROPERTY(QString confirmVersion READ confirmVersion NOTIFY confirmChanged)
    Q_PROPERTY(QString confirmSource READ confirmSource NOTIFY confirmChanged)
    Q_PROPERTY(QString confirmPackageId READ confirmPackageId NOTIFY confirmChanged)
    Q_PROPERTY(QString confirmRisk READ confirmRisk NOTIFY confirmChanged)
    Q_PROPERTY(QString coreVersion READ coreVersion NOTIFY coreVersionChanged)
    Q_PROPERTY(QString frontendVersion READ frontendVersion CONSTANT)

public:
    explicit CoreBridge(CoreClient *client, QObject *parent = nullptr);

    QString topPage() const { return topPage_; }
    QString installSubpage() const { return installSubpage_; }
    QString searchMode() const { return searchMode_; }
    QString searchQuery() const { return searchQuery_; }
    QString sourceFilter() const { return source_; }
    QStringList sources() const { return sources_; }
    bool busy() const { return busy_; }
    QString statusKind() const { return statusKind_; }
    QString statusText() const { return statusText_; }
    QObject *packageModel() const { return const_cast<PackageListModel *>(&packages_); }
    QObject *searchModel() const { return const_cast<PackageListModel *>(&search_); }
    QObject *installedModel() const { return const_cast<PackageListModel *>(&installed_); }
    QObject *updateModel() const { return const_cast<UpdateListModel *>(&updates_); }
    QObject *pluginModel() const { return const_cast<PluginListModel *>(&plugins_); }
    int selectedUpdateCount() const { return updates_.selectedIds().size(); }
    int excludedUpdateCount() const { return updates_.excludedIds().size(); }
    int updateCount() const { return updates_.rowCount(); }
    bool warningVisible() const { return warningVisible_; }
    QString warningTitle() const { return warningTitle_; }
    QString warningMessage() const { return warningMessage_; }
    bool warningCanReload() const { return warningCanReload_; }
    bool confirmVisible() const { return confirmVisible_; }
    QString confirmName() const { return confirmName_; }
    QString confirmVersion() const { return confirmVersion_; }
    QString confirmSource() const { return confirmSource_; }
    QString confirmPackageId() const { return confirmPackageId_; }
    QString confirmRisk() const { return confirmRisk_; }
    QString coreVersion() const;
    QString frontendVersion() const;

public slots:
    void initialize();
    void refresh();
    void reloadProviders();
    void selectSource(const QString &source);
    void setTopPage(const QString &page);
    void setInstallSubpage(const QString &subpage);
    void setManageSubpage(const QString &subpage);
    void setSearchMode(const QString &mode);
    void runSearch(const QString &query);
    void requestInstall(const QString &packageId, const QString &source);
    void confirmInstall();
    void cancelConfirm();
    void requestUninstall(const QString &packageId, const QString &source);
    void updateAll();
    void installPlugin(const QString &pluginId);
    void installPluginFromUrl(
        const QString &url,
        const QString &sha256,
        bool confirmed,
        const QString &name
    );
    void uninstallPlugin(const QString &pluginId);
    void reloadPlugins(const QString &pluginId);
    void clearWarning();
    void reloadFromWarning();

signals:
    void stateChanged();
    void warningChanged();
    void confirmChanged();
    void coreVersionChanged();

private:
    using Continuation = std::function<void()>;

    void runGuarded(
        const QString &label,
        std::function<void(Continuation)> task
    );
    void reloadSources(bool promptWarning, Continuation done);
    void refreshCurrent(Continuation done);
    void loadBrowse(Continuation done);
    void loadSearch(Continuation done);
    void loadInstalled(Continuation done);
    void loadUpdates(Continuation done);
    void loadPlugins(Continuation done);
    void performInstall(
        const QString &packageId,
        const QString &source,
        Continuation done
    );
    void performUninstall(
        const QString &packageId,
        const QString &source,
        Continuation done
    );
    void setBusy(bool busy, const QString &label = {});
    void setStatus(const QString &kind, const QString &text);
    void showWarning(
        const QString &title,
        const QString &message,
        bool canReload
    );
    void clearWarningState();

    CoreClient *client_ = nullptr;
    PackageListModel packages_;
    PackageListModel search_;
    PackageListModel installed_;
    UpdateListModel updates_;
    PluginListModel plugins_;

    QString topPage_ = QStringLiteral("install");
    QString installSubpage_ = QStringLiteral("browse");
    QString searchMode_ = QStringLiteral("type");
    QString searchQuery_;
    QString source_;
    QStringList sources_;
    bool busy_ = false;
    QString statusKind_ = QStringLiteral("ready");
    QString statusText_ = QStringLiteral("就绪");

    bool warningVisible_ = false;
    QString warningTitle_;
    QString warningMessage_;
    bool warningCanReload_ = false;

    bool confirmVisible_ = false;
    QString confirmName_;
    QString confirmVersion_;
    QString confirmSource_;
    QString confirmPackageId_;
    QString confirmRisk_;
    bool hasPendingInstall_ = false;
    QString pendingPackageId_;
    QString pendingSource_;
};

} // namespace scqt
