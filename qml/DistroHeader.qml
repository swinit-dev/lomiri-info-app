import QtQuick 2.7
import Lomiri.Components 1.3

Item {
    id: header

    property string logoSource
    property string name
    property string version
    property string codename
    property string hostname

    readonly property string versionText: {
        var parts = []
        if (version !== "")
            parts.push(version)
        if (codename !== "")
            parts.push("(" + codename + ")")
        return parts.join(" ")
    }

    readonly property string plainText: {
        var lines = [name]
        if (versionText !== "")
            lines.push(i18n.tr("Version: %1").arg(versionText))
        if (hostname !== "")
            lines.push(i18n.tr("Hostname: %1").arg(hostname))
        return lines.join("\n")
    }

    height: column.height + units.gu(4)

    Column {
        id: column

        anchors {
            left: parent.left
            right: parent.right
            verticalCenter: parent.verticalCenter
            leftMargin: units.gu(2)
            rightMargin: units.gu(2)
        }
        spacing: units.gu(1)

        Item {
            id: logo

            width: units.gu(12)
            height: width
            anchors.horizontalCenter: parent.horizontalCenter
            clip: true

            Image {
                id: logoImage

                anchors.fill: parent
                visible: header.logoSource !== "" && status !== Image.Error
                source: header.logoSource
                sourceSize: Qt.size(width, height)
                fillMode: Image.PreserveAspectFit
                smooth: true
            }

            Icon {
                anchors.fill: parent
                visible: header.logoSource === "" || logoImage.status === Image.Error
                name: "info"
            }
        }

        Label {
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            text: header.name
            textSize: Label.XLarge
            font.bold: true
            wrapMode: Text.WordWrap
        }

        Label {
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            visible: header.versionText !== ""
            text: i18n.tr("Version %1").arg(header.versionText)
            wrapMode: Text.WordWrap
        }

        Label {
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            visible: header.hostname !== ""
            text: i18n.tr("Hostname: %1").arg(header.hostname)
            color: theme.palette.normal.backgroundSecondaryText
            wrapMode: Text.WrapAnywhere
        }
    }
}
