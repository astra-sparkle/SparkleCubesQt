import QtQuick

Rectangle {
    id: root
    property string text: ""
    property bool accent: false
    property bool quiet: false
    property bool enabled: true
    signal clicked()

    opacity: enabled ? 1.0 : 0.45
    implicitWidth: label.implicitWidth + 22
    implicitHeight: 32
    radius: 9
    color: accent ? theme.accent : (quiet ? "transparent" : theme.surface)
    border.width: accent || quiet ? 0 : 1
    border.color: theme.border

    Text {
        id: label
        anchors.centerIn: parent
        text: root.text
        color: root.accent ? theme.onAccent : theme.text
        font.pixelSize: 12
        font.bold: true
    }

    MouseArea {
        anchors.fill: parent
        enabled: root.enabled
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
