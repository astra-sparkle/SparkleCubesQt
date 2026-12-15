import QtQuick
import QtQuick.Layouts

Rectangle {
    id: overlay
    visible: bridge.confirmVisible
    anchors.fill: parent
    color: "#66000000"

    Rectangle {
        anchors.centerIn: parent
        width: Math.min(parent.width - 60, 440)
        height: dialogColumn.implicitHeight + 28
        radius: 12
        color: theme.surface
        border.width: 1
        border.color: theme.border

        ColumnLayout {
            id: dialogColumn
            anchors.fill: parent
            anchors.margins: 14
            spacing: 8

            Text {
                text: "安装 " + bridge.confirmName + " " + bridge.confirmVersion + "？"
                color: theme.text
                font.pixelSize: 14
                font.bold: true
            }

            Text {
                Layout.fillWidth: true
                text: "来源：" + bridge.confirmSource + " · 包 ID：" + bridge.confirmPackageId
                color: theme.muted
                font.pixelSize: 11
                wrapMode: Text.Wrap
            }

            Rectangle {
                Layout.fillWidth: true
                implicitHeight: riskText.implicitHeight + 16
                radius: 6
                color: "#fdf8e8"
                border.width: 1
                border.color: "#e4cf96"

                Text {
                    id: riskText
                    anchors.fill: parent
                    anchors.margins: 8
                    text: "⚠ " + bridge.confirmRisk
                    color: "#7a5a10"
                    font.pixelSize: 12
                    wrapMode: Text.Wrap
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8
                Item { Layout.fillWidth: true }

                ActionButton {
                    text: "取消"
                    quiet: true
                    onClicked: bridge.cancelConfirm()
                }

                ActionButton {
                    text: "确认安装"
                    accent: true
                    onClicked: bridge.confirmInstall()
                }
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: bridge.cancelConfirm()
        z: -1
    }
}
