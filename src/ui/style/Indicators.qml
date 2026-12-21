import QtQuick
import QtQuick.Layouts

// Shared badges, status pills and the bottom status bar.
Item {
    component Badge: Rectangle {
        id: badge

        property var theme
        property string source: ""

        radius: badge.theme.radiusControl
        color: badge.theme.sourceColor(badge.source)
        implicitWidth: label.implicitWidth + 12
        implicitHeight: label.implicitHeight + 4

        Typography.Micro {
            id: label

            anchors.centerIn: parent
            theme: badge.theme
            text: badge.theme.sourceLabel(badge.source)
            color: badge.theme.badgeText
            font.bold: true
        }
    }

    component StatusPill: Rectangle {
        id: pill

        property var theme
        property string kind: "ready"
        property string text: "就绪"

        readonly property color tone: pill.kind === "error"
            ? pill.theme.danger
            : pill.kind === "busy"
                ? pill.theme.accent
                : pill.theme.success

        radius: pill.theme.radiusPill
        implicitWidth: label.implicitWidth + 20
        implicitHeight: label.implicitHeight + 6
        color: pill.theme.withAlpha(pill.tone, 0.16)

        Typography.Caption {
            id: label

            anchors.centerIn: parent
            theme: pill.theme
            text: pill.text
            color: pill.tone
            font.bold: true
        }
    }

    component StatusBar: Item {
        id: bar

        property var theme
        property string kind: "ready"
        property string text: "就绪"

        implicitHeight: 30

        RowLayout {
            anchors.fill: parent
            spacing: bar.theme.paddingSmall

            StatusPill {
                theme: bar.theme
                kind: bar.kind
                text: bar.text
            }

            Item { Layout.fillWidth: true }
        }
    }
}
