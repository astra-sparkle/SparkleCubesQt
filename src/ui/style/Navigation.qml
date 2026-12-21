import QtQuick
import QtQuick.Layouts

// Shared navigation chrome: floating top navigation, source rail and page rail.
Item {
    component TopNav: Item {
        id: root

        property var theme
        property string current: "install"
        signal pageRequested(string page)
        signal settingsRequested()

        implicitHeight: 58

        Surfaces.Surface {
            id: pill

            anchors.centerIn: parent
            width: segRow.implicitWidth + 12
            height: segRow.implicitHeight + 12
            radius: height / 2
            theme: root.theme
            fill: root.theme.surface

            Row {
                id: segRow

                anchors.centerIn: parent
                spacing: 4

                Repeater {
                    model: [
                        { key: "install", label: "安装" },
                        { key: "search", label: "搜索" },
                        { key: "manage", label: "管理" }
                    ]

                    delegate: Buttons.TopNavButton {
                        theme: root.theme
                        selected: root.current === modelData.key
                        label: modelData.label
                        onClicked: root.pageRequested(modelData.key)
                    }
                }
            }
        }

        Buttons.IconButton {
            id: gear

            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            width: 34
            height: 34
            theme: root.theme
            selected: root.current === "settings"
            cornerRadius: 10
            onClicked: root.settingsRequested()
        }
    }

    component SourceRail: Rectangle {
        id: root

        property var theme
        property var sources: []
        property string current: ""
        signal sourceSelected(string source)

        color: root.theme.surface
        border.width: root.theme.borderWidth
        border.color: root.theme.border
        radius: root.theme.radiusCard
        implicitWidth: 64

        Flickable {
            anchors.fill: parent
            anchors.margins: root.theme.spacingSmall
            contentWidth: width
            contentHeight: column.implicitHeight
            clip: true
            boundsBehavior: Flickable.StopAtBounds

            Column {
                id: column

                width: parent.width
                spacing: 5
                y: Math.max(0, (root.height - root.theme.spacingLarge - implicitHeight) / 2)

                Item {
                    width: column.width
                    height: root.theme.iconButtonSize

                    Buttons.IconButton {
                        anchors.centerIn: parent
                        width: root.theme.iconButtonSize
                        height: root.theme.iconButtonSize
                        theme: root.theme
                        selected: root.current === ""
                        showSurface: false
                        showBorder: false
                        cornerRadius: root.theme.iconButtonRadius
                        iconSize: 24
                        onClicked: root.sourceSelected("")
                    }
                }

                Repeater {
                    model: root.sources

                    delegate: Item {
                        width: column.width
                        height: root.theme.iconButtonSize

                        Buttons.IconButton {
                            anchors.centerIn: parent
                            width: root.theme.iconButtonSize
                            height: root.theme.iconButtonSize
                            theme: root.theme
                            selected: root.current === modelData
                            showSurface: false
                            showBorder: false
                            cornerRadius: root.theme.iconButtonRadius
                            iconSize: 24
                            onClicked: root.sourceSelected(modelData)
                        }
                    }
                }
            }
        }
    }

    component PageRail: Rectangle {
        id: root

        property var theme
        property var items: []
        property string current: ""
        signal pageSelected(string key)

        color: root.theme.surface
        border.width: root.theme.borderWidth
        border.color: root.theme.border
        radius: root.theme.radiusCard
        implicitWidth: Math.max(136, content.implicitWidth + 12)

        ColumnLayout {
            id: content

            anchors.fill: parent
            anchors.margins: root.theme.spacingSmall
            spacing: root.theme.spacingTight

            Repeater {
                model: root.items

                delegate: Buttons.RailButton {
                    theme: root.theme
                    selected: root.current === modelData.key
                    label: modelData.label
                    trailing: modelData.count !== undefined && modelData.count >= 0
                        ? String(modelData.count)
                        : ""
                    onClicked: root.pageSelected(modelData.key)
                }
            }

            Item { Layout.fillHeight: true }
        }
    }
}
