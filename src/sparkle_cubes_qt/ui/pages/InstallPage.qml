import QtQuick
import QtQuick.Layouts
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
            current: bridge.installSubpage
            items: [
                { key: "browse", label: "可安装应用", count: bridge.packageModel.count() },
                { key: "installed", label: "已安装", count: bridge.installedModel.count() },
                { key: "updates", label: "可更新", count: bridge.updateCount }
            ]
            onPageSelected: function(key) { bridge.setInstallSubpage(key); }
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
                color: theme.surface
                border.width: 1
                border.color: theme.border

                PackageList {
                    anchors.fill: parent
                    anchors.margins: 12
                    visible: bridge.installSubpage === "browse"
                    model: bridge.packageModel
                    actionText: "安装"
                    emptyText: "当前来源没有可浏览的应用"
                    onActionTriggered: function(packageId, source) {
                        bridge.requestInstall(packageId, source);
                    }
                }

                PackageList {
                    anchors.fill: parent
                    anchors.margins: 12
                    visible: bridge.installSubpage === "installed"
                    model: bridge.installedModel
                    actionText: "卸载"
                    actionAccent: false
                    emptyText: "尚未安装任何软件包"
                    onActionTriggered: function(packageId, source) {
                        bridge.requestUninstall(packageId, source);
                    }
                }

                UpdateList {
                    anchors.fill: parent
                    anchors.margins: 12
                    visible: bridge.installSubpage === "updates"
                }
            }
        }
    }
}
