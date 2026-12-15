import QtQuick
import "colors.js" as Colors

Rectangle {
    id: root
    property string kind: "ready"
    property string text: "就绪"

    radius: 10
    implicitWidth: label.implicitWidth + 20
    implicitHeight: label.implicitHeight + 6
    color: {
        if (kind === "error") return Colors.withAlpha(theme.danger, 0.16);
        if (kind === "busy") return Colors.withAlpha(theme.accent, 0.16);
        return Colors.withAlpha(theme.success, 0.16);
    }

    Text {
        id: label
        anchors.centerIn: parent
        text: root.text
        font.pixelSize: 11
        font.bold: true
        color: root.kind === "error" ? theme.danger
             : root.kind === "busy" ? theme.accent : theme.success
    }
}
