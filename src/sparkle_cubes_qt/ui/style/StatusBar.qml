import QtQuick
import QtQuick.Layouts

Item {
    id: root
    implicitHeight: 30

    RowLayout {
        anchors.fill: parent
        spacing: 8

        StatusPill {
            kind: bridge.statusKind
            text: bridge.statusText
        }

        Item { Layout.fillWidth: true }
    }
}
