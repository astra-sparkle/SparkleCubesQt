import QtQuick
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import "style"
import "pages"

Kirigami.ApplicationWindow {
    id: root

    title: "Sparkle Cubes"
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

        TopNav {
            Layout.fillWidth: true
            Layout.leftMargin: 12
            Layout.rightMargin: 12
            Layout.topMargin: 8
            current: bridge.topPage
            onPageRequested: function(page) { bridge.setTopPage(page); }
            onSettingsRequested: bridge.setTopPage("settings")
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.topMargin: 10
            currentIndex: root.pageIndex()

            InstallPage { }
            SearchPage { }
            ManagePage { }
            SettingsPage { }
        }

        StatusBar {
            Layout.fillWidth: true
            Layout.leftMargin: 14
            Layout.rightMargin: 14
            Layout.bottomMargin: 8
        }
    }

    ConfirmDialog { }
}
