import QtQuick
import QtQuick.Layouts

// Shared overlay templates: warning banner and confirmation dialog.
Item {
    component WarningBanner: Rectangle {
        id: root

        property var theme
        property bool active: false
        property string title: ""
        property string message: ""
        property bool canReload: false
        signal reloadRequested()
        signal dismissed()

        visible: root.active
        implicitHeight: visible ? banner.implicitHeight + 16 : 0
        radius: root.theme.radiusControl
        color: root.theme.warningSubtle
        border.width: root.theme.borderWidth
        border.color: root.theme.warningBorder

        RowLayout {
            id: banner

            anchors.fill: parent
            anchors.margins: root.theme.paddingSmall
            spacing: root.theme.spacingMedium

            Rectangle {
                Layout.alignment: Qt.AlignTop
                Layout.preferredWidth: 3
                Layout.preferredHeight: 34
                radius: root.theme.radiusBar
                color: root.theme.danger
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: root.theme.spacingTight

                Typography.Body {
                    theme: root.theme
                    text: root.title
                    color: root.theme.danger
                    font.bold: true
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                }

                Typography.Caption {
                    theme: root.theme
                    text: root.message
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                }

                Buttons.ActionButton {
                    visible: root.canReload
                    theme: root.theme
                    text: "重载"
                    Layout.topMargin: 4
                    onClicked: root.reloadRequested()
                }
            }

            Buttons.IconButton {
                Layout.alignment: Qt.AlignTop
                Layout.preferredWidth: 18
                Layout.preferredHeight: 18
                theme: root.theme
                glyph: "✕"
                showSurface: false
                showBorder: false
                onClicked: root.dismissed()
            }
        }
    }

    component ConfirmDialog: Rectangle {
        id: overlay

        property var theme

        visible: bridge.confirmVisible
        anchors.fill: parent
        color: overlay.theme.overlay

        Surfaces.Surface {
            id: dialog

            anchors.centerIn: parent
            width: Math.min(parent.width - 60, 440)
            height: dialogColumn.implicitHeight + 28
            theme: overlay.theme
            fill: overlay.theme.surface

            MouseArea {
                anchors.fill: parent
                acceptedButtons: Qt.AllButtons
            }

            ColumnLayout {
                id: dialogColumn

                anchors.fill: parent
                anchors.margins: 14
                spacing: overlay.theme.paddingSmall

                Typography.Heading {
                    theme: overlay.theme
                    text: "安装 " + bridge.confirmName + " " + bridge.confirmVersion + "？"
                }

                Typography.Caption {
                    Layout.fillWidth: true
                    theme: overlay.theme
                    text: "来源：" + bridge.confirmSource + " · 包 ID：" + bridge.confirmPackageId
                    wrapMode: Text.Wrap
                }

                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: riskText.implicitHeight + 16
                    radius: overlay.theme.radiusSmall
                    color: overlay.theme.warningSubtle
                    border.width: overlay.theme.borderWidth
                    border.color: overlay.theme.warningBorder

                    Typography.Body {
                        id: riskText

                        anchors.fill: parent
                        anchors.margins: overlay.theme.paddingSmall
                        theme: overlay.theme
                        text: "⚠ " + bridge.confirmRisk
                        color: overlay.theme.warning
                        wrapMode: Text.Wrap
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: overlay.theme.paddingSmall

                    Item { Layout.fillWidth: true }

                    Buttons.ActionButton {
                        theme: overlay.theme
                        text: "取消"
                        quiet: true
                        onClicked: bridge.cancelConfirm()
                    }

                    Buttons.ActionButton {
                        theme: overlay.theme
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
}
