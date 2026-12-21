#include "CoreBridge.h"

#include <QStringList>

namespace scqt {

namespace {

bool packageMatchesQuery(const Package &package, const QString &query) {
    return package.id.contains(query, Qt::CaseInsensitive)
        || package.name.contains(query, Qt::CaseInsensitive)
        || package.description.contains(query, Qt::CaseInsensitive)
        || package.version.contains(query, Qt::CaseInsensitive);
}

} // namespace

CoreBridge::CoreBridge(CoreClient *client, QObject *parent)
    : QObject(parent)
    , client_(client)
    , packages_(this)
    , search_(this)
    , installed_(this)
    , updates_(this)
    , plugins_(this)
{
    connect(
        &updates_,
        &UpdateListModel::selectionChanged,
        this,
        &CoreBridge::stateChanged
    );
    connect(
        client_,
        &CoreClient::coreVersionChanged,
        this,
        &CoreBridge::coreVersionChanged
    );
}

QString CoreBridge::coreVersion() const {
    return client_ != nullptr ? client_->coreVersion() : QString();
}

QString CoreBridge::frontendVersion() const {
#ifdef SPARKLE_CUBES_QT_VERSION
    return QStringLiteral(SPARKLE_CUBES_QT_VERSION);
#else
    return QString();
#endif
}

void CoreBridge::runGuarded(
    const QString &label,
    std::function<void(Continuation)> task
) {
    setBusy(true, label);
    task([this]() { setBusy(false); });
}

void CoreBridge::setBusy(bool busy, const QString &label) {
    busy_ = busy;
    if (busy) {
        statusKind_ = QStringLiteral("busy");
        statusText_ = label.isEmpty() ? QStringLiteral("加载中") : label;
    } else if (statusKind_ == QStringLiteral("busy")) {
        statusKind_ = QStringLiteral("ready");
        statusText_ = QStringLiteral("就绪");
    }
    emit stateChanged();
}

void CoreBridge::setStatus(const QString &kind, const QString &text) {
    statusKind_ = kind;
    statusText_ = text;
    emit stateChanged();
}

void CoreBridge::showWarning(
    const QString &title,
    const QString &message,
    bool canReload
) {
    warningVisible_ = true;
    warningTitle_ = title;
    warningMessage_ = message;
    warningCanReload_ = canReload;
    emit warningChanged();
}

void CoreBridge::clearWarningState() {
    warningVisible_ = false;
    emit warningChanged();
}

void CoreBridge::initialize() {
    clearWarningState();
    runGuarded(QStringLiteral("初始化"), [this](Continuation finish) {
        client_->loadPlugins(
            [this, finish](const CoreResult<QStringList> &loaded) {
                if (!loaded.error.isEmpty()) {
                    showWarning(
                        QStringLiteral("插件加载"),
                        loaded.error,
                        true
                    );
                }
                reloadSources(false, [this, finish]() {
                    refreshCurrent(finish);
                });
            }
        );
    });
}

void CoreBridge::reloadSources(bool promptWarning, Continuation done) {
    client_->reloadProviders(
        [this, promptWarning, done](const CoreResult<QStringList> &reloaded) {
            client_->listSources(
                [this, promptWarning, done, reloaded](
                    const CoreResult<QStringList> &listed
                ) {
                    QStringList errors;
                    if (!reloaded.error.isEmpty()) {
                        errors.append(reloaded.error);
                    }
                    if (!listed.error.isEmpty()) {
                        errors.append(listed.error);
                    }
                    sources_ = listed.data;
                    if (!source_.isEmpty() && !sources_.contains(source_)) {
                        source_.clear();
                    }
                    if (promptWarning && !errors.isEmpty()) {
                        showWarning(
                            QStringLiteral("软件源错误"),
                            errors.join(QStringLiteral("\n")),
                            true
                        );
                    }
                    emit stateChanged();
                    done();
                }
            );
        }
    );
}

void CoreBridge::refreshCurrent(Continuation done) {
    if (topPage_ == QStringLiteral("install")) {
        if (installSubpage_ == QStringLiteral("installed")) {
            loadInstalled(done);
        } else if (installSubpage_ == QStringLiteral("updates")) {
            loadUpdates(done);
        } else {
            loadBrowse(done);
        }
        return;
    }
    if (topPage_ == QStringLiteral("search")) {
        loadSearch(done);
        return;
    }
    if (topPage_ == QStringLiteral("manage")) {
        if (installSubpage_ == QStringLiteral("updates")) {
            loadUpdates(done);
        } else {
            loadInstalled(done);
        }
        return;
    }
    if (topPage_ == QStringLiteral("settings")) {
        loadPlugins(done);
        return;
    }
    done();
}

void CoreBridge::loadBrowse(Continuation done) {
    client_->searchPackages(
        QString(),
        source_,
        [this, done](const CoreResult<QVector<Package>> &result) {
            packages_.setItems(result.data);
            if (!result.error.isEmpty()) {
                showWarning(
                    QStringLiteral("刷新可安装应用"),
                    result.error,
                    true
                );
            }
            setStatus(QStringLiteral("ready"), QStringLiteral("就绪"));
            done();
        }
    );
}

void CoreBridge::loadSearch(Continuation done) {
    const QString query = searchQuery_.trimmed();
    if (query.isEmpty()) {
        search_.setItems({});
        setStatus(QStringLiteral("ready"), QStringLiteral("就绪"));
        done();
        return;
    }
    if (searchMode_ == QStringLiteral("installed")) {
        client_->refreshPackages(
            [this, done, query](const CoreResult<QVector<Package>> &result) {
                QVector<Package> items;
                for (const Package &item : result.data) {
                    if (!source_.isEmpty()
                        && item.source.compare(source_, Qt::CaseInsensitive) != 0) {
                        continue;
                    }
                    if (packageMatchesQuery(item, query)) {
                        items.append(item);
                    }
                }
                search_.setItems(items);
                if (!result.error.isEmpty()) {
                    showWarning(
                        QStringLiteral("搜索已安装软件包"),
                        result.error,
                        true
                    );
                }
                setStatus(QStringLiteral("ready"), QStringLiteral("就绪"));
                done();
            }
        );
        return;
    }
    client_->searchPackages(
        query,
        source_,
        [this, done](const CoreResult<QVector<Package>> &result) {
            search_.setItems(result.data);
            if (!result.error.isEmpty()) {
                showWarning(QStringLiteral("搜索失败"), result.error, true);
            }
            setStatus(QStringLiteral("ready"), QStringLiteral("就绪"));
            done();
        }
    );
}

void CoreBridge::loadInstalled(Continuation done) {
    client_->refreshPackages(
        [this, done](const CoreResult<QVector<Package>> &result) {
            QVector<Package> items = result.data;
            if (!source_.isEmpty()) {
                QVector<Package> filtered;
                for (const Package &item : items) {
                    if (item.source.compare(source_, Qt::CaseInsensitive) == 0) {
                        filtered.append(item);
                    }
                }
                items = filtered;
            }
            installed_.setItems(items);
            if (!result.error.isEmpty()) {
                showWarning(
                    QStringLiteral("读取已安装软件包"),
                    result.error,
                    true
                );
            }
            setStatus(QStringLiteral("ready"), QStringLiteral("就绪"));
            done();
        }
    );
}

void CoreBridge::loadUpdates(Continuation done) {
    client_->refreshUpdates(
        [this, done](const CoreResult<QVector<UpdateItem>> &result) {
            QVector<UpdateItem> items = result.data;
            if (!source_.isEmpty()) {
                QVector<UpdateItem> filtered;
                for (const UpdateItem &item : items) {
                    if (item.source.compare(source_, Qt::CaseInsensitive) == 0) {
                        filtered.append(item);
                    }
                }
                items = filtered;
            }
            updates_.setItems(items);
            if (!result.error.isEmpty()) {
                showWarning(
                    QStringLiteral("检查更新"),
                    result.error,
                    true
                );
            }
            setStatus(QStringLiteral("ready"), QStringLiteral("就绪"));
            done();
        }
    );
}

void CoreBridge::loadPlugins(Continuation done) {
    client_->listPlugins(
        [this, done](const CoreResult<QVector<BackendStatus>> &result) {
            plugins_.setItems(result.data);
            if (!result.error.isEmpty()) {
                showWarning(
                    QStringLiteral("读取后端插件"),
                    result.error,
                    false
                );
            }
            setStatus(QStringLiteral("ready"), QStringLiteral("就绪"));
            done();
        }
    );
}

void CoreBridge::refresh() {
    clearWarningState();
    runGuarded(QStringLiteral("刷新"), [this](Continuation finish) {
        refreshCurrent(finish);
    });
}

void CoreBridge::reloadProviders() {
    clearWarningState();
    runGuarded(QStringLiteral("重载软件源"), [this](Continuation finish) {
        reloadSources(true, [this, finish]() { refreshCurrent(finish); });
    });
}

void CoreBridge::selectSource(const QString &source) {
    if (source == source_) {
        return;
    }
    source_ = source;
    emit stateChanged();
    runGuarded(QStringLiteral("切换来源"), [this](Continuation finish) {
        refreshCurrent(finish);
    });
}

void CoreBridge::setTopPage(const QString &page) {
    if (page != QStringLiteral("install")
        && page != QStringLiteral("search")
        && page != QStringLiteral("manage")
        && page != QStringLiteral("settings")) {
        return;
    }
    if (page == topPage_) {
        return;
    }
    topPage_ = page;
    if (page == QStringLiteral("manage")
        && installSubpage_ == QStringLiteral("browse")) {
        installSubpage_ = QStringLiteral("installed");
    }
    clearWarningState();
    emit stateChanged();
    runGuarded(QStringLiteral("加载页面"), [this](Continuation finish) {
        refreshCurrent(finish);
    });
}

void CoreBridge::setInstallSubpage(const QString &subpage) {
    if ((subpage != QStringLiteral("browse")
         && subpage != QStringLiteral("installed")
         && subpage != QStringLiteral("updates"))
        || subpage == installSubpage_) {
        return;
    }
    installSubpage_ = subpage;
    emit stateChanged();
    runGuarded(QStringLiteral("切换页面"), [this](Continuation finish) {
        refreshCurrent(finish);
    });
}

void CoreBridge::setManageSubpage(const QString &subpage) {
    if ((subpage != QStringLiteral("installed")
         && subpage != QStringLiteral("updates"))
        || subpage == installSubpage_) {
        return;
    }
    installSubpage_ = subpage;
    emit stateChanged();
    runGuarded(QStringLiteral("切换页面"), [this](Continuation finish) {
        refreshCurrent(finish);
    });
}

void CoreBridge::setSearchMode(const QString &mode) {
    if ((mode != QStringLiteral("type")
         && mode != QStringLiteral("installed"))
        || mode == searchMode_) {
        return;
    }
    searchMode_ = mode;
    emit stateChanged();
    if (topPage_ == QStringLiteral("search")
        && !searchQuery_.trimmed().isEmpty()) {
        runGuarded(QStringLiteral("搜索"), [this](Continuation finish) {
            loadSearch(finish);
        });
    }
}

void CoreBridge::runSearch(const QString &query) {
    searchQuery_ = query;
    clearWarningState();
    emit stateChanged();
    runGuarded(QStringLiteral("搜索"), [this](Continuation finish) {
        loadSearch(finish);
    });
}

void CoreBridge::requestInstall(const QString &packageId, const QString &source) {
    clearWarningState();
    runGuarded(
        QStringLiteral("解析软件包"),
        [this, packageId, source](Continuation finish) {
            client_->resolvePackage(
                packageId,
                source,
                [this, packageId, finish](
                    const CoreResult<std::optional<Package>> &result
                ) {
                    if (!result.error.isEmpty() || !result.data.has_value()) {
                        const QString message =
                            !result.error.isEmpty()
                            ? result.error
                            : QStringLiteral("未找到软件包：%1").arg(packageId);
                        showWarning(
                            QStringLiteral("无法安装"),
                            message,
                            false
                        );
                        setStatus(QStringLiteral("error"), QStringLiteral("失败"));
                        finish();
                        return;
                    }
                    const Package &package = *result.data;
                    if (!package.sourceWarning.isEmpty()) {
                        confirmName_ = package.name;
                        confirmVersion_ = package.version;
                        confirmSource_ = package.source;
                        confirmPackageId_ = package.id;
                        confirmRisk_ = package.sourceWarning;
                        pendingPackageId_ = package.id;
                        pendingSource_ = package.source;
                        hasPendingInstall_ = true;
                        confirmVisible_ = true;
                        emit confirmChanged();
                        finish();
                        return;
                    }
                    performInstall(package.id, package.source, finish);
                }
            );
        }
    );
}

void CoreBridge::performInstall(
    const QString &packageId,
    const QString &source,
    Continuation done
) {
    setStatus(QStringLiteral("busy"), QStringLiteral("安装中"));
    client_->install(
        packageId,
        source,
        [this, done](const CoreResult<QStringList> &result) {
            const QString error = result.error;
            refreshCurrent([this, done, error]() {
                if (!error.isEmpty()) {
                    showWarning(
                        QStringLiteral("安装失败"),
                        error,
                        false
                    );
                    setStatus(QStringLiteral("error"), QStringLiteral("失败"));
                } else {
                    setStatus(QStringLiteral("ready"), QStringLiteral("就绪"));
                }
                done();
            });
        }
    );
}

void CoreBridge::confirmInstall() {
    const bool hasPending = hasPendingInstall_;
    const QString packageId = pendingPackageId_;
    const QString source = pendingSource_;
    confirmVisible_ = false;
    hasPendingInstall_ = false;
    pendingPackageId_.clear();
    pendingSource_.clear();
    emit confirmChanged();
    if (!hasPending) {
        return;
    }
    runGuarded(QStringLiteral("安装"), [this, packageId, source](
        Continuation finish
    ) {
        performInstall(packageId, source, finish);
    });
}

void CoreBridge::cancelConfirm() {
    confirmVisible_ = false;
    hasPendingInstall_ = false;
    pendingPackageId_.clear();
    pendingSource_.clear();
    emit confirmChanged();
}

void CoreBridge::requestUninstall(const QString &packageId, const QString &source) {
    clearWarningState();
    runGuarded(
        QStringLiteral("卸载"),
        [this, packageId, source](Continuation finish) {
            performUninstall(packageId, source, finish);
        }
    );
}

void CoreBridge::performUninstall(
    const QString &packageId,
    const QString &source,
    Continuation done
) {
    setStatus(QStringLiteral("busy"), QStringLiteral("卸载中"));
    client_->uninstall(
        packageId,
        source,
        [this, done](const CoreResult<QStringList> &result) {
            const QString error = result.error;
            refreshCurrent([this, done, error]() {
                if (!error.isEmpty()) {
                    showWarning(
                        QStringLiteral("卸载失败"),
                        error,
                        false
                    );
                    setStatus(QStringLiteral("error"), QStringLiteral("失败"));
                } else {
                    setStatus(QStringLiteral("ready"), QStringLiteral("就绪"));
                }
                done();
            });
        }
    );
}

void CoreBridge::updateAll() {
    clearWarningState();
    const QStringList exclude = updates_.excludedIds();
    runGuarded(QStringLiteral("更新全部"), [this, exclude](
        Continuation finish
    ) {
        setStatus(QStringLiteral("busy"), QStringLiteral("更新中"));
        client_->applyUpdates(
            exclude,
            [this, finish](const CoreResult<QStringList> &result) {
                const QString error = result.error;
                refreshCurrent([this, finish, error]() {
                    if (!error.isEmpty()) {
                        showWarning(
                            QStringLiteral("更新失败"),
                            error,
                            false
                        );
                        setStatus(QStringLiteral("error"), QStringLiteral("失败"));
                    } else {
                        setStatus(QStringLiteral("ready"), QStringLiteral("就绪"));
                    }
                    finish();
                });
            }
        );
    });
}

void CoreBridge::installPlugin(const QString &pluginId) {
    clearWarningState();
    runGuarded(QStringLiteral("安装插件"), [this, pluginId](
        Continuation finish
    ) {
        client_->installPlugin(
            pluginId,
            [this, finish](const CoreResult<std::optional<BackendRecord>> &result) {
                const QString error = result.error;
                loadPlugins([this, finish, error]() {
                    if (!error.isEmpty()) {
                        showWarning(
                            QStringLiteral("安装插件失败"),
                            error,
                            false
                        );
                        setStatus(QStringLiteral("error"), QStringLiteral("失败"));
                    }
                    finish();
                });
            }
        );
    });
}

void CoreBridge::installPluginFromUrl(
    const QString &url,
    const QString &sha256,
    bool confirmed,
    const QString &name
) {
    clearWarningState();
    runGuarded(QStringLiteral("安装第三方插件"), [this, url, sha256, confirmed, name](
        Continuation finish
    ) {
        client_->installPluginFromUrl(
            url,
            sha256,
            confirmed,
            name,
            [this, finish](const CoreResult<std::optional<BackendRecord>> &result) {
                const QString error = result.error;
                loadPlugins([this, finish, error]() {
                    if (!error.isEmpty()) {
                        showWarning(
                            QStringLiteral("安装第三方插件失败"),
                            error,
                            false
                        );
                        setStatus(QStringLiteral("error"), QStringLiteral("失败"));
                    }
                    finish();
                });
            }
        );
    });
}

void CoreBridge::uninstallPlugin(const QString &pluginId) {
    clearWarningState();
    runGuarded(QStringLiteral("卸载插件"), [this, pluginId](
        Continuation finish
    ) {
        client_->uninstallPlugin(
            pluginId,
            [this, finish](const CoreResult<bool> &result) {
                const QString error = result.error;
                loadPlugins([this, finish, error]() {
                    if (!error.isEmpty()) {
                        showWarning(
                            QStringLiteral("卸载插件失败"),
                            error,
                            false
                        );
                        setStatus(QStringLiteral("error"), QStringLiteral("失败"));
                    }
                    finish();
                });
            }
        );
    });
}

void CoreBridge::reloadPlugins(const QString &pluginId) {
    clearWarningState();
    runGuarded(QStringLiteral("重载插件"), [this, pluginId](
        Continuation finish
    ) {
        client_->reloadPlugins(
            pluginId,
            [this, finish](const CoreResult<QStringList> &result) {
                const QString error = result.error;
                loadPlugins([this, finish, error]() {
                    if (!error.isEmpty()) {
                        showWarning(
                            QStringLiteral("重载插件失败"),
                            error,
                            false
                        );
                        setStatus(QStringLiteral("error"), QStringLiteral("失败"));
                    }
                    finish();
                });
            }
        );
    });
}

void CoreBridge::clearWarning() {
    clearWarningState();
}

void CoreBridge::reloadFromWarning() {
    reloadProviders();
}

} // namespace scqt
