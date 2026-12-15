import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root
    property var items: []
    property string current: ""
    signal pageSelected(string key)

    color: theme.surface
    border.width: 1
    border.color: theme.border
    radius: 12
    implicitWidth: Math.max(136, content.implicitWidth + 12)

    ColumnLayout {
        id: content
        anchors.fill: parent
        anchors.margins: 6
        spacing: 2

        Repeater {
            model: root.items

            delegate: Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                radius: 9
                color: root.current === modelData.key ? theme.accent : "transparent"

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 9
                    anchors.rightMargin: 9
                    spacing: 8

                    PlaceholderIcon {
                        width: 16
                        height: 16
                        tint: root.current === modelData.key ? theme.onAccent : theme.muted
                    }

                    Text {
                        Layout.fillWidth: true
                        text: modelData.label
                        color: root.current === modelData.key ? theme.onAccent : theme.text
                        font.pixelSize: 12
                        elide: Text.ElideRight
                    }

                    Text {
                        visible: modelData.count !== undefined && modelData.count >= 0
                        text: modelData.count !== undefined ? String(modelData.count) : ""
                        color: root.current === modelData.key ? theme.onAccent : theme.muted
                        font.pixelSize: 10
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.pageSelected(modelData.key)
                }
            }
        }
    }
}
