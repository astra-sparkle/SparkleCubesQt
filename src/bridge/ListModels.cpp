#include "ListModels.h"

#include "Protocol.h"

namespace scqt {

PackageListModel::PackageListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int PackageListModel::rowCount(const QModelIndex &parent) const {
    return parent.isValid() ? 0 : items_.size();
}

QVariant PackageListModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= items_.size()) {
        return {};
    }
    const Package &item = items_.at(index.row());
    switch (role) {
    case PackageIdRole:
        return item.id;
    case NameRole:
        return item.name;
    case VersionRole:
        return item.version;
    case SourceRole:
        return item.source;
    case DescriptionRole:
        return item.description;
    case InstallSizeRole:
        return item.installSize.value_or(0);
    case DownloadSizeRole:
        return item.downloadSize.value_or(0);
    case AuthorRole:
        return item.author;
    case LastUpdateRole:
        return item.lastUpdate;
    case SourceWarningRole:
        return item.sourceWarning;
    case InstallSizeTextRole:
        return formatSize(item.installSize);
    case DownloadSizeTextRole:
        return formatSize(item.downloadSize);
    default:
        return {};
    }
}

QHash<int, QByteArray> PackageListModel::roleNames() const {
    return {
        {PackageIdRole, "packageId"},
        {NameRole, "name"},
        {VersionRole, "version"},
        {SourceRole, "source"},
        {DescriptionRole, "description"},
        {InstallSizeRole, "installSize"},
        {DownloadSizeRole, "downloadSize"},
        {AuthorRole, "author"},
        {LastUpdateRole, "lastUpdate"},
        {SourceWarningRole, "sourceWarning"},
        {InstallSizeTextRole, "installSizeText"},
        {DownloadSizeTextRole, "downloadSizeText"},
    };
}

void PackageListModel::setItems(const QVector<Package> &items) {
    beginResetModel();
    items_ = items;
    endResetModel();
}

UpdateListModel::UpdateListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int UpdateListModel::rowCount(const QModelIndex &parent) const {
    return parent.isValid() ? 0 : items_.size();
}

QVariant UpdateListModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= items_.size()) {
        return {};
    }
    const UpdateItem &item = items_.at(index.row());
    switch (role) {
    case PackageIdRole:
        return item.packageId;
    case NameRole:
        return item.name;
    case OldVersionRole:
        return item.oldVersion;
    case NewVersionRole:
        return item.newVersion;
    case SourceRole:
        return item.source;
    case DownloadSizeRole:
        return item.downloadSize.value_or(0);
    case DownloadSizeTextRole:
        return formatSize(item.downloadSize);
    case SelectedRole:
        return selected_.contains(item.packageId);
    default:
        return {};
    }
}

QHash<int, QByteArray> UpdateListModel::roleNames() const {
    return {
        {PackageIdRole, "packageId"},
        {NameRole, "name"},
        {OldVersionRole, "oldVersion"},
        {NewVersionRole, "newVersion"},
        {SourceRole, "source"},
        {DownloadSizeRole, "downloadSize"},
        {DownloadSizeTextRole, "downloadSizeText"},
        {SelectedRole, "selected"},
    };
}

Qt::ItemFlags UpdateListModel::flags(const QModelIndex &index) const {
    Qt::ItemFlags base = QAbstractListModel::flags(index);
    if (index.isValid()) {
        base |= Qt::ItemIsUserCheckable;
    }
    return base;
}

void UpdateListModel::setItems(const QVector<UpdateItem> &items) {
    beginResetModel();
    items_ = items;
    selected_.clear();
    for (const UpdateItem &item : items_) {
        selected_.insert(item.packageId);
    }
    endResetModel();
}

QStringList UpdateListModel::selectedIds() const {
    QStringList ids;
    for (const UpdateItem &item : items_) {
        if (selected_.contains(item.packageId)) {
            ids.append(item.packageId);
        }
    }
    return ids;
}

QStringList UpdateListModel::excludedIds() const {
    QStringList ids;
    for (const UpdateItem &item : items_) {
        if (!selected_.contains(item.packageId)) {
            ids.append(item.packageId);
        }
    }
    return ids;
}

void UpdateListModel::setSelected(const QString &packageId, bool selected) {
    if (selected) {
        selected_.insert(packageId);
    } else {
        selected_.remove(packageId);
    }
    for (int row = 0; row < items_.size(); ++row) {
        if (items_.at(row).packageId == packageId) {
            const QModelIndex modelIndex = index(row, 0);
            emit dataChanged(modelIndex, modelIndex, {SelectedRole});
            break;
        }
    }
    emit selectionChanged();
}

void UpdateListModel::selectAll() {
    selected_.clear();
    for (const UpdateItem &item : items_) {
        selected_.insert(item.packageId);
    }
    refreshSelection();
}

void UpdateListModel::clearSelection() {
    selected_.clear();
    refreshSelection();
}

void UpdateListModel::refreshSelection() {
    if (items_.isEmpty()) {
        emit selectionChanged();
        return;
    }
    emit dataChanged(
        index(0, 0),
        index(items_.size() - 1, 0),
        {SelectedRole}
    );
    emit selectionChanged();
}

PluginListModel::PluginListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int PluginListModel::rowCount(const QModelIndex &parent) const {
    return parent.isValid() ? 0 : items_.size();
}

QVariant PluginListModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= items_.size()) {
        return {};
    }
    const BackendStatus &item = items_.at(index.row());
    switch (role) {
    case PluginIdRole:
        return item.id;
    case PluginNameRole:
        return item.name;
    case DescriptionRole:
        return item.description;
    case RepositoryRole:
        return item.repository;
    case VersionRole:
        return item.version;
    case KindRole:
        return item.kind;
    case InstalledVersionRole:
        return item.installedVersion;
    case CompatibleRole:
        return item.compatible;
    case InstallableRole:
        return item.installable;
    case ReasonRole:
        return item.reason;
    case BackendRoleRole:
        return item.role;
    case FeaturesRole:
        return item.features.join(QStringLiteral(", "));
    case InstalledRole:
        return item.installed();
    default:
        return {};
    }
}

QHash<int, QByteArray> PluginListModel::roleNames() const {
    return {
        {PluginIdRole, "pluginId"},
        {PluginNameRole, "name"},
        {DescriptionRole, "description"},
        {RepositoryRole, "repository"},
        {VersionRole, "version"},
        {KindRole, "kind"},
        {InstalledVersionRole, "installedVersion"},
        {CompatibleRole, "compatible"},
        {InstallableRole, "installable"},
        {ReasonRole, "reason"},
        {BackendRoleRole, "role"},
        {FeaturesRole, "features"},
        {InstalledRole, "installed"},
    };
}

void PluginListModel::setItems(const QVector<BackendStatus> &items) {
    beginResetModel();
    items_ = items;
    endResetModel();
}

} // namespace scqt
