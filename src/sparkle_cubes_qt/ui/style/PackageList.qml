import QtQuick
import QtQuick.Layouts

Item {
    id: root
    property var model: null
    property string actionText: "安装"
    property bool actionAccent: true
    property string emptyText: "暂无内容"
    signal actionTriggered(string packageId, string source)

    ListView {
        id: list
        anchors.fill: parent
        clip: true
        spacing: 7
        model: root.model
        boundsBehavior: Flickable.StopAtBounds

        delegate: PackageCard {
            width: list.width
            packageId: model.packageId
            name: model.name
            versionText: model.version
            source: model.source
            description: model.description
            metaText: {
                var parts = [];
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

    Text {
        anchors.centerIn: parent
        visible: list.count === 0
        text: root.emptyText
        color: theme.muted
        font.pixelSize: 12
    }
}
