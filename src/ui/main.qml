import QtQuick
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import "style"
import "pages"

Kirigami.ApplicationWindow {
    id: root

    readonly property var theme: providers.theme

    Providers { id: providers }

    title: applicationTitle
    width: 1000
    height: 680
    color: theme.background

    function pageIndex() {
        if (bridge.topPage === "search") return 1;
        if (bridge.topPage === "manage") return 2;
        if (bridge.topPage === "settings") return 3;
        return 0;
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Navigation.TopNav {
            Layout.fillWidth: true
            Layout.leftMargin: root.theme.paddingLarge
            Layout.rightMargin: root.theme.paddingLarge
            Layout.topMargin: root.theme.paddingSmall
            theme: root.theme
            current: bridge.topPage
            onPageRequested: function(page) { bridge.setTopPage(page); }
            onSettingsRequested: bridge.setTopPage("settings")
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.topMargin: root.theme.paddingMedium
            currentIndex: root.pageIndex()

            InstallPage { theme: root.theme }
            SearchPage { theme: root.theme }
            ManagePage { theme: root.theme }
            SettingsPage { theme: root.theme }
        }

        Indicators.StatusBar {
            Layout.fillWidth: true
            Layout.leftMargin: root.theme.paddingLarge
            Layout.rightMargin: root.theme.paddingLarge
            Layout.bottomMargin: root.theme.paddingSmall
            theme: root.theme
            kind: bridge.statusKind
            text: bridge.statusText
        }
    }

    Overlays.ConfirmDialog {
        theme: root.theme
    }
}
