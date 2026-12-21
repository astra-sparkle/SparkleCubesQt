import QtQuick
import QtQuick.Layouts

// Shared package/update card and list templates.
Item {
    component PackageCard: Item {
        id: root

        property var theme
        property string packageId: ""
        property string name: ""
        property string versionText: ""
        property string source: ""
        property string description: ""
        property string metaText: ""
        property string actionText: "安装"
        property bool actionAccent: true
        signal actionTriggered()

        Layout.fillWidth: true
        implicitHeight: content.implicitHeight + root.theme.cardPadding * 2

        Surfaces.Surface {
            anchors.fill: parent
            theme: root.theme
            fill: root.theme.card
        }

        RowLayout {
            id: content

            anchors.fill: parent
            anchors.margins: root.theme.cardPadding
            spacing: root.theme.paddingSmall

            Surfaces.PlaceholderIcon {
                Layout.preferredWidth: root.theme.cardIconSize
                Layout.preferredHeight: root.theme.cardIconSize
                Layout.alignment: Qt.AlignVCenter
                theme: root.theme
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.minimumWidth: 0
                spacing: root.theme.spacingTight

                RowLayout {
                    Layout.fillWidth: true
                    spacing: root.theme.spacingSmall

                    Typography.Title {
                        Layout.fillWidth: true
                        Layout.minimumWidth: 0
                        theme: root.theme
                        text: root.name
                        elide: Text.ElideRight
                        maximumLineCount: 1
                    }

                    Typography.Caption {
                        theme: root.theme
                        text: root.versionText
                    }

                    Indicators.Badge {
                        theme: root.theme
                        source: root.source
                    }
                }

                Surfaces.Divider {
                    Layout.fillWidth: true
                    theme: root.theme
                }

                Typography.Caption {
                    visible: root.description !== ""
                    Layout.fillWidth: true
                    theme: root.theme
                    text: root.description
                    elide: Text.ElideRight
                }

                Typography.Micro {
                    visible: root.metaText !== ""
                    Layout.fillWidth: true
                    theme: root.theme
                    text: root.metaText
                    elide: Text.ElideRight
                }
            }

            Buttons.ActionButton {
                visible: root.actionText !== ""
                theme: root.theme
                text: root.actionText
                accent: root.actionAccent
                onClicked: root.actionTriggered()
            }
        }
    }

    component UpdateCard: Item {
        id: root

        property var theme
        property string packageId: ""
        property string name: ""
        property string source: ""
        property string oldVersion: ""
        property string newVersion: ""
        property string sizeText: ""
        property bool checked: true
        signal toggled(bool selected)

        Layout.fillWidth: true
        implicitHeight: content.implicitHeight + root.theme.cardPadding * 2

        Surfaces.Surface {
            anchors.fill: parent
            theme: root.theme
            fill: root.theme.card
        }

        RowLayout {
            id: content

            anchors.fill: parent
            anchors.margins: root.theme.cardPadding
            spacing: root.theme.paddingSmall

            Buttons.CheckBox {
                Layout.preferredWidth: 16
                Layout.preferredHeight: 16
                theme: root.theme
                checked: root.checked
                onToggled: function(selected) { root.toggled(selected); }
            }

            Surfaces.PlaceholderIcon {
                Layout.preferredWidth: root.theme.cardIconSize
                Layout.preferredHeight: root.theme.cardIconSize
                Layout.alignment: Qt.AlignVCenter
                theme: root.theme
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.minimumWidth: 0
                spacing: root.theme.spacingTight

                RowLayout {
                    Layout.fillWidth: true
                    spacing: root.theme.spacingSmall

                    Typography.Title {
                        Layout.fillWidth: true
                        Layout.minimumWidth: 0
                        theme: root.theme
                        text: root.name
                        elide: Text.ElideRight
                        maximumLineCount: 1
                    }

                    Indicators.Badge {
                        theme: root.theme
                        source: root.source
                    }
                }

                Typography.Caption {
                    theme: root.theme
                    text: root.oldVersion + " → " + root.newVersion
                        + (root.sizeText !== "" ? " · 下载 " + root.sizeText : "")
                }
            }
        }
    }

    component PackageList: Item {
        id: root

        property var theme
        property var model: null
        property string actionText: "安装"
        property bool actionAccent: true
        property string emptyText: "暂无内容"
        signal actionTriggered(string packageId, string source)

        ListView {
            id: list

            anchors.fill: parent
            clip: true
            spacing: root.theme.listSpacing
            model: root.model
            boundsBehavior: Flickable.StopAtBounds

            delegate: PackageCard {
                width: list.width
                theme: root.theme
                packageId: model.packageId
                name: model.name
                versionText: model.version
                source: model.source
                description: model.description
                metaText: {
                    const parts = [];
                    if (model.downloadSizeText) parts.push("下载 " + model.downloadSizeText);
                    if (model.author) parts.push("作者 " + model.author);
                    if (model.lastUpdate) parts.push(model.lastUpdate);
                    return parts.join(" · ");
                }
                actionText: root.actionText
                actionAccent: root.actionAccent
                onActionTriggered: root.actionTriggered(packageId, source)
            }
        }

        Typography.Empty {
            anchors.centerIn: parent
            visible: list.count === 0
            theme: root.theme
            text: root.emptyText
        }
    }

    component UpdateList: Item {
        id: root

        property var theme
        property var model: null
        property int count: 0
        property int excludedCount: 0
        signal updateAllRequested()
        signal selectAllRequested()
        signal toggled(string packageId, bool selected)

        ColumnLayout {
            anchors.fill: parent
            spacing: root.theme.spacingMedium

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                ListView {
                    id: list

                    anchors.fill: parent
                    clip: true
                    spacing: root.theme.listSpacing
                    model: root.model
                    boundsBehavior: Flickable.StopAtBounds

                    delegate: UpdateCard {
                        width: list.width
                        theme: root.theme
                        packageId: model.packageId
                        name: model.name
                        source: model.source
                        oldVersion: model.oldVersion
                        newVersion: model.newVersion
                        sizeText: model.downloadSizeText
                        checked: model.selected
                        onToggled: function(selected) { root.toggled(packageId, selected); }
                    }
                }

                Typography.Empty {
                    anchors.centerIn: parent
                    visible: list.count === 0
                    theme: root.theme
                    text: "没有可用更新"
                }
            }

            RowLayout {
                Layout.fillWidth: true
                visible: root.count > 0

                Buttons.ActionButton {
                    theme: root.theme
                    text: "更新全部（排除 " + root.excludedCount + " 项）"
                    accent: true
                    onClicked: root.updateAllRequested()
                }

                Item { Layout.fillWidth: true }

                Buttons.ActionButton {
                    theme: root.theme
                    text: "全选"
                    quiet: true
                    onClicked: root.selectAllRequested()
                }
            }
        }
    }
}
