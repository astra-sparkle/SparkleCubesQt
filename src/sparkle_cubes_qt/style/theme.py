"""Theme selection and Qt-derived accent color."""

from __future__ import annotations

from PySide6.QtCore import QObject, QSettings, Property, Signal, Slot
from PySide6.QtGui import QGuiApplication, QPalette
from PySide6.QtCore import Qt

from sparkle_cubes_qt.style.palette import RGB, derive_accent, ensure_contrast, rgb_to_hex

LIGHT_TOKENS: dict[str, RGB] = {
    "background": (242, 243, 245),
    "surface": (255, 255, 255),
    "card": (255, 255, 255),
    "border": (214, 218, 222),
    "text": (31, 35, 40),
    "muted": (106, 115, 125),
    "success": (30, 122, 73),
    "danger": (192, 57, 43),
}

DARK_TOKENS: dict[str, RGB] = {
    "background": (24, 26, 30),
    "surface": (34, 37, 42),
    "card": (40, 44, 50),
    "border": (62, 68, 76),
    "text": (236, 239, 242),
    "muted": (158, 167, 176),
    "success": (86, 196, 132),
    "danger": (232, 110, 96),
}

MODE_SYSTEM = "system"
MODE_LIGHT = "light"
MODE_DARK = "dark"
VALID_MODES = (MODE_SYSTEM, MODE_LIGHT, MODE_DARK)


def _nearest_rgb(color) -> RGB:
    return (color.red(), color.green(), color.blue())


class ThemeManager(QObject):
    changed = Signal()

    def __init__(self, settings: QSettings | None = None, parent=None) -> None:
        super().__init__(parent)
        self._settings = settings or QSettings("SparkleCubes", "SparkleCubesQt")
        stored = self._settings.value("appearance/mode", MODE_SYSTEM)
        self._mode = stored if stored in VALID_MODES else MODE_SYSTEM
        app = QGuiApplication.instance()
        if app is not None:
            app.paletteChanged.connect(self.changed)
        self._tokens: dict[str, RGB] = {}
        self._accent: RGB = (47, 124, 246)
        self._recompute()

    # ---- theme resolution -------------------------------------------------
    def _system_is_dark(self) -> bool:
        app = QGuiApplication.instance()
        if app is None:
            return False
        palette = app.palette()
        window = palette.color(QPalette.ColorRole.Window)
        return window.lightness() < 128

    def _resolve_tokens(self) -> dict[str, RGB]:
        if self._mode == MODE_LIGHT:
            return dict(LIGHT_TOKENS)
        if self._mode == MODE_DARK:
            return dict(DARK_TOKENS)
        app = QGuiApplication.instance()
        if app is None:
            return dict(LIGHT_TOKENS)
        palette = app.palette()
        window = _nearest_rgb(palette.color(QPalette.ColorRole.Window))
        base = palette.color(QPalette.ColorRole.Base)
        text = palette.color(QPalette.ColorRole.Text)
        muted = palette.color(QPalette.ColorRole.PlaceholderText)
        border = palette.color(QPalette.ColorRole.Mid)
        tokens = {
            "background": window,
            "surface": _nearest_rgb(base),
            "card": _nearest_rgb(base),
            "border": _nearest_rgb(border),
            "text": _nearest_rgb(text),
            "muted": _nearest_rgb(muted),
            "success": LIGHT_TOKENS["success"] if not self._system_is_dark() else DARK_TOKENS["success"],
            "danger": LIGHT_TOKENS["danger"] if not self._system_is_dark() else DARK_TOKENS["danger"],
        }
        return tokens

    def _system_highlight(self) -> RGB:
        app = QGuiApplication.instance()
        if app is not None:
            highlight = app.palette().color(QPalette.ColorRole.Highlight)
            if highlight.isValid():
                return _nearest_rgb(highlight)
        # Weak fallback: Kirigami theme accent is not imported here; use a neutral blue.
        return (47, 124, 246)

    def _recompute(self) -> None:
        self._tokens = self._resolve_tokens()
        accent = derive_accent(self._system_highlight(), self._tokens["surface"])
        self._accent = ensure_contrast(accent, self._tokens["surface"], 4.5)

    # ---- QML properties ---------------------------------------------------
    def _hex(self, name: str) -> str:
        return rgb_to_hex(self._tokens[name])

    @Property(str, notify=changed)
    def mode(self) -> str:
        return self._mode

    @Property(str, notify=changed)
    def accent(self) -> str:
        return rgb_to_hex(self._accent)

    @Property(str, notify=changed)
    def onAccent(self) -> str:
        # Pick readable foreground for the accent background.
        return "#ffffff" if _luminance(self._accent) < 0.55 else "#1f2328"

    @Property(str, notify=changed)
    def background(self) -> str:
        return self._hex("background")

    @Property(str, notify=changed)
    def surface(self) -> str:
        return self._hex("surface")

    @Property(str, notify=changed)
    def card(self) -> str:
        return self._hex("card")

    @Property(str, notify=changed)
    def border(self) -> str:
        return self._hex("border")

    @Property(str, notify=changed)
    def text(self) -> str:
        return self._hex("text")

    @Property(str, notify=changed)
    def muted(self) -> str:
        return self._hex("muted")

    @Property(str, notify=changed)
    def success(self) -> str:
        return self._hex("success")

    @Property(str, notify=changed)
    def danger(self) -> str:
        return self._hex("danger")

    @Slot(str)
    def setMode(self, mode: str) -> None:
        if mode not in VALID_MODES or mode == self._mode:
            return
        self._mode = mode
        self._settings.setValue("appearance/mode", mode)
        self._recompute()
        self.changed.emit()


def _luminance(color: RGB) -> float:
    from sparkle_cubes_qt.style.palette import relative_luminance

    return relative_luminance(color)
