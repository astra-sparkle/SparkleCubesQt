import QtQuick
import QtQuick.Layouts

// Shared surfaces and placeholder primitives.
Item {
    // Bordered rounded panel shared by pages, cards and navigation rails.
    component Surface: Rectangle {
        id: surface

        property var theme
        property color fill: surface.theme.surface
        property color outline: surface.theme.border
        property bool outlined: true

        radius: surface.theme.radiusCard
        color: surface.fill
        border.width: surface.outlined ? surface.theme.borderWidth : 0
        border.color: surface.outline
    }

    component Divider: Rectangle {
        property var theme

        implicitHeight: theme.hairline
        color: theme.border
    }

    // Unified placeholder icon used wherever a real icon is not wired yet.
    component PlaceholderIcon: Rectangle {
        id: icon

        property var theme
        property color tint: icon.theme.muted
        property int glyphSize: Math.round(icon.height * 0.52)

        implicitWidth: 24
        implicitHeight: 24
        radius: Math.round(icon.height * 0.25)
        color: icon.theme.iconFill
        border.width: icon.theme.borderWidth
        border.color: icon.theme.withAlpha(icon.tint, 0.45)

        Text {
            anchors.centerIn: parent
            text: "◇"
            color: icon.tint
            font.pixelSize: icon.glyphSize
        }
    }

    // Placeholder content row used by settings pages.
    component PlaceholderBox: Rectangle {
        id: box

        property var theme
        property string label: "占位"

        Layout.fillWidth: true
        implicitHeight: 44
        radius: box.theme.radiusControl
        color: box.theme.background
        border.width: box.theme.borderWidth
        border.color: box.theme.border

        Text {
            anchors.centerIn: parent
            text: box.label
            color: box.theme.muted
            font.pixelSize: box.theme.fontSizePlaceholder
        }
    }

    // Settings section card: title plus arbitrary content.
    component SectionCard: Rectangle {
        id: card

        property var theme
        property string title: ""
        default property alias content: body.data

        Layout.fillWidth: true
        implicitWidth: body.implicitWidth + card.theme.paddingLarge * 2
        implicitHeight: body.implicitHeight + card.theme.paddingLarge * 2
        radius: card.theme.radiusCard
        color: card.theme.surface
        border.width: card.theme.borderWidth
        border.color: card.theme.border

        ColumnLayout {
            id: body

            anchors.fill: parent
            anchors.margins: card.theme.paddingLarge
            spacing: card.theme.spacingSmall

            Text {
                text: card.title
                color: card.theme.text
                font.pixelSize: card.theme.fontSizeTitle
                font.bold: true
            }
        }
    }
}
