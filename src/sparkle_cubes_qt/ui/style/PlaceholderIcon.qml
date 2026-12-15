import QtQuick
import "colors.js" as Colors

Rectangle {
    id: root
    property color tint: theme.muted
    property int glyphSize: Math.round(height * 0.52)
    implicitWidth: 24
    implicitHeight: 24
    radius: Math.round(height * 0.25)
    color: Colors.withAlpha("#000000", 0.03)
    border.width: 1
    border.color: Colors.withAlpha(root.tint, 0.45)

    Text {
        anchors.centerIn: parent
        text: "◇"
        color: root.tint
        font.pixelSize: root.glyphSize
    }
}
