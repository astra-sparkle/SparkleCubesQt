"""QML-facing bridge over the SparkleCubes application service."""

from __future__ import annotations

import asyncio
from collections.abc import Coroutine
from typing import Any

from PySide6.QtCore import Property, QObject, Signal, Slot

from sparkle_cubes import __version__ as core_version

from sparkle_cubes_qt._version import __version__ as frontend_version
from sparkle_cubes_qt.style.theme import ThemeManager

from .models import PackageListModel, PluginListModel, UpdateListModel
from .protocol import apply_all_updates


class QtBackendBridge(QObject):
    stateChanged = Signal()
    warningChanged = Signal()
    confirmChanged = Signal()

    def __init__(self, service, theme: ThemeManager, parent=None) -> None:
        super().__init__(parent)
        self.service = service
        self.theme = theme
        self.packages = PackageListModel(self)
        self.installed = PackageListModel(self)
        self.updates = UpdateListModel(self)
        self.plugins = PluginListModel(self)
        self.updates.selectionChanged.connect(self.stateChanged)

        self._top_page = "install"
        self._install_subpage = "browse"
        self._search_mode = "type"
        self._search_query = ""
        self._source = ""
        self._sources: list[str] = []
        self._busy = False
        self._status_kind = "ready"
        self._status_text = "就绪"

        self._warning_visible = False
        self._warning_title = ""
        self._warning_message = ""
        self._warning_can_reload = False

        self._confirm_visible = False
        self._confirm_name = ""
        self._confirm_version = ""
        self._confirm_source = ""
        self._confirm_package_id = ""
        self._confirm_risk = ""
        self._pending_install: tuple[str, str | None] | None = None
        self._tasks: set[asyncio.Task] = set()

    # ---- async plumbing ---------------------------------------------------
    def _spawn(self, coro: Coroutine[Any, Any, Any]) -> None:
        task = asyncio.ensure_future(coro)
        self._tasks.add(task)
        task.add_done_callback(self._tasks.discard)

    async def _guard(self, coro: Coroutine[Any, Any, Any], label: str) -> None:
        self._set_busy(True, label)
        try:
            await coro
        except Exception as exc:  # noqa: BLE001 - surfaced in UI
            self._show_warning(label, f"{type(exc).__name__}: {exc}", can_reload=False)
            self._set_status("error", "失败")
        finally:
            self._set_busy(False)

    def _set_busy(self, busy: bool, label: str | None = None) -> None:
        self._busy = busy
        if busy:
            self._status_kind = "busy"
            self._status_text = label or "加载中"
        self.stateChanged.emit()

    def _set_status(self, kind: str, text: str) -> None:
        self._status_kind = kind
        self._status_text = text
        self.stateChanged.emit()

    # ---- warning ----------------------------------------------------------
    def _show_warning(self, title: str, message: str, *, can_reload: bool) -> None:
        self._warning_visible = True
        self._warning_title = title
        self._warning_message = message
        self._warning_can_reload = can_reload
        self.warningChanged.emit()

    def _clear_warning(self) -> None:
        self._warning_visible = False
        self.warningChanged.emit()

    # ---- startup ----------------------------------------------------------
    @Slot()
    def initialize(self) -> None:
        self._spawn(self._initialize())

    async def _initialize(self) -> None:
        await self._guard(self._initialize_inner(), "初始化")

    async def _initialize_inner(self) -> None:
        loaded = await self.service.load_plugins()
        if loaded.error:
            self._show_warning("插件加载", loaded.error, can_reload=True)
        await self._reload_sources(prompt_warning=False)
        await self._refresh_current()

    async def _reload_sources(self, *, prompt_warning: bool = True) -> None:
        result = await self.service.reload_providers()
        self._collect_sources()
        if result.error and prompt_warning:
            self._show_warning("软件源错误", result.error, can_reload=True)
        self.stateChanged.emit()

    def _collect_sources(self) -> None:
        registry = getattr(getattr(self.service, "backend", None), "registry", None)
        names: list[str] = []
        if registry is not None:
            for provider in registry.providers:
                source = getattr(provider, "source", None)
                label = source if isinstance(source, str) and source else type(provider).__name__
                if label not in names:
                    names.append(label)
        self._sources = names
        if self._source and self._source not in names:
            self._source = ""

    # ---- data refresh -----------------------------------------------------
    async def _refresh_current(self) -> None:
        page = self._top_page
        if page == "install":
            if self._install_subpage == "installed":
                await self._load_installed()
            elif self._install_subpage == "updates":
                await self._load_updates()
            else:
                await self._load_browse()
        elif page == "search":
            await self._load_search()
        elif page == "manage":
            if self._install_subpage == "updates":
                await self._load_updates()
            else:
                await self._load_installed()
        elif page == "settings":
            await self._load_plugins()

    def _source_or_none(self) -> str | None:
        return self._source or None

    async def _load_browse(self) -> None:
        result = await self.service.search_packages("", self._source_or_none())
        self.packages.set_items(list(result.data))
        # Empty candidates are normal (Providers may only support keyword search).
        if result.error:
            self._show_warning("刷新可安装应用", result.error, can_reload=True)
        self._set_status("ready", "就绪")

    async def _load_search(self) -> None:
        query = self._search_query.strip()
        if not query:
            return
        result = await self.service.search_packages(query, self._source_or_none())
        # Previous results remain visible until this response arrives.
        self.packages.set_items(list(result.data))
        if result.error:
            self._show_warning("搜索失败", result.error, can_reload=True)
        self._set_status("ready", "就绪")

    async def _load_installed(self) -> None:
        result = await self.service.refresh_packages()
        items = list(result.data)
        if self._source:
            items = [item for item in items if item.source.casefold() == self._source.casefold()]
        self.installed.set_items(items)
        if result.error:
            self._show_warning("读取已安装软件包", result.error, can_reload=True)
        self._set_status("ready", "就绪")

    async def _load_updates(self) -> None:
        result = await self.service.refresh_updates()
        items = list(result.data)
        if self._source:
            items = [item for item in items if item.source.casefold() == self._source.casefold()]
        self.updates.set_items(items)
        if result.error:
            self._show_warning("检查更新", result.error, can_reload=True)
        self._set_status("ready", "就绪")

    async def _load_plugins(self) -> None:
        result = await self.service.list_plugins()
        self.plugins.set_items(list(result.data))
        if result.error:
            self._show_warning("读取后端插件", result.error, can_reload=False)
        self._set_status("ready", "就绪")

    # ---- actions ----------------------------------------------------------
    @Slot()
    def refresh(self) -> None:
        self._clear_warning()
        self._spawn(self._guard(self._refresh_current(), "刷新"))

    @Slot()
    def reloadProviders(self) -> None:
        self._clear_warning()
        self._spawn(self._guard(self._reload_and_refresh(), "重载软件源"))

    async def _reload_and_refresh(self) -> None:
        await self._reload_sources()
        await self._refresh_current()

    @Slot(str)
    def selectSource(self, source: str) -> None:
        if source == self._source:
            return
        self._source = source
        self.stateChanged.emit()
        self._spawn(self._guard(self._refresh_current(), "切换来源"))

    @Slot(str)
    def setTopPage(self, page: str) -> None:
        if page not in ("install", "search", "manage", "settings"):
            return
        if page == self._top_page:
            return
        self._top_page = page
        if page == "manage" and self._install_subpage == "browse":
            self._install_subpage = "installed"
        self._clear_warning()
        self.stateChanged.emit()
        self._spawn(self._guard(self._refresh_current(), "加载页面"))

    @Slot(str)
    def setInstallSubpage(self, subpage: str) -> None:
        if subpage not in ("browse", "installed", "updates") or subpage == self._install_subpage:
            return
        self._install_subpage = subpage
        self.stateChanged.emit()
        self._spawn(self._guard(self._refresh_current(), "切换页面"))

    @Slot(str)
    def setManageSubpage(self, subpage: str) -> None:
        if subpage not in ("installed", "updates") or subpage == self._install_subpage:
            return
        self._install_subpage = subpage
        self.stateChanged.emit()
        self._spawn(self._guard(self._refresh_current(), "切换页面"))

    @Slot(str)
    def setSearchMode(self, mode: str) -> None:
        if mode not in ("type", "installed") or mode == self._search_mode:
            return
        self._search_mode = mode
        self.stateChanged.emit()
        if self._top_page == "search" and self._search_query.strip():
            self._spawn(self._guard(self._load_search(), "搜索"))

    @Slot(str)
    def runSearch(self, query: str) -> None:
        self._search_query = query
        self._clear_warning()
        self.stateChanged.emit()
        self._spawn(self._guard(self._load_search(), "搜索"))

    @Slot(str, str)
    def requestInstall(self, package_id: str, source: str) -> None:
        self._clear_warning()
        self._spawn(self._guard(self._resolve_install(package_id, source), "解析软件包"))

    async def _resolve_install(self, package_id: str, source: str) -> None:
        result = await self.service.resolve_package(package_id, source or None)
        package = result.data
        if result.error or package is None:
            message = result.error or f"未找到软件包：{package_id}"
            self._show_warning("无法安装", message, can_reload=False)
            self._set_status("error", "失败")
            return
        if package.source_warning:
            self._confirm_name = package.name
            self._confirm_version = package.version
            self._confirm_source = package.source
            self._confirm_package_id = package.id
            self._confirm_risk = package.source_warning
            self._pending_install = (package.id, package.source)
            self._confirm_visible = True
            self.confirmChanged.emit()
            return
        await self._do_install(package.id, package.source)

    @Slot()
    def confirmInstall(self) -> None:
        pending = self._pending_install
        self._confirm_visible = False
        self._pending_install = None
        self.confirmChanged.emit()
        if pending is not None:
            package_id, source = pending
            self._spawn(self._guard(self._do_install(package_id, source), "安装"))

    @Slot()
    def cancelConfirm(self) -> None:
        self._confirm_visible = False
        self._pending_install = None
        self.confirmChanged.emit()

    async def _do_install(self, package_id: str, source: str | None) -> None:
        self._set_status("busy", "安装中")
        result = await self.service.install(package_id, source)
        if result.error:
            self._show_warning("安装失败", result.error, can_reload=False)
            self._set_status("error", "失败")
        else:
            self._set_status("ready", "就绪")
        await self._refresh_current()

    @Slot(str, str)
    def requestUninstall(self, package_id: str, source: str) -> None:
        self._clear_warning()
        self._spawn(self._guard(self._do_uninstall(package_id, source), "卸载"))

    async def _do_uninstall(self, package_id: str, source: str | None) -> None:
        self._set_status("busy", "卸载中")
        result = await self.service.uninstall(package_id, source or None)
        if result.error:
            self._show_warning("卸载失败", result.error, can_reload=False)
            self._set_status("error", "失败")
        else:
            self._set_status("ready", "就绪")
        await self._refresh_current()

    @Slot()
    def updateAll(self) -> None:
        self._clear_warning()
        exclude = self.updates.excluded_ids()
        self._spawn(self._guard(self._do_update_all(exclude), "更新全部"))

    async def _do_update_all(self, exclude: list[str]) -> None:
        self._set_status("busy", "更新中")
        outcome = await apply_all_updates(self.service, exclude)
        if outcome.errors:
            self._show_warning("更新失败", "\n".join(outcome.errors), can_reload=False)
            self._set_status("error", "失败")
        else:
            self._set_status("ready", "就绪")
        await self._refresh_current()

    # ---- plugins ----------------------------------------------------------
    @Slot(str)
    def installPlugin(self, plugin_id: str) -> None:
        self._clear_warning()
        self._spawn(self._guard(self._do_install_plugin(plugin_id), "安装插件"))

    async def _do_install_plugin(self, plugin_id: str) -> None:
        result = await self.service.install_plugin(plugin_id)
        if result.error:
            self._show_warning("安装插件失败", result.error, can_reload=False)
        await self._load_plugins()

    @Slot(str, str, str, str, bool)
    def installPluginFromUrl(
        self, url: str, sha256: str, name: str, _unused: str, confirmed: bool
    ) -> None:
        self._clear_warning()
        self._spawn(
            self._guard(
                self._do_install_plugin_url(
                    url, sha256 or None, name or None, confirmed
                ),
                "安装第三方插件",
            )
        )

    async def _do_install_plugin_url(
        self, url: str, sha256: str | None, name: str | None, confirmed: bool
    ) -> None:
        result = await self.service.install_plugin_from_url(
            url, sha256=sha256, confirmed=confirmed, name=name
        )
        if result.error:
            self._show_warning("安装第三方插件失败", result.error, can_reload=False)
        await self._load_plugins()

    @Slot(str)
    def uninstallPlugin(self, plugin_id: str) -> None:
        self._clear_warning()
        self._spawn(self._guard(self._do_uninstall_plugin(plugin_id), "卸载插件"))

    async def _do_uninstall_plugin(self, plugin_id: str) -> None:
        result = await self.service.uninstall_plugin(plugin_id)
        if result.error:
            self._show_warning("卸载插件失败", result.error, can_reload=False)
        await self._load_plugins()

    @Slot(str)
    def reloadPlugins(self, plugin_id: str) -> None:
        self._clear_warning()
        self._spawn(self._guard(self._do_reload_plugins(plugin_id or None), "重载插件"))

    async def _do_reload_plugins(self, plugin_id: str | None) -> None:
        result = await self.service.reload_plugins(plugin_id)
        if result.error:
            self._show_warning("重载插件失败", result.error, can_reload=False)
        await self._load_plugins()

    # ---- warning actions --------------------------------------------------
    @Slot()
    def clearWarning(self) -> None:
        self._clear_warning()

    @Slot()
    def reloadFromWarning(self) -> None:
        self.reloadProviders()

    # ---- properties -------------------------------------------------------
    @Property(str, notify=stateChanged)
    def topPage(self) -> str:
        return self._top_page

    @Property(str, notify=stateChanged)
    def installSubpage(self) -> str:
        return self._install_subpage

    @Property(str, notify=stateChanged)
    def searchMode(self) -> str:
        return self._search_mode

    @Property(str, notify=stateChanged)
    def searchQuery(self) -> str:
        return self._search_query

    @Property(str, notify=stateChanged)
    def sourceFilter(self) -> str:
        return self._source

    @Property("QVariantList", notify=stateChanged)
    def sources(self) -> list[str]:
        return self._sources

    @Property(bool, notify=stateChanged)
    def busy(self) -> bool:
        return self._busy

    @Property(str, notify=stateChanged)
    def statusKind(self) -> str:
        return self._status_kind

    @Property(str, notify=stateChanged)
    def statusText(self) -> str:
        return self._status_text

    @Property(QObject, constant=True)
    def packageModel(self) -> PackageListModel:
        return self.packages

    @Property(QObject, constant=True)
    def installedModel(self) -> PackageListModel:
        return self.installed

    @Property(QObject, constant=True)
    def updateModel(self) -> UpdateListModel:
        return self.updates

    @Property(QObject, constant=True)
    def pluginModel(self) -> PluginListModel:
        return self.plugins

    @Property(int, notify=stateChanged)
    def selectedUpdateCount(self) -> int:
        return len(self.updates.selected_ids())

    @Property(int, notify=stateChanged)
    def excludedUpdateCount(self) -> int:
        return len(self.updates.excluded_ids())

    @Property(int, notify=stateChanged)
    def updateCount(self) -> int:
        return self.updates.rowCount()

    # warning
    @Property(bool, notify=warningChanged)
    def warningVisible(self) -> bool:
        return self._warning_visible

    @Property(str, notify=warningChanged)
    def warningTitle(self) -> str:
        return self._warning_title

    @Property(str, notify=warningChanged)
    def warningMessage(self) -> str:
        return self._warning_message

    @Property(bool, notify=warningChanged)
    def warningCanReload(self) -> bool:
        return self._warning_can_reload

    # confirm dialog
    @Property(bool, notify=confirmChanged)
    def confirmVisible(self) -> bool:
        return self._confirm_visible

    @Property(str, notify=confirmChanged)
    def confirmName(self) -> str:
        return self._confirm_name

    @Property(str, notify=confirmChanged)
    def confirmVersion(self) -> str:
        return self._confirm_version

    @Property(str, notify=confirmChanged)
    def confirmSource(self) -> str:
        return self._confirm_source

    @Property(str, notify=confirmChanged)
    def confirmPackageId(self) -> str:
        return self._confirm_package_id

    @Property(str, notify=confirmChanged)
    def confirmRisk(self) -> str:
        return self._confirm_risk

    # versions (settings page placeholder can use them later)
    @Property(str, constant=True)
    def coreVersion(self) -> str:
        return core_version

    @Property(str, constant=True)
    def frontendVersion(self) -> str:
        return frontend_version
