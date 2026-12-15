import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root
    property string packageId: ""
    property string name: ""
    property string source: ""
    property string oldVersion: ""
    property string newVersion: ""
    property string sizeText: ""
    property bool checked: true
    signal toggled(bool selected)

    Layout.fillWidth: true
    implicitHeight: content.implicitHeight + 20
    radius: 12
    color: theme.card
    border.width: 1
    border.color: theme.border

    RowLayout {
        id: content
        anchors.fill: parent
        anchors.margins: 10
        spacing: 11

        Rectangle {
            Layout.preferredWidth: 16
            Layout.preferredHeight: 16
            radius: 4
            color: root.checked ? theme.accent : "transparent"
            border.width: root.checked ? 0 : 1
            border.color: theme.muted

            Text {
                anchors.centerIn: parent
                visible: root.checked
                text: "✓"
                color: theme.onAccent
                font.pixelSize: 11
                font.bold: true
            }

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: root.toggled(!root.checked)
            }
        }

        PlaceholderIcon {
            Layout.preferredWidth: 40
            Layout.preferredHeight: 40
            Layout.alignment: Qt.AlignVCenter
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            RowLayout {
                spacing: 6

                Text {
                    text: root.name
                    color: theme.text
                    font.pixelSize: 13
                    font.bold: true
                }

                Badge { source: root.source }
                Item { Layout.fillWidth: true }
            }

            Text {
                text: root.oldVersion + " → " + root.newVersion
                    + (root.sizeText !== "" ? " · 下载 " + root.sizeText : "")
                color: theme.muted
                font.pixelSize: 11
            }
        }
    }
}
