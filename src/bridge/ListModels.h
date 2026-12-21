#pragma once

#include <QAbstractListModel>
#include <QSet>
#include <QStringList>
#include <QVector>

#include "core/Types.h"

namespace scqt {

class PackageListModel : public QAbstractListModel {
    Q_OBJECT

public:
    enum Role {
        PackageIdRole = Qt::UserRole + 1,
        NameRole,
        VersionRole,
        SourceRole,
        DescriptionRole,
        InstallSizeRole,
        DownloadSizeRole,
        AuthorRole,
        LastUpdateRole,
        SourceWarningRole,
        InstallSizeTextRole,
        DownloadSizeTextRole,
    };

    explicit PackageListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setItems(const QVector<Package> &items);
    Q_INVOKABLE int count() const { return items_.size(); }

private:
    QVector<Package> items_;
};

class UpdateListModel : public QAbstractListModel {
    Q_OBJECT

public:
    enum Role {
        PackageIdRole = Qt::UserRole + 1,
        NameRole,
        OldVersionRole,
        NewVersionRole,
        SourceRole,
        DownloadSizeRole,
        DownloadSizeTextRole,
        SelectedRole,
    };

    explicit UpdateListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    void setItems(const QVector<UpdateItem> &items);
    Q_INVOKABLE int count() const { return items_.size(); }
    QStringList selectedIds() const;
    QStringList excludedIds() const;

    Q_INVOKABLE void setSelected(const QString &packageId, bool selected);
    Q_INVOKABLE void selectAll();
    Q_INVOKABLE void clearSelection();

signals:
    void selectionChanged();

private:
    void refreshSelection();

    QVector<UpdateItem> items_;
    QSet<QString> selected_;
};

class PluginListModel : public QAbstractListModel {
    Q_OBJECT

public:
    enum Role {
        PluginIdRole = Qt::UserRole + 1,
        PluginNameRole,
        DescriptionRole,
        RepositoryRole,
        VersionRole,
        KindRole,
        InstalledVersionRole,
        CompatibleRole,
        InstallableRole,
        ReasonRole,
        BackendRoleRole,
        FeaturesRole,
        InstalledRole,
    };

    explicit PluginListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setItems(const QVector<BackendStatus> &items);
    Q_INVOKABLE int count() const { return items_.size(); }

private:
    QVector<BackendStatus> items_;
};

} // namespace scqt
