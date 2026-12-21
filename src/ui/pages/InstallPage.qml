import QtQuick
import QtQuick.Layouts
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

                Lists.PackageList {
                    anchors.fill: parent
                    anchors.margins: root.theme.paddingLarge
                    visible: bridge.installSubpage === "browse"
                    theme: root.theme
                    model: bridge.packageModel
                    actionText: "安装"
                    emptyText: "当前来源没有可浏览的应用"
                    onActionTriggered: function(packageId, source) {
                        bridge.requestInstall(packageId, source);
                    }
                }

                Lists.PackageList {
                    anchors.fill: parent
                    anchors.margins: root.theme.paddingLarge
                    visible: bridge.installSubpage === "installed"
                    theme: root.theme
                    model: bridge.installedModel
                    actionText: "卸载"
                    actionAccent: false
                    emptyText: "尚未安装任何软件包"
                    onActionTriggered: function(packageId, source) {
                        bridge.requestUninstall(packageId, source);
                    }
                }

                Lists.UpdateList {
                    anchors.fill: parent
                    anchors.margins: root.theme.paddingLarge
                    visible: bridge.installSubpage === "updates"
                    theme: root.theme
                    model: bridge.updateModel
                    count: bridge.updateCount
                    excludedCount: bridge.excludedUpdateCount
                    onUpdateAllRequested: bridge.updateAll()
                    onSelectAllRequested: bridge.updateModel.selectAll()
                    onToggled: function(packageId, selected) {
                        bridge.updateModel.setSelected(packageId, selected);
                    }
                }
            }
        }
    }
}
