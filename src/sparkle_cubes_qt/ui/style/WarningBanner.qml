import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root
    property string title: ""
    property string message: ""
    property bool canReload: false
    signal reloadRequested()
    signal dismissed()

    visible: bridge.warningVisible
    height: visible ? banner.implicitHeight + 16 : 0
    radius: 9
    color: "#fdf3f2"
    border.width: 1
    border.color: "#e7beb8"

    RowLayout {
        id: banner
        anchors.fill: parent
        anchors.margins: 8
        spacing: 9

        Rectangle {
            Layout.alignment: Qt.AlignTop
            width: 3
            Layout.preferredHeight: 34
            radius: 2
            color: theme.danger
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            Text {
                text: root.title
                color: theme.danger
                font.pixelSize: 12
                font.bold: true
                Layout.fillWidth: true
                wrapMode: Text.Wrap
            }

            Text {
                text: root.message
                color: theme.muted
                font.pixelSize: 11
                Layout.fillWidth: true
                wrapMode: Text.Wrap
            }

            ActionButton {
                visible: root.canReload
                text: "重载"
                Layout.topMargin: 4
                onClicked: root.reloadRequested()
            }
        }

        Text {
            text: "✕"
            color: theme.muted
            font.pixelSize: 12
            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: root.dismissed()
            }
        }
    }
}
