import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import "../style"

Item {
    id: root

    property var theme

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: root.theme.paddingLarge
        anchors.rightMargin: root.theme.paddingLarge
        spacing: root.theme.paddingMedium

        Navigation.SourceRail {
            Layout.fillHeight: true
            theme: root.theme
            sources: bridge.sources
            current: bridge.sourceFilter
            onSourceSelected: function(source) { bridge.selectSource(source); }
        }

        Navigation.PageRail {
            Layout.fillHeight: true
            theme: root.theme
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
            spacing: root.theme.paddingMedium

            Surfaces.Surface {
                Layout.fillWidth: true
                implicitHeight: 52
                theme: root.theme

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: root.theme.spacingMedium
                    spacing: root.theme.paddingSmall

                    Surfaces.Surface {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        theme: root.theme
                        fill: root.theme.background
                        radius: root.theme.radiusControl

                        TextField {
                            id: searchField

                            anchors.fill: parent
                            anchors.leftMargin: root.theme.paddingMedium
                            anchors.rightMargin: root.theme.paddingMedium
                            verticalAlignment: TextInput.AlignVCenter
                            placeholderText: "搜索应用"
                            text: bridge.searchQuery
                            color: root.theme.text
                            placeholderTextColor: root.theme.muted
                            background: Item {}
                            selectByMouse: true
                            onAccepted: bridge.runSearch(text)
                        }
                    }

                    Buttons.ActionButton {
                        theme: root.theme
                        text: "搜索"
                        accent: true
                        onClicked: bridge.runSearch(searchField.text)
                    }
                }
            }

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

                Lists.PackageList {
                    anchors.fill: parent
                    anchors.margins: root.theme.paddingLarge
                    theme: root.theme
                    model: bridge.searchModel
                    actionText: bridge.searchMode === "installed" ? "卸载" : "安装"
                    actionAccent: bridge.searchMode !== "installed"
                    emptyText: bridge.searchQuery === "" ? "输入关键字开始搜索" : "没有匹配的结果"
                    onActionTriggered: function(packageId, source) {
                        if (bridge.searchMode === "installed") {
                            bridge.requestUninstall(packageId, source);
                        } else {
                            bridge.requestInstall(packageId, source);
                        }
                    }
                }
            }
        }
    }
}
