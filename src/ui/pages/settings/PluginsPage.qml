import QtQuick
import QtQuick.Layouts
import "../../style"

Item {
    id: root

    property var theme

    ColumnLayout {
        anchors.fill: parent
        spacing: root.theme.spacingMedium

        Surfaces.SectionCard {
            theme: root.theme
            title: "后端插件"

            Surfaces.PlaceholderBox {
                theme: root.theme
                label: "占位"
            }

            Surfaces.PlaceholderBox {
                theme: root.theme
                label: "占位"
            }
        }

        Item { Layout.fillHeight: true }
    }
}
