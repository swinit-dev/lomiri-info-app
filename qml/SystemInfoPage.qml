import QtQuick 2.7
import QtQuick.Window 2.2
import Lomiri.Components 1.3
import LomiriInfo 1.0

Page {
    id: page

    function buildReport() {
        var blocks = [
            distroHeader.plainText,
            osSection.plainText,
            hardwareSection.plainText,
            displaySection.plainText,
            desktopSection.plainText
        ]
        return blocks.filter(function (block) {
            return block !== ""
        }).join("\n\n")
    }

    header: PageHeader {
        id: pageHeader
        title: i18n.tr("System Info")

        trailingActionBar.actions: [
            Action {
                iconName: copyTimer.running ? "tick" : "edit-copy"
                text: copyTimer.running ? i18n.tr("Copied") : i18n.tr("Copy")
                onTriggered: {
                    Clipboard.push(page.buildReport())
                    copyTimer.restart()
                }
            }
        ]
    }

    Timer {
        id: copyTimer
        interval: 2000
    }

    SystemInfo {
        id: info
    }

    Flickable {
        id: flickable

        anchors {
            top: pageHeader.bottom
            left: parent.left
            right: parent.right
            bottom: parent.bottom
        }
        contentWidth: width
        contentHeight: content.height + units.gu(2)
        clip: true

        Column {
            id: content

            width: Math.min(flickable.width, units.gu(80))
            x: (flickable.width - width) / 2
            spacing: units.gu(1)

            DistroHeader {
                id: distroHeader
                width: parent.width
                logoSource: info.logoSource
                name: info.distroName !== "" ? info.distroName : i18n.tr("Unknown operating system")
                version: info.distroVersion
                codename: info.distroCodename
                hostname: info.hostname
            }

            InfoSection {
                id: osSection
                width: parent.width
                title: i18n.tr("Operating System")

                InfoRow { label: i18n.tr("Name"); value: info.distroName }
                InfoRow { label: i18n.tr("Version"); value: info.distroVersion }
                InfoRow { label: i18n.tr("ID"); value: info.distroId }
                InfoRow { label: i18n.tr("Kernel"); value: info.kernel }
                InfoRow { label: i18n.tr("Architecture"); value: info.architecture }
            }

            InfoSection {
                id: hardwareSection
                width: parent.width
                title: i18n.tr("Hardware")

                InfoRow { label: i18n.tr("Device"); value: info.deviceName }
                InfoRow { label: i18n.tr("Processor"); value: info.cpuModel }
                InfoRow { label: i18n.tr("Cores"); value: info.cpuCores > 0 ? String(info.cpuCores) : "" }
                InfoRow { label: i18n.tr("Threads"); value: info.cpuThreads > 0 ? String(info.cpuThreads) : "" }
                InfoRow { label: i18n.tr("Memory"); value: info.totalMemory }
            }

            InfoSection {
                id: displaySection
                width: parent.width
                title: i18n.tr("Display")

                InfoRow {
                    label: i18n.tr("Resolution")
                    value: Math.round(Screen.width * Screen.devicePixelRatio)
                           + " \u00d7 "
                           + Math.round(Screen.height * Screen.devicePixelRatio)
                }
                InfoRow { label: i18n.tr("Name"); value: Screen.name }
                InfoRow {
                    label: i18n.tr("Monitor")
                    value: [Screen.manufacturer, Screen.model].filter(function (part) {
                        return part !== "" && part.indexOf("Fake") !== 0
                    }).join(" ")
                }
            }

            InfoSection {
                id: desktopSection
                width: parent.width
                title: i18n.tr("Desktop Environment")

                InfoRow { label: i18n.tr("Name"); value: info.desktopName }
                InfoRow { label: i18n.tr("Session type"); value: info.sessionType }
            }
        }
    }
}
