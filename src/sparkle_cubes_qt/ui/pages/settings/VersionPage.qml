import QtQuick
import QtQuick.Layouts
import "../../style"

Item {
    ColumnLayout {
        anchors.fill: parent
        spacing: 9

        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 96
            radius: 12
            color: theme.surface
            border.width: 1
            border.color: theme.border

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 12
                spacing: 8

                Text {
                    text: "版本信息"
                    color: theme.text
                    font.pixelSize: 13
                    font.bold: true
                }

                PlaceholderBox { label: "占位" }
                PlaceholderBox { label: "占位" }
            }
        }
    }
}
