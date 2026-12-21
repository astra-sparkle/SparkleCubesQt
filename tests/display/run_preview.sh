#!/usr/bin/env bash
set -euo pipefail

# Build and run the persistent display-preview launcher.
# Uses MockCoreClient (fictional data) so the real QML UI can be displayed
# without the Core D-Bus service or any source modifications.

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
SRC="$ROOT/src"
DISPLAY_SRC="$ROOT/tests/display"
BUILD_DIR="${SCQT_PREVIEW_BUILD_DIR:-/tmp/sparkle-cubes-qt-preview-build}"
MOC_BIN="${MOC_BIN:-}"
if [[ -z "$MOC_BIN" ]]; then
    if command -v moc >/dev/null 2>&1; then
        MOC_BIN="$(command -v moc)"
    elif [[ -x /usr/lib/qt6/moc ]]; then
        MOC_BIN=/usr/lib/qt6/moc
    else
        echo "未找到 Qt moc（可设置 MOC_BIN）" >&2
        exit 1
    fi
fi

mkdir -p "$BUILD_DIR/moc"
NEED_BUILD=0
BIN="$BUILD_DIR/sparkle-cubes-qt-preview"
if [[ ! -x "$BIN" ]]; then
    NEED_BUILD=1
else
    if find "$SRC" "$DISPLAY_SRC" -type f \( -name '*.cpp' -o -name '*.h' -o -name '*.qml' \) -newer "$BIN" | grep -q .; then
        NEED_BUILD=1
    fi
fi

if [[ "$NEED_BUILD" == "1" ]]; then
    echo "构建显示预览…" >&2
    for header in \
        "$SRC/bridge/CoreBridge.h" \
        "$SRC/bridge/ListModels.h" \
        "$SRC/style/ThemeManager.h" \
        "$SRC/core/CoreClient.h"; do
        name="$(basename "$header" .h)"
        "$MOC_BIN" "$header" -o "$BUILD_DIR/moc/moc_${name}.cpp"
    done
    pkg-config --cflags --libs Qt6Quick Qt6Qml Qt6Gui Qt6Core >/dev/null
    # shellcheck disable=SC2046
    g++ -std=c++17 -fPIC -O1 \
        -DSPARKLE_CUBES_QT_VERSION='"0.1.0-preview"' \
        -DSCQT_UI_DIR="\"$SRC/ui\"" \
        -I"$SRC" \
        $(pkg-config --cflags Qt6Quick Qt6Qml Qt6Gui Qt6Core) \
        "$SRC/bridge/CoreBridge.cpp" \
        "$SRC/bridge/ListModels.cpp" \
        "$SRC/bridge/Protocol.cpp" \
        "$SRC/core/CoreClient.cpp" \
        "$SRC/style/Palette.cpp" \
        "$SRC/style/ThemeManager.cpp" \
        "$DISPLAY_SRC/MockCoreClient.cpp" \
        "$DISPLAY_SRC/preview_main.cpp" \
        "$BUILD_DIR/moc/moc_CoreBridge.cpp" \
        "$BUILD_DIR/moc/moc_ListModels.cpp" \
        "$BUILD_DIR/moc/moc_ThemeManager.cpp" \
        "$BUILD_DIR/moc/moc_CoreClient.cpp" \
        $(pkg-config --libs Qt6Quick Qt6Qml Qt6Gui Qt6Core) \
        -o "$BIN"
fi

exec "$BIN" "$@"
