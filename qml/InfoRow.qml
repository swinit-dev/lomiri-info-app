import QtQuick 2.7
import Lomiri.Components 1.3

ListItem {
    id: row

    property string label
    property string value

    width: parent ? parent.width : 0
    visible: value !== ""
    height: visible ? layout.height + (divider.visible ? divider.height : 0) : 0

    ListItemLayout {
        id: layout

        title.text: row.label
        subtitle.text: row.value
        subtitle.maximumLineCount: 3
    }
}
