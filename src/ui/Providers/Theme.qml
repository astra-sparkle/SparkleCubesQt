import QtQuick

// Shared theme provider: the single place for colours, derived tints, metrics and typography.
// System / light / dark resolution and the accent colour come from the C++ ThemeManager.
QtObject {
    id: theme

    property var source

    // ---- base palette -----------------------------------------------------
    readonly property color background: theme.source ? theme.source.background : "transparent"
    readonly property color surface: theme.source ? theme.source.surface : "transparent"
    readonly property color card: theme.source ? theme.source.card : "transparent"
    readonly property color border: theme.source ? theme.source.border : "transparent"
    readonly property color text: theme.source ? theme.source.text : "transparent"
    readonly property color muted: theme.source ? theme.source.muted : "transparent"
    readonly property color accent: theme.source ? theme.source.accent : "transparent"
    readonly property color accentText: theme.source ? theme.source.onAccent : "transparent"
    readonly property color success: theme.source ? theme.source.success : "transparent"
    readonly property color warning: theme.source ? theme.source.warning : "transparent"
    readonly property color danger: theme.source ? theme.source.danger : "transparent"

    // ---- derived tints ----------------------------------------------------
    function withAlpha(color, alpha) {
        const clamped = Math.max(0, Math.min(1, alpha));
        return Qt.rgba(color.r, color.g, color.b, clamped);
    }

    readonly property color accentSubtle: theme.withAlpha(theme.accent, 0.16)
    readonly property color successSubtle: theme.withAlpha(theme.success, 0.16)
    readonly property color dangerSubtle: theme.withAlpha(theme.danger, 0.16)
    readonly property color warningSubtle: theme.withAlpha(theme.warning, 0.12)
    readonly property color warningBorder: theme.withAlpha(theme.warning, 0.35)
    readonly property color dangerBorder: theme.withAlpha(theme.danger, 0.35)
    readonly property color iconFill: Qt.rgba(0, 0, 0, 0.03)
    readonly property color overlay: Qt.rgba(0, 0, 0, 0.4)
    readonly property color badgeText: "#ffffff"

    // ---- source colours ---------------------------------------------------
    readonly property var sourceColors: ({
        "arch": "#147eb3",
        "aur": "#a66800",
        "flatpak": "#3d6fb4",
        "plasmoid": "#7d3f98",
        "npm": "#a83a33"
    })
    readonly property color sourceFallback: "#5a646c"

    function sourceColor(source) {
        const key = (source || "").toLowerCase();
        return theme.sourceColors[key] !== undefined
            ? theme.sourceColors[key]
            : theme.sourceFallback;
    }

    function sourceLabel(source) {
        const key = (source || "").trim();
        if (!key) return "";
        if (key.toLowerCase() === "arch") return "Arch";
        if (key.toLowerCase() === "aur") return "AUR";
        if (key.toLowerCase() === "flatpak") return "Flatpak";
        if (key.toLowerCase() === "plasmoid") return "Plasmoid";
        return key.toUpperCase();
    }

    // ---- metrics ----------------------------------------------------------
    readonly property int borderWidth: 1
    readonly property int hairline: 1
    readonly property int radiusSmall: 6
    readonly property int radiusCheck: 4
    readonly property int radiusBar: 2
    readonly property int radiusControl: 9
    readonly property int radiusPill: 10
    readonly property int radiusCard: 12
    readonly property int spacingTight: 2
    readonly property int spacingSmall: 6
    readonly property int spacingMedium: 9
    readonly property int spacingLarge: 12
    readonly property int paddingSmall: 8
    readonly property int paddingMedium: 10
    readonly property int paddingLarge: 12
    readonly property int controlHeight: 32
    readonly property int cardPadding: 10
    readonly property int listSpacing: 7
    readonly property int railItemHeight: 36
    readonly property int railIconSize: 16
    readonly property int cardIconSize: 40
    readonly property int iconButtonSize: 48
    readonly property int iconButtonRadius: 11
    readonly property int navIconSize: 16
    readonly property int navButtonWidth: 34

    // ---- typography -------------------------------------------------------
    readonly property int fontSizeMicro: 10
    readonly property int fontSizeSmall: 11
    readonly property int fontSizeBody: 12
    readonly property int fontSizeTitle: 13
    readonly property int fontSizeHeading: 14
    readonly property int fontSizePlaceholder: 11
}
