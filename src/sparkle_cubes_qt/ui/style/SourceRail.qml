import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root
    property var sources: []
    property string current: ""
    signal sourceSelected(string source)

    color: theme.surface
    border.width: 1
    border.color: theme.border
    radius: 12
    implicitWidth: 64

    Flickable {
        anchors.fill: parent
        anchors.margins: 6
        contentWidth: width
        contentHeight: column.implicitHeight
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        Column {
            id: column
            width: parent.width
            spacing: 5
            y: Math.max(0, (root.height - 12 - implicitHeight) / 2)

            Item {
                width: column.width
                height: 48

                Rectangle {
                    anchors.centerIn: parent
                    width: 48
                    height: 48
                    radius: 11
                    color: root.current === "" ? theme.accent : "transparent"

                    PlaceholderIcon {
                        anchors.centerIn: parent
                        width: 24
                        height: 24
                        tint: root.current === "" ? theme.onAccent : theme.muted
                    }

                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.sourceSelected("")
                    }
                }
            }

            Repeater {
                model: root.sources

                delegate: Item {
                    width: column.width
                    height: 48

                    Rectangle {
                        anchors.centerIn: parent
                        width: 48
                        height: 48
                        radius: 11
                        color: root.current === modelData ? theme.accent : "transparent"

                        PlaceholderIcon {
                            anchors.centerIn: parent
                            width: 24
                            height: 24
                            tint: root.current === modelData ? theme.onAccent : theme.muted
                        }

                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.sourceSelected(modelData)
                        }
                    }
                }
            }
        }
    }
}
