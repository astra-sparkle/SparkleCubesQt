import QtQuick
import QtQuick.Layouts
import "../style"
import "settings"

Item {
    id: root

    property var theme
    property string current: "plugins"
    readonly property var pageItems: [
        { key: "version", label: "版本信息" },
        { key: "appearance", label: "外观" },
        { key: "plugins", label: "后端插件" }
    ]

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: root.theme.paddingLarge
        anchors.rightMargin: root.theme.paddingLarge
        spacing: root.theme.paddingMedium

        Navigation.PageRail {
            Layout.fillHeight: true
            theme: root.theme
            current: root.current
            items: root.pageItems
            onPageSelected: function(key) { root.current = key; }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: root.theme.paddingMedium

            Overlays.WarningBanner {
                Layout.fillWidth: true
                theme: root.theme
                active: bridge.warningVisible
                title: bridge.warningTitle
                message: bridge.warningMessage
                canReload: bridge.warningCanReload
                onReloadRequested: bridge.reloadFromWarning()
                onDismissed: bridge.clearWarning()
            }

            Surfaces.Surface {
                Layout.fillWidth: true
                Layout.fillHeight: true
                theme: root.theme
                fill: root.theme.background

                Loader {
                    anchors.fill: parent
                    anchors.margins: 14
                    source: {
                        if (root.current === "version") return "settings/VersionPage.qml";
                        if (root.current === "appearance") return "settings/AppearancePage.qml";
                        return "settings/PluginsPage.qml";
                    }
                    onLoaded: item.theme = root.theme
                }
            }
        }
    }
}
