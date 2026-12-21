import QtQuick
import QtQuick.Layouts

// Shared button templates.
Item {
    component ActionButton: Rectangle {
        id: button

        property var theme
        property string text: ""
        property bool accent: false
        property bool quiet: false
        signal clicked()

        opacity: button.enabled ? 1.0 : 0.45
        implicitWidth: label.implicitWidth + 22
        implicitHeight: button.theme.controlHeight
        radius: button.theme.radiusControl
        color: button.accent ? button.theme.accent : (button.quiet ? "transparent" : button.theme.surface)
        border.width: button.accent || button.quiet ? 0 : button.theme.borderWidth
        border.color: button.theme.border

        Typography.Body {
            id: label

            anchors.centerIn: parent
            theme: button.theme
            text: button.text
            color: button.accent ? button.theme.accentText : button.theme.text
            font.bold: true
        }

        MouseArea {
            anchors.fill: parent
            enabled: button.enabled
            cursorShape: Qt.PointingHandCursor
            onClicked: button.clicked()
        }
    }

    // Square rounded button carrying either the placeholder icon or a text glyph.
    component IconButton: Rectangle {
        id: button

        property var theme
        property bool selected: false
        property bool showSurface: true
        property bool showBorder: true
        property real cornerRadius: 0
        property int iconSize: 16
        property string glyph: ""
        signal clicked()

        implicitWidth: button.theme.navButtonWidth
        implicitHeight: button.theme.navButtonWidth
        radius: button.cornerRadius > 0 ? button.cornerRadius : button.theme.radiusControl
        color: button.selected ? button.theme.accent : (button.showSurface ? button.theme.surface : "transparent")
        border.width: button.showBorder && !button.selected ? button.theme.borderWidth : 0
        border.color: button.theme.border

        Surfaces.PlaceholderIcon {
            anchors.centerIn: parent
            visible: button.glyph === ""
            width: button.iconSize
            height: button.iconSize
            theme: button.theme
            tint: button.selected ? button.theme.accentText : button.theme.muted
        }

        Typography.Body {
            anchors.centerIn: parent
            visible: button.glyph !== ""
            theme: button.theme
            text: button.glyph
            color: button.selected ? button.theme.accentText : button.theme.muted
        }

        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked: button.clicked()
        }
    }

    // Horizontal navigation row used by the page rail.
    component RailButton: Rectangle {
        id: button

        property var theme
        property bool selected: false
        property int iconSize: 16
        property string label: ""
        property string trailing: ""
        signal clicked()

        Layout.fillWidth: true
        Layout.preferredHeight: button.theme.railItemHeight
        Layout.maximumHeight: button.theme.railItemHeight
        implicitWidth: row.implicitWidth + button.theme.spacingMedium * 2
        radius: button.theme.radiusControl
        color: button.selected ? button.theme.accent : "transparent"

        RowLayout {
            id: row

            anchors.fill: parent
            anchors.leftMargin: button.theme.spacingMedium
            anchors.rightMargin: button.theme.spacingMedium
            spacing: button.theme.paddingSmall

            Surfaces.PlaceholderIcon {
                Layout.preferredWidth: button.iconSize
                Layout.preferredHeight: button.iconSize
                theme: button.theme
                tint: button.selected ? button.theme.accentText : button.theme.muted
            }

            Typography.Body {
                Layout.fillWidth: true
                Layout.minimumWidth: 0
                theme: button.theme
                text: button.label
                color: button.selected ? button.theme.accentText : button.theme.text
                elide: Text.ElideRight
            }

            Typography.Micro {
                visible: button.trailing !== ""
                theme: button.theme
                text: button.trailing
                color: button.selected ? button.theme.accentText : button.theme.muted
            }
        }

        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked: button.clicked()
        }
    }

    // Vertical icon-over-label item used by the floating top navigation.
    component TopNavButton: Rectangle {
        id: button

        property var theme
        property bool selected: false
        property string label: ""
        signal clicked()

        width: content.implicitWidth + 38
        height: content.implicitHeight + button.theme.paddingLarge
        radius: height / 2
        color: button.selected ? button.theme.accent : "transparent"

        Column {
            id: content

            anchors.centerIn: parent
            spacing: button.theme.spacingTight

            Surfaces.PlaceholderIcon {
                anchors.horizontalCenter: parent.horizontalCenter
                width: button.theme.navIconSize
                height: button.theme.navIconSize
                theme: button.theme
                tint: button.selected ? button.theme.accentText : button.theme.muted
            }

            Typography.Micro {
                anchors.horizontalCenter: parent.horizontalCenter
                theme: button.theme
                text: button.label
                color: button.selected ? button.theme.accentText : button.theme.muted
                font.bold: true
            }
        }

        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked: button.clicked()
        }
    }

    component CheckBox: Rectangle {
        id: box

        property var theme
        property bool checked: false
        signal toggled(bool selected)

        implicitWidth: 16
        implicitHeight: 16
        radius: box.theme.radiusCheck
        color: box.checked ? box.theme.accent : "transparent"
        border.width: box.checked ? 0 : box.theme.borderWidth
        border.color: box.theme.muted

        Typography.Body {
            anchors.centerIn: parent
            visible: box.checked
            theme: box.theme
            text: "✓"
            color: box.theme.accentText
            font.bold: true
        }

        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked: box.toggled(!box.checked)
        }
    }
}
