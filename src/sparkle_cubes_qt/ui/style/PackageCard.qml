import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root
    property string packageId: ""
    property string name: ""
    property string versionText: ""
    property string source: ""
    property string description: ""
    property string sizeText: ""
    property string metaText: ""
    property string actionText: "安装"
    property bool actionAccent: true
    signal actionTriggered()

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

        PlaceholderIcon {
            Layout.preferredWidth: 40
            Layout.preferredHeight: 40
            Layout.alignment: Qt.AlignVCenter
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2

            RowLayout {
                Layout.fillWidth: true
                spacing: 6

                Text {
                    text: root.name
                    color: theme.text
                    font.pixelSize: 13
                    font.bold: true
                }

                Text {
                    text: root.versionText
                    color: theme.muted
                    font.pixelSize: 11
                }

                Badge {
                    source: root.source
                }

                Item { Layout.fillWidth: true }
            }

            Rectangle {
                Layout.fillWidth: true
                height: 1
                color: theme.border
            }

            Text {
                visible: root.description !== ""
                Layout.fillWidth: true
                text: root.description
                color: theme.muted
                font.pixelSize: 11
                elide: Text.ElideRight
            }

            Text {
                visible: root.metaText !== ""
                Layout.fillWidth: true
                text: root.metaText
                color: theme.muted
                font.pixelSize: 10
                elide: Text.ElideRight
            }
        }

        ActionButton {
            visible: root.actionText !== ""
            text: root.actionText
            accent: root.actionAccent
            onClicked: root.actionTriggered()
        }
    }
}
