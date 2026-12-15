"""QAbstractListModel wrappers around application-layer dataclasses."""

from __future__ import annotations

from PySide6.QtCore import (
    QAbstractListModel,
    QByteArray,
    QModelIndex,
    Qt,
    Signal,
    Slot,
)

from sparkle_cubes.core.models import Package, UpdateItem
from sparkle_cubes.core.plugins.models import BackendStatus


def _pretty_size(size: int | None) -> str:
    if size is None:
        return ""
    value = float(size)
    for unit in ("B", "KB", "MB", "GB", "TB"):
        if value < 1024 or unit == "TB":
            if unit == "B":
                return f"{int(value)} B"
            return f"{value:.1f} {unit}"
        value /= 1024
    return ""


PACKAGE_ROLES = [
    "packageId",
    "name",
    "version",
    "source",
    "description",
    "installSize",
    "downloadSize",
    "author",
    "lastUpdate",
    "sourceWarning",
    "installSizeText",
    "downloadSizeText",
]


class PackageListModel(QAbstractListModel):
    def __init__(self, parent=None) -> None:
        super().__init__(parent)
        self._items: list[Package] = []

    def rowCount(self, parent: QModelIndex = QModelIndex()) -> int:
        if parent.isValid():
            return 0
        return len(self._items)

    def roleNames(self) -> dict[int, QByteArray]:
        return {
            Qt.ItemDataRole.UserRole + index: QByteArray(name.encode())
            for index, name in enumerate(PACKAGE_ROLES)
        }

    def data(self, index: QModelIndex, role: int = Qt.ItemDataRole.DisplayRole):
        if not index.isValid() or not 0 <= index.row() < len(self._items):
            return None
        item = self._items[index.row()]
        name = PACKAGE_ROLES[role - Qt.ItemDataRole.UserRole]
        if name == "packageId":
            return item.id
        if name in ("installSizeText",):
            return _pretty_size(item.install_size)
        if name in ("downloadSizeText",):
            return _pretty_size(item.download_size)
        if name in ("installSize",):
            return item.install_size or 0
        if name in ("downloadSize",):
            return item.download_size or 0
        value = getattr(item, name)
        return "" if value is None else value

    def set_items(self, items: list[Package]) -> None:
        self.beginResetModel()
        self._items = list(items)
        self.endResetModel()

    @Slot(result=int)
    def count(self) -> int:
        return len(self._items)


UPDATE_ROLES = [
    "packageId",
    "name",
    "oldVersion",
    "newVersion",
    "source",
    "downloadSize",
    "downloadSizeText",
    "selected",
]


class UpdateListModel(QAbstractListModel):
    selectionChanged = Signal()

    def __init__(self, parent=None) -> None:
        super().__init__(parent)
        self._items: list[UpdateItem] = []
        self._selected: set[str] = set()

    def rowCount(self, parent: QModelIndex = QModelIndex()) -> int:
        if parent.isValid():
            return 0
        return len(self._items)

    def roleNames(self) -> dict[int, QByteArray]:
        return {
            Qt.ItemDataRole.UserRole + index: QByteArray(name.encode())
            for index, name in enumerate(UPDATE_ROLES)
        }

    def data(self, index: QModelIndex, role: int = Qt.ItemDataRole.DisplayRole):
        if not index.isValid() or not 0 <= index.row() < len(self._items):
            return None
        item = self._items[index.row()]
        name = UPDATE_ROLES[role - Qt.ItemDataRole.UserRole]
        if name == "packageId":
            return item.package_id
        if name == "downloadSizeText":
            return _pretty_size(item.download_size)
        if name == "downloadSize":
            return item.download_size or 0
        if name == "selected":
            return item.package_id in self._selected
        return getattr(item, name)

    def flags(self, index: QModelIndex):
        base = super().flags(index)
        if index.isValid():
            return base | Qt.ItemFlag.ItemIsUserCheckable
        return base

    def set_items(self, items: list[UpdateItem]) -> None:
        self.beginResetModel()
        self._items = list(items)
        self._selected = {item.package_id for item in self._items}
        self.endResetModel()

    def selected_ids(self) -> list[str]:
        return [item.package_id for item in self._items if item.package_id in self._selected]

    def excluded_ids(self) -> list[str]:
        return [item.package_id for item in self._items if item.package_id not in self._selected]

    @Slot(str, bool)
    def setSelected(self, package_id: str, selected: bool) -> None:
        if selected:
            self._selected.add(package_id)
        else:
            self._selected.discard(package_id)
        for row, item in enumerate(self._items):
            if item.package_id == package_id:
                model_index = self.index(row, 0)
                self.dataChanged.emit(
                    model_index,
                    model_index,
                    [Qt.ItemDataRole.UserRole + UPDATE_ROLES.index("selected")],
                )
                break
        self.selectionChanged.emit()

    @Slot()
    def selectAll(self) -> None:
        self._selected = {item.package_id for item in self._items}
        self._refresh_selection()

    @Slot()
    def clearSelection(self) -> None:
        self._selected.clear()
        self._refresh_selection()

    def _refresh_selection(self) -> None:
        if not self._items:
            self.selectionChanged.emit()
            return
        role = Qt.ItemDataRole.UserRole + UPDATE_ROLES.index("selected")
        self.dataChanged.emit(self.index(0, 0), self.index(len(self._items) - 1, 0), [role])
        self.selectionChanged.emit()


PLUGIN_ROLES = [
    "pluginId",
    "name",
    "description",
    "repository",
    "version",
    "kind",
    "installedVersion",
    "compatible",
    "installable",
    "reason",
    "role",
    "features",
    "installed",
]


class PluginListModel(QAbstractListModel):
    def __init__(self, parent=None) -> None:
        super().__init__(parent)
        self._items: list[BackendStatus] = []

    def rowCount(self, parent: QModelIndex = QModelIndex()) -> int:
        if parent.isValid():
            return 0
        return len(self._items)

    def roleNames(self) -> dict[int, QByteArray]:
        return {
            Qt.ItemDataRole.UserRole + index: QByteArray(name.encode())
            for index, name in enumerate(PLUGIN_ROLES)
        }

    def data(self, index: QModelIndex, role: int = Qt.ItemDataRole.DisplayRole):
        if not index.isValid() or not 0 <= index.row() < len(self._items):
            return None
        item = self._items[index.row()]
        name = PLUGIN_ROLES[role - Qt.ItemDataRole.UserRole]
        if name == "pluginId":
            return item.id
        if name == "installedVersion":
            return item.installed_version or ""
        if name == "installed":
            return item.installed_version is not None
        if name == "features":
            return ", ".join(item.features)
        if name == "reason":
            return item.reason or ""
        value = getattr(item, name)
        return "" if value is None else value

    def set_items(self, items: list[BackendStatus]) -> None:
        self.beginResetModel()
        self._items = list(items)
        self.endResetModel()
