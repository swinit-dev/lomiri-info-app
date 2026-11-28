import QtQuick 2.7
import Lomiri.Components 1.3

Column {
    id: section

    property string title
    default property alias rows: rowsColumn.data

    readonly property bool hasRows: {
        for (var i = 0; i < rowsColumn.children.length; ++i) {
            if (rowsColumn.children[i].value !== "")
                return true
        }
        return false
    }

    readonly property string plainText: {
        var lines = []
        for (var i = 0; i < rowsColumn.children.length; ++i) {
            var row = rowsColumn.children[i]
            if (row.value !== "")
                lines.push(row.label + ": " + row.value)
        }
        return lines.length > 0 ? title + "\n" + lines.join("\n") : ""
    }

    visible: hasRows

    Label {
        x: units.gu(2)
        width: parent.width - units.gu(4)
        text: section.title
        textSize: Label.Medium
        font.bold: true
        color: theme.palette.normal.backgroundSecondaryText
    }

    Column {
        id: rowsColumn

        width: section.width
    }
}
