import QtQuick

// Shared text templates: adjust a role here instead of every call site.
Item {
    component Title: Text {
        id: label

        property var theme

        color: label.theme.text
        font.pixelSize: label.theme.fontSizeTitle
        font.bold: true
    }

    component Heading: Text {
        id: label

        property var theme

        color: label.theme.text
        font.pixelSize: label.theme.fontSizeHeading
        font.bold: true
    }

    component Body: Text {
        id: label

        property var theme

        color: label.theme.text
        font.pixelSize: label.theme.fontSizeBody
    }

    component Caption: Text {
        id: label

        property var theme

        color: label.theme.muted
        font.pixelSize: label.theme.fontSizeSmall
    }

    component Micro: Text {
        id: label

        property var theme

        color: label.theme.muted
        font.pixelSize: label.theme.fontSizeMicro
    }

    component Empty: Text {
        id: label

        property var theme

        color: label.theme.muted
        font.pixelSize: label.theme.fontSizeBody
        horizontalAlignment: Text.AlignHCenter
    }
}
