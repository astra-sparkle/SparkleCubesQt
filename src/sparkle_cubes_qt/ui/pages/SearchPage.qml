import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import "../style"

Item {
    id: root

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 12
        anchors.rightMargin: 12
        spacing: 10

        SourceRail {
            Layout.fillHeight: true
            sources: bridge.sources
            current: bridge.sourceFilter
            onSourceSelected: function(source) { bridge.selectSource(source); }
        }

        PageRail {
            Layout.fillHeight: true
            current: bridge.searchMode
            items: [
                { key: "type", label: "按类型搜索" },
                { key: "installed", label: "按安装状态搜索" }
            ]
            onPageSelected: function(key) { bridge.setSearchMode(key); }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 10

            Rectangle {
                Layout.fillWidth: true
                implicitHeight: 52
                radius: 12
                color: theme.surface
                border.width: 1
                border.color: theme.border

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 9
                    spacing: 8

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        radius: 9
                        color: theme.background
                        border.width: 1
                        border.color: theme.border

                        TextField {
                            id: searchField
                            anchors.fill: parent
                            anchors.leftMargin: 10
                            anchors.rightMargin: 10
                            verticalAlignment: TextInput.AlignVCenter
                            placeholderText: "搜索应用"
                            text: bridge.searchQuery
                            color: theme.text
                            placeholderTextColor: theme.muted
                            background: Item {}
                            selectByMouse: true
                            onAccepted: bridge.runSearch(text)
                        }
                    }

                    ActionButton {
                        text: "搜索"
                        accent: true
                        onClicked: bridge.runSearch(searchField.text)
                    }
                }
            }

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
                color: theme.surface
                border.width: 1
                border.color: theme.border

                PackageList {
                    anchors.fill: parent
                    anchors.margins: 12
                    model: bridge.packageModel
                    actionText: "安装"
                    emptyText: bridge.searchQuery === "" ? "输入关键字开始搜索" : "没有匹配的结果"
                    onActionTriggered: function(packageId, source) {
                        bridge.requestInstall(packageId, source);
                    }
                }
            }
        }
    }
}
