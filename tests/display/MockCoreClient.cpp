#include "MockCoreClient.h"

#include <QTimer>
#include <algorithm>

namespace scqt {

namespace {

constexpr qint64 MB = 1024LL * 1024LL;

template <typename Callback, typename Result>
void deliver(QObject *context, int delayMs, Callback callback, const Result &result) {
    QTimer::singleShot(delayMs, context, [callback = std::move(callback), result]() {
        if (callback) {
            callback(result);
        }
    });
}

Package makePackage(
    const QString &id,
    const QString &name,
    const QString &version,
    const QString &source,
    const QString &description,
    qint64 installMb,
    qint64 downloadMb,
    const QString &author,
    const QString &lastUpdate,
    const QString &warning = {}
) {
    Package package;
    package.id = id;
    package.name = name;
    package.version = version;
    package.source = source;
    package.description = description;
    package.installSize = installMb * MB;
    package.downloadSize = downloadMb * MB;
    package.author = author;
    package.lastUpdate = lastUpdate;
    package.sourceWarning = warning;
    return package;
}

bool matches(const Package &package, const QString &query) {
    const QString trimmed = query.trimmed();
    if (trimmed.isEmpty()) {
        return true;
    }
    return package.id.contains(trimmed, Qt::CaseInsensitive)
        || package.name.contains(trimmed, Qt::CaseInsensitive)
        || package.description.contains(trimmed, Qt::CaseInsensitive)
        || package.version.contains(trimmed, Qt::CaseInsensitive);
}

bool sourceMatches(const QString &packageSource, const QString &filter) {
    return filter.isEmpty()
        || packageSource.compare(filter, Qt::CaseInsensitive) == 0;
}

} // namespace

MockCoreClient::MockCoreClient(QObject *parent)
    : CoreClient(parent)
{
    const QString npmWarning = QStringLiteral("该软件包来自 npm 社区源，请注意风险。");

    catalog_ = {
        makePackage(
            QStringLiteral("kdenlive"),
            QStringLiteral("Kdenlive"),
            QStringLiteral("24.08.2"),
            QStringLiteral("arch"),
            QStringLiteral("视频剪辑与后期制作工具（虚构预览数据）"),
            185, 62, QStringLiteral("KDE e.V."), QStringLiteral("2026-12-10")
        ),
        makePackage(
            QStringLiteral("firefox"),
            QStringLiteral("Firefox"),
            QStringLiteral("134.0.1"),
            QStringLiteral("arch"),
            QStringLiteral("开源网页浏览器（虚构预览数据）"),
            240, 78, QStringLiteral("Mozilla"), QStringLiteral("2026-12-08")
        ),
        makePackage(
            QStringLiteral("neovim"),
            QStringLiteral("Neovim"),
            QStringLiteral("0.10.3"),
            QStringLiteral("arch"),
            QStringLiteral("终端文本编辑器（虚构预览数据）"),
            42, 12, QStringLiteral("Neovim Team"), QStringLiteral("2026-12-01")
        ),
        makePackage(
            QStringLiteral("gimp"),
            QStringLiteral("GIMP"),
            QStringLiteral("2.10.38"),
            QStringLiteral("flatpak"),
            QStringLiteral("图像编辑与修图工具（虚构预览数据）"),
            420, 145, QStringLiteral("GIMP Team"), QStringLiteral("2026-11-28")
        ),
        makePackage(
            QStringLiteral("obs-studio"),
            QStringLiteral("OBS Studio"),
            QStringLiteral("31.0.0"),
            QStringLiteral("flatpak"),
            QStringLiteral("直播与屏幕录制工具（虚构预览数据）"),
            310, 118, QStringLiteral("OBS Project"), QStringLiteral("2026-12-05")
        ),
        makePackage(
            QStringLiteral("discord"),
            QStringLiteral("Discord"),
            QStringLiteral("0.0.78"),
            QStringLiteral("flatpak"),
            QStringLiteral("语音与社区聊天客户端（虚构预览数据）"),
            280, 95, QStringLiteral("Discord Inc."), QStringLiteral("2026-11-20")
        ),
        makePackage(
            QStringLiteral("vesktop"),
            QStringLiteral("Vesktop"),
            QStringLiteral("1.5.6-1"),
            QStringLiteral("aur"),
            QStringLiteral("Discord 第三方桌面客户端（虚构预览数据）"),
            210, 88, QStringLiteral("Vencord"), QStringLiteral("2026-12-03")
        ),
        makePackage(
            QStringLiteral("spotify"),
            QStringLiteral("Spotify"),
            QStringLiteral("1.2.63-1"),
            QStringLiteral("aur"),
            QStringLiteral("音乐流媒体客户端（虚构预览数据）"),
            320, 112, QStringLiteral("Spotify"), QStringLiteral("2026-11-30")
        ),
        makePackage(
            QStringLiteral("plasma-weather"),
            QStringLiteral("Plasma 天气组件"),
            QStringLiteral("1.4.0"),
            QStringLiteral("plasmoid"),
            QStringLiteral("Plasma 桌面天气小组件（虚构预览数据）"),
            8, 5, QStringLiteral("KDE 社区"), QStringLiteral("2026-12-02")
        ),
        makePackage(
            QStringLiteral("plasma-systemmonitor"),
            QStringLiteral("系统监视器组件"),
            QStringLiteral("6.2.4"),
            QStringLiteral("plasmoid"),
            QStringLiteral("Plasma 桌面资源监视小组件（虚构预览数据）"),
            12, 7, QStringLiteral("KDE e.V."), QStringLiteral("2026-12-06")
        ),
        makePackage(
            QStringLiteral("sparkle-cli"),
            QStringLiteral("Sparkle CLI"),
            QStringLiteral("0.4.2"),
            QStringLiteral("npm"),
            QStringLiteral("SparkleCubes 命令行插件管理器（虚构预览数据）"),
            25, 9, QStringLiteral("SparkleLabs"), QStringLiteral("2026-12-12"), npmWarning
        ),
        makePackage(
            QStringLiteral("cubes-theme-pack"),
            QStringLiteral("Cubes 主题包"),
            QStringLiteral("1.0.0"),
            QStringLiteral("npm"),
            QStringLiteral("一组立方体风格的桌面主题资源（虚构预览数据）"),
            64, 28, QStringLiteral("SparkleLabs"), QStringLiteral("2026-12-11"), npmWarning
        ),
    };

    installed_ = {
        makePackage(
            QStringLiteral("kdenlive"), QStringLiteral("Kdenlive"),
            QStringLiteral("24.08.1"), QStringLiteral("arch"),
            QStringLiteral("视频剪辑与后期制作工具（虚构预览数据）"),
            185, 62, QStringLiteral("KDE e.V."), QStringLiteral("2026-11-10")
        ),
        makePackage(
            QStringLiteral("firefox"), QStringLiteral("Firefox"),
            QStringLiteral("133.0"), QStringLiteral("arch"),
            QStringLiteral("开源网页浏览器（虚构预览数据）"),
            240, 78, QStringLiteral("Mozilla"), QStringLiteral("2026-11-08")
        ),
        makePackage(
            QStringLiteral("gimp"), QStringLiteral("GIMP"),
            QStringLiteral("2.10.36"), QStringLiteral("flatpak"),
            QStringLiteral("图像编辑与修图工具（虚构预览数据）"),
            420, 145, QStringLiteral("GIMP Team"), QStringLiteral("2026-10-28")
        ),
        makePackage(
            QStringLiteral("obs-studio"), QStringLiteral("OBS Studio"),
            QStringLiteral("30.2.3"), QStringLiteral("flatpak"),
            QStringLiteral("直播与屏幕录制工具（虚构预览数据）"),
            310, 118, QStringLiteral("OBS Project"), QStringLiteral("2026-11-05")
        ),
        makePackage(
            QStringLiteral("vesktop"), QStringLiteral("Vesktop"),
            QStringLiteral("1.5.5"), QStringLiteral("aur"),
            QStringLiteral("Discord 第三方桌面客户端（虚构预览数据）"),
            210, 88, QStringLiteral("Vencord"), QStringLiteral("2026-11-03")
        ),
        makePackage(
            QStringLiteral("sparkle-cli"), QStringLiteral("Sparkle CLI"),
            QStringLiteral("0.4.1"), QStringLiteral("npm"),
            QStringLiteral("SparkleCubes 命令行插件管理器（虚构预览数据）"),
            25, 9, QStringLiteral("SparkleLabs"), QStringLiteral("2026-11-12"), npmWarning
        ),
    };

    updates_ = {
        {QStringLiteral("kdenlive"), QStringLiteral("Kdenlive"),
         QStringLiteral("24.08.1"), QStringLiteral("24.08.2"),
         QStringLiteral("arch"), 62 * MB},
        {QStringLiteral("firefox"), QStringLiteral("Firefox"),
         QStringLiteral("133.0"), QStringLiteral("134.0.1"),
         QStringLiteral("arch"), 78 * MB},
        {QStringLiteral("gimp"), QStringLiteral("GIMP"),
         QStringLiteral("2.10.36"), QStringLiteral("2.10.38"),
         QStringLiteral("flatpak"), 145 * MB},
        {QStringLiteral("obs-studio"), QStringLiteral("OBS Studio"),
         QStringLiteral("30.2.3"), QStringLiteral("31.0.0"),
         QStringLiteral("flatpak"), 118 * MB},
        {QStringLiteral("vesktop"), QStringLiteral("Vesktop"),
         QStringLiteral("1.5.5"), QStringLiteral("1.5.6-1"),
         QStringLiteral("aur"), 88 * MB},
        {QStringLiteral("sparkle-cli"), QStringLiteral("Sparkle CLI"),
         QStringLiteral("0.4.1"), QStringLiteral("0.4.2"),
         QStringLiteral("npm"), 9 * MB},
    };

    plugins_ = {
        {
            QStringLiteral("arch"),
            QStringLiteral("Arch Linux 后端"),
            QStringLiteral("Arch Linux 软件包来源（虚构预览数据）"),
            QStringLiteral("sparkle-cubes/backend-arch"),
            QStringLiteral("0.2.0"),
            QStringLiteral("third_party"),
            QStringLiteral("0.2.0"),
            true, true, QString(), QStringLiteral("backend"),
            {QStringLiteral("packages"), QStringLiteral("updates")}
        },
        {
            QStringLiteral("npm"),
            QStringLiteral("npm 社区后端"),
            QStringLiteral("npm 社区插件源（虚构预览数据）"),
            QStringLiteral("sparkle-cubes/backend-npm"),
            QStringLiteral("0.1.2"),
            QStringLiteral("third_party"),
            QString(),
            true, true, QString(), QStringLiteral("backend"),
            {QStringLiteral("packages")}
        },
        {
            QStringLiteral("flatpak"),
            QStringLiteral("Flatpak 后端"),
            QStringLiteral("Flatpak 软件包来源（虚构预览数据）"),
            QStringLiteral("sparkle-cubes/backend-flatpak"),
            QStringLiteral("0.1.0"),
            QStringLiteral("official"),
            QString(),
            true, false, QStringLiteral("官方后端尚未发布"), QStringLiteral("backend"),
            {QStringLiteral("packages"), QStringLiteral("updates")}
        },
        {
            QStringLiteral("plasmoid"),
            QStringLiteral("Plasma 组件后端"),
            QStringLiteral("KDE Plasma 组件来源（虚构预览数据）"),
            QStringLiteral("sparkle-cubes/backend-plasmoid"),
            QStringLiteral("0.1.0"),
            QStringLiteral("official"),
            QString(),
            true, false, QStringLiteral("官方后端尚未发布"), QStringLiteral("feature"),
            {QStringLiteral("components")}
        },
    };
}

QString MockCoreClient::coreVersion() const {
    return QStringLiteral("0.9.0-preview");
}

void MockCoreClient::loadPlugins(StringListCallback callback) {
    CoreResult<QStringList> result;
    result.data = {QStringLiteral("arch"), QStringLiteral("npm")};
    deliver(this, 30, std::move(callback), result);
}

void MockCoreClient::reloadProviders(StringListCallback callback) {
    CoreResult<QStringList> result;
    result.data = {
        QStringLiteral("ArchProvider"),
        QStringLiteral("AurProvider"),
        QStringLiteral("FlatpakProvider"),
        QStringLiteral("PlasmoidProvider"),
        QStringLiteral("NpmProvider"),
    };
    deliver(this, 30, std::move(callback), result);
}

void MockCoreClient::listSources(StringListCallback callback) {
    CoreResult<QStringList> result;
    result.data = {
        QStringLiteral("arch"),
        QStringLiteral("aur"),
        QStringLiteral("flatpak"),
        QStringLiteral("plasmoid"),
        QStringLiteral("npm"),
    };
    deliver(this, 30, std::move(callback), result);
}

void MockCoreClient::refreshPackages(PackageListCallback callback) {
    CoreResult<QVector<Package>> result;
    result.data = installed_;
    deliver(this, 50, std::move(callback), result);
}

void MockCoreClient::refreshUpdates(UpdateListCallback callback) {
    CoreResult<QVector<UpdateItem>> result;
    result.data = updates_;
    deliver(this, 50, std::move(callback), result);
}

void MockCoreClient::searchPackages(
    const QString &query,
    const QString &source,
    PackageListCallback callback
) {
    CoreResult<QVector<Package>> result;
    for (const Package &package : catalog_) {
        if (sourceMatches(package.source, source) && matches(package, query)) {
            result.data.append(package);
        }
    }
    deliver(this, 60, std::move(callback), result);
}

void MockCoreClient::resolvePackage(
    const QString &packageId,
    const QString &source,
    OptionalPackageCallback callback
) {
    CoreResult<std::optional<Package>> result;
    for (const Package &package : catalog_) {
        if ((package.id == packageId || package.name == packageId)
            && sourceMatches(package.source, source)) {
            result.data = package;
            deliver(this, 50, std::move(callback), result);
            return;
        }
    }
    for (const Package &package : installed_) {
        if ((package.id == packageId || package.name == packageId)
            && sourceMatches(package.source, source)) {
            result.data = package;
            deliver(this, 50, std::move(callback), result);
            return;
        }
    }
    result.error = QStringLiteral("预览环境未找到软件包：%1").arg(packageId);
    deliver(this, 50, std::move(callback), result);
}

void MockCoreClient::install(
    const QString &packageId,
    const QString &source,
    StringListCallback callback
) {
    for (const Package &candidate : catalog_) {
        if (candidate.id == packageId && sourceMatches(candidate.source, source)) {
            bool replaced = false;
            for (Package &item : installed_) {
                if (item.id == candidate.id && item.source == candidate.source) {
                    item = candidate;
                    replaced = true;
                    break;
                }
            }
            if (!replaced) {
                installed_.append(candidate);
            }
            break;
        }
    }
    updates_.erase(
        std::remove_if(
            updates_.begin(),
            updates_.end(),
            [&](const UpdateItem &item) {
                return item.packageId == packageId
                    && (source.isEmpty()
                        || item.source.compare(source, Qt::CaseInsensitive) == 0);
            }
        ),
        updates_.end()
    );
    CoreResult<QStringList> result;
    result.data = {
        QStringLiteral("已安装 %1（虚构预览操作）").arg(packageId),
        QStringLiteral("完成"),
    };
    deliver(this, 140, std::move(callback), result);
}

void MockCoreClient::uninstall(
    const QString &packageId,
    const QString &source,
    StringListCallback callback
) {
    installed_.erase(
        std::remove_if(
            installed_.begin(),
            installed_.end(),
            [&](const Package &item) {
                return item.id == packageId && sourceMatches(item.source, source);
            }
        ),
        installed_.end()
    );
    CoreResult<QStringList> result;
    result.data = {
        QStringLiteral("已卸载 %1（虚构预览操作）").arg(packageId),
        QStringLiteral("完成"),
    };
    deliver(this, 120, std::move(callback), result);
}

void MockCoreClient::applyUpdates(
    const QStringList &exclude,
    StringListCallback callback
) {
    CoreResult<QStringList> result;
    QVector<UpdateItem> remaining;
    for (const UpdateItem &update : updates_) {
        if (exclude.contains(update.packageId)) {
            remaining.append(update);
            continue;
        }
        result.data.append(update.packageId);
        for (Package &item : installed_) {
            if (item.id == update.packageId && item.source == update.source) {
                item.version = update.newVersion;
            }
        }
    }
    updates_ = remaining;
    deliver(this, 180, std::move(callback), result);
}

void MockCoreClient::listPlugins(PluginListCallback callback) {
    CoreResult<QVector<BackendStatus>> result;
    result.data = plugins_;
    deliver(this, 50, std::move(callback), result);
}

void MockCoreClient::installPlugin(
    const QString &pluginId,
    OptionalRecordCallback callback
) {
    CoreResult<std::optional<BackendRecord>> result;
    for (const BackendStatus &status : plugins_) {
        if (status.id == pluginId) {
            BackendRecord record;
            record.id = status.id;
            record.name = status.name;
            record.version = status.version;
            record.entrypoint = status.id + QStringLiteral("_backend");
            record.repository = status.repository;
            record.path = QStringLiteral("/tmp/preview/plugins/") + status.id;
            record.installedAt = QStringLiteral("2026-12-21T12:00:00");
            record.kind = status.kind;
            record.role = status.role;
            record.features = status.features;
            result.data = record;
            break;
        }
    }
    if (!result.data.has_value()) {
        result.error = QStringLiteral("预览环境未找到插件：%1").arg(pluginId);
    }
    deliver(this, 80, std::move(callback), result);
}

void MockCoreClient::installPluginFromUrl(
    const QString &url,
    const QString &sha256,
    bool confirmed,
    const QString &name,
    OptionalRecordCallback callback
) {
    Q_UNUSED(sha256);
    Q_UNUSED(confirmed);
    CoreResult<std::optional<BackendRecord>> result;
    BackendRecord record;
    record.id = QStringLiteral("preview-plugin");
    record.name = name.isEmpty() ? QStringLiteral("预览第三方插件") : name;
    record.version = QStringLiteral("0.1.0");
    record.entrypoint = QStringLiteral("preview_backend");
    record.repository = url;
    record.path = QStringLiteral("/tmp/preview/plugins/preview-plugin");
    record.installedAt = QStringLiteral("2026-12-21T12:00:00");
    record.kind = QStringLiteral("third_party");
    record.role = QStringLiteral("backend");
    record.features = {QStringLiteral("packages")};
    result.data = record;
    deliver(this, 80, std::move(callback), result);
}

void MockCoreClient::uninstallPlugin(
    const QString &pluginId,
    BoolCallback callback
) {
    Q_UNUSED(pluginId);
    CoreResult<bool> result;
    result.data = true;
    deliver(this, 60, std::move(callback), result);
}

void MockCoreClient::reloadPlugins(
    const QString &pluginId,
    StringListCallback callback
) {
    CoreResult<QStringList> result;
    if (pluginId.isEmpty()) {
        result.data = {QStringLiteral("arch"), QStringLiteral("npm")};
    } else {
        result.data = {pluginId};
    }
    deliver(this, 60, std::move(callback), result);
}

} // namespace scqt
