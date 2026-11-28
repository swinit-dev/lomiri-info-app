import QtQuick 2.7
import Lomiri.Components 1.3

MainView {
    id: root

    applicationName: "lomiri-info-app"
    automaticOrientation: true
    width: units.gu(100)
    height: units.gu(75)

    SystemInfoPage {
        anchors.fill: parent
    }
}
