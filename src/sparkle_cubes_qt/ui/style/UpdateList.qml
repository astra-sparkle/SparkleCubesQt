import QtQuick
import QtQuick.Layouts

Item {
    id: root

    ColumnLayout {
        anchors.fill: parent
        spacing: 9

        ListView {
            id: list
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 7
            model: bridge.updateModel
            boundsBehavior: Flickable.StopAtBounds

            delegate: UpdateCard {
                width: list.width
                packageId: model.packageId
                name: model.name
                source: model.source
                oldVersion: model.oldVersion
                newVersion: model.newVersion
                sizeText: model.downloadSizeText
                checked: model.selected
                onToggled: function(selected) {
                    bridge.updateModel.setSelected(packageId, selected);
                }
            }
        }

        Text {
            visible: list.count === 0
            Layout.alignment: Qt.AlignHCenter
            text: "没有可用更新"
            color: theme.muted
            font.pixelSize: 12
        }

        RowLayout {
            Layout.fillWidth: true
            visible: bridge.updateCount > 0

            ActionButton {
                text: "更新全部（排除 " + bridge.excludedUpdateCount + " 项）"
                accent: true
                onClicked: bridge.updateAll()
            }

            Item { Layout.fillWidth: true }

            ActionButton {
                text: "全选"
                quiet: true
                onClicked: bridge.updateModel.selectAll()
            }
        }
    }
}
