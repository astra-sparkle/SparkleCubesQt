import QtQuick
import QtQuick.Layouts

Item {
    id: root
    property string current: "install"
    signal pageRequested(string page)
    signal settingsRequested()

    implicitHeight: 58

    Rectangle {
        id: pill
        anchors.centerIn: parent
        width: segRow.implicitWidth + 12
        height: segRow.implicitHeight + 12
        radius: height / 2
        color: theme.surface
        border.width: 1
        border.color: theme.border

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

                delegate: Rectangle {
                    width: itemColumn.implicitWidth + 38
                    height: itemColumn.implicitHeight + 12
                    radius: height / 2
                    color: root.current === modelData.key ? theme.accent : "transparent"

                    Column {
                        id: itemColumn
                        anchors.centerIn: parent
                        spacing: 2

                        PlaceholderIcon {
                            anchors.horizontalCenter: parent.horizontalCenter
                            width: 16
                            height: 16
                            tint: root.current === modelData.key ? theme.onAccent : theme.muted
                        }

                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: modelData.label
                            color: root.current === modelData.key ? theme.onAccent : theme.muted
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }

                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.pageRequested(modelData.key)
                    }
                }
            }
        }
    }

    Rectangle {
        id: gear
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        width: 34
        height: 34
        radius: 10
        color: root.current === "settings" ? theme.accent : theme.surface
        border.width: root.current === "settings" ? 0 : 1
        border.color: theme.border

        PlaceholderIcon {
            anchors.centerIn: parent
            width: 17
            height: 17
            tint: root.current === "settings" ? theme.onAccent : theme.muted
        }

        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked: root.settingsRequested()
        }
    }
}
