import QtQuick
import QtQuick.Layouts
import "../style"
import "settings"

Item {
    id: root
    property string current: "plugins"
    readonly property var pageItems: [
        { key: "version", label: "版本信息" },
        { key: "appearance", label: "外观" },
        { key: "plugins", label: "后端插件" }
    ]

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 12
        anchors.rightMargin: 12
        spacing: 10

        PageRail {
            Layout.fillHeight: true
            current: root.current
            items: root.pageItems
            onPageSelected: function(key) { root.current = key; }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 10

            WarningBanner {
                Layout.fillWidth: true
                title: bridge.warningTitle
                message: bridge.warningMessage
                canReload: bridge.warningCanReload
                onReloadRequested: bridge.reloadFromWarning()
                onDismissed: bridge.clearWarning()
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 12
                color: theme.background
                border.width: 1
                border.color: theme.border

                Loader {
                    anchors.fill: parent
                    anchors.margins: 14
                    source: {
                        if (root.current === "version") return "settings/VersionPage.qml";
                        if (root.current === "appearance") return "settings/AppearancePage.qml";
                        return "settings/PluginsPage.qml";
                    }
                }
            }
        }
    }
}
