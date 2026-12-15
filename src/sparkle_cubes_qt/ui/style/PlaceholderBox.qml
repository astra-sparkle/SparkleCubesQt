import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root
    property string label: "占位"
    Layout.fillWidth: true
    implicitHeight: 44
    radius: 9
    color: theme.background
    border.width: 1
    border.color: theme.border

    Text {
        anchors.centerIn: parent
        text: root.label
        color: theme.muted
        font.pixelSize: 11
    }
}
