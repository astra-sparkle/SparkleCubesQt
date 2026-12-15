import QtQuick
import "sourcecolor.js" as SourceColor

Rectangle {
    id: root
    property string source: ""
    radius: 9
    color: SourceColor.colorFor(source)
    implicitWidth: label.implicitWidth + 12
    implicitHeight: label.implicitHeight + 4

    Text {
        id: label
        anchors.centerIn: parent
        text: SourceColor.labelFor(root.source)
        color: "#ffffff"
        font.pixelSize: 10
        font.bold: true
    }
}
