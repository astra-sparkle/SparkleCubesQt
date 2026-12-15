"""Application entry point for the SparkleCubes Qt frontend."""

from __future__ import annotations

import asyncio
import sys
from pathlib import Path

from PySide6.QtCore import QUrl
from PySide6.QtGui import QGuiApplication
from PySide6.QtQml import QQmlApplicationEngine
from qasync import QEventLoop

from sparkle_cubes.application.service import PackageService
from sparkle_cubes.core.backend import CoreBackend
from sparkle_cubes.core.config import BackendConfig
from sparkle_cubes.core.plugins import BackendCatalog, PluginController
from sparkle_cubes.core.registry import ProviderRegistry

from sparkle_cubes_qt.interface.bridge import QtBackendBridge
from sparkle_cubes_qt.style.theme import ThemeManager


def build_service() -> PackageService:
    config = BackendConfig.load()
    registry = ProviderRegistry()
    controller = PluginController(
        registry=registry,
        catalog=BackendCatalog.from_config(config),
        system_store=config.system_plugin_dir,
        user_store=config.user_plugin_dir or config.backend_store,
    )
    backend = CoreBackend(registry, config=config, plugin_controller=controller)
    return PackageService(backend)


def main() -> int:
    app = QGuiApplication(sys.argv)
    app.setApplicationName("SparkleCubesQt")
    app.setOrganizationName("SparkleCubes")

    ui_dir = Path(__file__).parent / "ui"
    engine = QQmlApplicationEngine()
    engine.addImportPath(str(ui_dir))

    theme = ThemeManager(parent=app)
    bridge = QtBackendBridge(build_service(), theme, parent=app)
    context = engine.rootContext()
    context.setContextProperty("bridge", bridge)
    context.setContextProperty("theme", theme)

    engine.load(QUrl.fromLocalFile(str(ui_dir / "main.qml")))
    if not engine.rootObjects():
        return 1

    loop = QEventLoop(app)
    asyncio.set_event_loop(loop)
    app.aboutToQuit.connect(loop.stop)
    bridge.initialize()
    with loop:
        loop.run_forever()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
