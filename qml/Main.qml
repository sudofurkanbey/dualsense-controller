import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

import "components"

ApplicationWindow {
    id: window
    width: 1120
    height: 740
    minimumWidth: 960
    minimumHeight: 680
    visible: true
    title: i18n.t("appTitle")
    color: "#090a0d"

    I18n {
        id: i18n
        lang: "en"
        onLangChanged: if (typeof trayController !== "undefined") trayController.language = lang
    }

    property int currentTab: 0 // 0=Dashboard, 1=Triggers, 2=Haptics, 3=Lighting, 4=Profiles
    property color currentLightColor: "#4f8ff7"

    Connections {
        target: controller
        function onToastRequested(title, message, type) {
            toast.show(title, message, type);
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        /* Top Header Bar */
        Rectangle {
            Layout.fillWidth: true
            height: 62
            color: "#0e1015"
            border.color: "#1e232f"
            border.width: 1

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 18
                anchors.rightMargin: 18
                spacing: 12

                // Logo & Engine Branding
                RowLayout {
                    spacing: 12
                    Rectangle {
                        width: 34; height: 34; radius: 8
                        color: "#f3f4f6"
                        Text {
                            anchors.centerIn: parent
                            text: "D"
                            font.bold: true
                            color: "#090a0d"
                            font.pixelSize: 16
                        }
                    }

                    Column {
                        spacing: 1
                        Row {
                            spacing: 6
                            Text {
                                text: i18n.t("brandName")
                                font.pixelSize: 15
                                font.bold: true
                                color: "#f3f4f6"
                            }
                            Rectangle {
                                width: 36; height: 16; radius: 4
                                color: "#1a1e28"
                                border.color: "#2a3142"
                                anchors.verticalCenter: parent.verticalCenter
                                Text {
                                    anchors.centerIn: parent
                                    text: "v1.3"
                                    font.bold: true
                                    font.pixelSize: 9
                                    color: "#4f8ff7"
                                }
                            }
                        }
                        Text {
                            text: i18n.t("brandSub")
                            font.pixelSize: 10
                            color: "#9ca3af"
                        }
                    }
                }

                Item { Layout.fillWidth: true }

                // Language Switcher Pill (EN | TR)
                Rectangle {
                    height: 34
                    width: 82
                    radius: 8
                    color: "#1a1e28"
                    border.color: "#262c3b"

                    Row {
                        anchors.centerIn: parent
                        spacing: 2

                        Repeater {
                            model: ["en", "tr"]

                            Rectangle {
                                width: 37; height: 26; radius: 6
                                color: (i18n.lang === modelData) ? "#f3f4f6" : (langHoverArea.containsMouse ? "#232938" : "transparent")

                                Behavior on color { ColorAnimation { duration: 120 } }

                                Text {
                                    anchors.centerIn: parent
                                    text: modelData.toUpperCase()
                                    font.bold: true
                                    font.pixelSize: 10
                                    color: (i18n.lang === modelData) ? "#090a0d" : "#9ca3af"
                                }

                                MouseArea {
                                    id: langHoverArea
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: i18n.lang = modelData
                                }
                            }
                        }
                    }
                }

                // Quick Action: Reset to Stock Gamepad
                Rectangle {
                    visible: controller.connected
                    height: 34
                    width: resetStockRow.width + 22
                    radius: 8
                    color: stockHoverArea.containsMouse ? "#232938" : "#1a1e28"
                    border.color: stockHoverArea.containsMouse ? "#4f8ff7" : "#262c3b"

                    Behavior on color { ColorAnimation { duration: 150 } }
                    Behavior on border.color { ColorAnimation { duration: 150 } }

                    Row {
                        id: resetStockRow
                        anchors.centerIn: parent
                        spacing: 7

                        Text {
                            text: "↺"
                            font.bold: true
                            color: "#4f8ff7"
                            font.pixelSize: 13
                        }
                        Text {
                            text: i18n.t("resetStock")
                            font.bold: true
                            font.pixelSize: 11
                            color: "#f3f4f6"
                        }
                    }

                    MouseArea {
                        id: stockHoverArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: controller.resetToStock()
                    }
                }

                // Live Connection Status Badge (Distinct USB vs BT)
                Rectangle {
                    height: 34
                    width: connRow.width + 22
                    radius: 17
                    color: !controller.connected ? "#1a1e28" : (controller.isUsbMode ? "#0e2419" : "#132036")
                    border.color: !controller.connected ? "#262c3b" : (controller.isUsbMode ? "#1f5137" : "#2c4f8a")

                    Row {
                        id: connRow
                        anchors.centerIn: parent
                        spacing: 8

                        Rectangle {
                            width: 7; height: 7; radius: 4
                            anchors.verticalCenter: parent.verticalCenter
                            color: !controller.connected ? "#e59a32" : (controller.isUsbMode ? "#34c77b" : "#4f8ff7")

                            SequentialAnimation on opacity {
                                running: !controller.connected
                                loops: Animation.Infinite
                                NumberAnimation { from: 0.3; to: 1.0; duration: 800 }
                                NumberAnimation { from: 1.0; to: 0.3; duration: 800 }
                            }
                        }

                        Text {
                            text: {
                                if (!controller.connected) return i18n.t("waitingController");
                                if (controller.isUsbMode) return i18n.t("usbConn");
                                return i18n.t("btConn");
                            }
                            color: controller.connected ? "#f3f4f6" : "#9ca3af"
                            font.pixelSize: 11
                            font.bold: true
                        }
                    }
                }

                // Emulation Mode Header Pill
                Rectangle {
                    visible: controller.connected
                    height: 34
                    width: emuHeaderRow.width + 20
                    radius: 17
                    color: controller.isEmulating ? "#132036" : "#1a1e28"
                    border.color: controller.isEmulating ? "#2c4f8a" : "#262c3b"

                    Row {
                        id: emuHeaderRow
                        anchors.centerIn: parent
                        spacing: 6

                        Rectangle {
                            width: 6; height: 6; radius: 3
                            anchors.verticalCenter: parent.verticalCenter
                            color: controller.isEmulating ? "#4f8ff7" : "#6b7280"
                        }
                        Text {
                            text: controller.emulationModeName
                            font.bold: true
                            font.pixelSize: 11
                            color: controller.isEmulating ? "#4f8ff7" : "#9ca3af"
                        }
                    }
                }

                // Battery Badge
                Rectangle {
                    visible: controller.connected
                    height: 34
                    width: battRow.width + 18
                    radius: 17
                    color: "#1a1e28"
                    border.color: "#262c3b"

                    Row {
                        id: battRow
                        anchors.centerIn: parent
                        spacing: 6

                        Text {
                            text: controller.isCharging ? "⚡" : "BAT"
                            font.pixelSize: controller.isCharging ? 11 : 9
                            font.bold: true
                            color: "#9ca3af"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                        Text {
                            text: controller.batteryLevel + "%"
                            color: (controller.batteryLevel > 20) ? "#f3f4f6" : "#e5534b"
                            font.pixelSize: 11
                            font.bold: true
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                }

                // Bluetooth Power Off Button
                Rectangle {
                    visible: controller.isBluetoothMode
                    height: 34
                    width: 34
                    radius: 17
                    color: pwrArea.containsMouse ? "#291314" : "#1a1e28"
                    border.color: pwrArea.containsMouse ? "#e5534b" : "#262c3b"

                    Text {
                        anchors.centerIn: parent
                        text: "⏻"
                        color: "#e5534b"
                        font.pixelSize: 14
                    }

                    MouseArea {
                        id: pwrArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: controller.powerOff()
                    }
                }
            }
        }

        /* Main Workspace: Left Nav + Content Area */
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            /* Left Sidebar Navigation */
            Rectangle {
                Layout.fillHeight: true
                width: window.width < 1040 ? 188 : 212
                color: "#0e1015"
                border.color: "#1e232f"
                border.width: 1

                Behavior on width { NumberAnimation { duration: 150; easing.type: Easing.OutCubic } }

                Column {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 6

                    Repeater {
                        model: [
                            { id: 0, icon: "◎", label: i18n.t("tabCockpit") },
                            { id: 1, icon: "◈", label: i18n.t("tabTriggers") },
                            { id: 2, icon: "≈", label: i18n.t("tabHaptics") },
                            { id: 3, icon: "◐", label: i18n.t("tabLighting") },
                            { id: 4, icon: "▤", label: i18n.t("tabProfiles") }
                        ]

                        Rectangle {
                            width: parent.width
                            height: 42
                            radius: 9
                            color: (window.currentTab === modelData.id) ? "#181c26" : (tabArea.containsMouse ? "#13161d" : "transparent")
                            border.color: (window.currentTab === modelData.id) ? "#2a3142" : "transparent"

                            Behavior on color { ColorAnimation { duration: 140 } }

                            // Crisp left active accent pill
                            Rectangle {
                                visible: window.currentTab === modelData.id
                                width: 3
                                height: 20
                                radius: 2
                                anchors.left: parent.left
                                anchors.leftMargin: 4
                                anchors.verticalCenter: parent.verticalCenter
                                color: "#4f8ff7"
                            }

                            Row {
                                anchors.fill: parent
                                anchors.leftMargin: 16
                                spacing: 11

                                Text {
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: modelData.icon
                                    font.pixelSize: 14
                                    font.bold: true
                                    color: (window.currentTab === modelData.id) ? "#4f8ff7" : "#6b7280"
                                }

                                Text {
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: modelData.label
                                    color: (window.currentTab === modelData.id) ? "#f3f4f6" : "#9ca3af"
                                    font.pixelSize: 12
                                    font.bold: (window.currentTab === modelData.id)
                                }
                            }

                            MouseArea {
                                id: tabArea
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: window.currentTab = modelData.id
                            }
                        }
                    }
                }
            }

            /* Content Pages */
            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                // Page 0: Live Cockpit
                Item {
                    anchors.fill: parent
                    anchors.margins: 20
                    visible: window.currentTab === 0
                    opacity: visible ? 1.0 : 0.0
                    Behavior on opacity { NumberAnimation { duration: 180 } }

                    ColumnLayout {
                        anchors.fill: parent
                        spacing: 14

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 12
                            Text {
                                Layout.fillWidth: true
                                text: controller.deviceName
                                font.pixelSize: 18
                                font.bold: true
                                color: "#f3f4f6"
                                elide: Text.ElideRight
                            }
                        }

                        // Virtual Controller Emulation Selector Card
                        Rectangle {
                            Layout.fillWidth: true
                            height: 58
                            radius: 12
                            clip: true
                            color: "#13161d"
                            border.color: controller.isEmulating ? "#2c4f8a" : "#202531"
                            border.width: 1

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 14
                                anchors.rightMargin: 14
                                spacing: 10

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    Layout.minimumWidth: 0
                                    spacing: 2
                                    Text {
                                        Layout.fillWidth: true
                                        text: i18n.t("emuTitle")
                                        font.bold: true
                                        font.pixelSize: 12
                                        color: "#f3f4f6"
                                        elide: Text.ElideRight
                                    }
                                    Text {
                                        Layout.fillWidth: true
                                        text: controller.emulationMode === 1
                                              ? i18n.t("emuX360Desc")
                                              : (controller.emulationMode === 2
                                                 ? i18n.t("emuDS4Desc")
                                                 : i18n.t("emuNativeDesc"))
                                        font.pixelSize: 10
                                        color: controller.isEmulating ? "#34c77b" : "#9ca3af"
                                        elide: Text.ElideRight
                                    }
                                }

                                // Segmented Mode Buttons
                                Row {
                                    spacing: 6
                                    Repeater {
                                        model: [
                                            { id: 0, label: i18n.t("emuBtnNative") },
                                            { id: 1, label: i18n.t("emuBtnX360") },
                                            { id: 2, label: i18n.t("emuBtnDS4") }
                                        ]

                                        Rectangle {
                                            width: window.width < 1040 ? 86 : 100
                                            height: 32; radius: 7
                                            color: (controller.emulationMode === modelData.id) ? "#f3f4f6" : (emuBtnArea.containsMouse ? "#232938" : "#1a1e28")
                                            border.color: (controller.emulationMode === modelData.id) ? "#f3f4f6" : "#262c3b"

                                            Behavior on color { ColorAnimation { duration: 120 } }

                                            Text {
                                                anchors.centerIn: parent
                                                text: modelData.label
                                                font.bold: true
                                                font.pixelSize: 11
                                                color: (controller.emulationMode === modelData.id) ? "#090a0d" : "#d1d5db"
                                            }

                                            MouseArea {
                                                id: emuBtnArea
                                                anchors.fill: parent
                                                hoverEnabled: true
                                                cursorShape: Qt.PointingHandCursor
                                                onClicked: controller.setEmulationMode(modelData.id)
                                            }
                                        }
                                    }
                                }

                                // Open Gamepad Tester Web Button
                                Rectangle {
                                    height: 32
                                    width: testWebLabel.implicitWidth + 22
                                    radius: 7
                                    color: testWebArea.containsMouse ? "#143525" : "#0e2419"
                                    border.color: "#1f5137"

                                    Text {
                                        id: testWebLabel
                                        anchors.centerIn: parent
                                        text: i18n.t("testBrowser")
                                        font.bold: true
                                        font.pixelSize: 11
                                        color: "#34c77b"
                                    }

                                    MouseArea {
                                        id: testWebArea
                                        anchors.fill: parent
                                        hoverEnabled: true
                                        cursorShape: Qt.PointingHandCursor
                                        onClicked: Qt.openUrlExternally("https://hardwaretester.com/gamepad")
                                    }
                                }
                            }
                        }

                        ControllerVisualizer {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            lightbarColor: window.currentLightColor
                        }
                    }
                }

                // Page 1: Adaptive Triggers Studio
                Item {
                    anchors.fill: parent
                    anchors.margins: 20
                    visible: window.currentTab === 1
                    opacity: visible ? 1.0 : 0.0
                    Behavior on opacity { NumberAnimation { duration: 180 } }

                    TriggerStudio {
                        anchors.fill: parent
                        i18n: i18n
                        onTriggerApplied: function(name, side) {
                            toast.show(i18n.t("triggerAppliedTitle"), i18n.t("triggerAppliedMsg").arg(name).arg(side), "success");
                        }
                        onToastRequested: function(title, message, type) {
                            toast.show(title, message, type);
                        }
                    }
                }

                // Page 2: Audio & Haptics Engine (USB vs Bluetooth)
                Item {
                    anchors.fill: parent
                    anchors.margins: 20
                    visible: window.currentTab === 2
                    opacity: visible ? 1.0 : 0.0
                    Behavior on opacity { NumberAnimation { duration: 180 } }

                    AudioHapticsPanel {
                        anchors.fill: parent
                        i18n: i18n
                    }
                }

                // Page 3: Lighting & LED
                Item {
                    anchors.fill: parent
                    anchors.margins: 20
                    visible: window.currentTab === 3
                    opacity: visible ? 1.0 : 0.0
                    Behavior on opacity { NumberAnimation { duration: 180 } }

                    LightingPanel {
                        anchors.fill: parent
                        i18n: i18n
                        onColorChanged: function(c) {
                            window.currentLightColor = c;
                        }
                    }
                }

                // Page 4: Game Profiles
                Item {
                    id: pageProfiles
                    anchors.fill: parent
                    anchors.margins: 20
                    visible: window.currentTab === 4
                    opacity: visible ? 1.0 : 0.0
                    Behavior on opacity { NumberAnimation { duration: 180 } }

                    GlassCard {
                        anchors.fill: parent

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 12

                            // Header of Game Profiles
                            RowLayout {
                                Layout.fillWidth: true
                                spacing: 12

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    Layout.minimumWidth: 0
                                    spacing: 3
                                    Text {
                                        Layout.fillWidth: true
                                        text: i18n.t("profTitle")
                                        font.pixelSize: 18
                                        font.bold: true
                                        color: "#f3f4f6"
                                        elide: Text.ElideRight
                                    }
                                    Text {
                                        Layout.fillWidth: true
                                        text: i18n.t("profSubtitle")
                                        color: "#9ca3af"
                                        font.pixelSize: 11
                                        wrapMode: Text.WordWrap
                                    }
                                }

                                // Reset All Button in Profiles
                                Rectangle {
                                    height: 34
                                    Layout.preferredWidth: Math.max(130, resetProfRow.width + 22)
                                    radius: 7
                                    color: resetProfArea.containsMouse ? "#232938" : "#1a1e28"
                                    border.color: "#2a3142"

                                    Row {
                                        id: resetProfRow
                                        anchors.centerIn: parent
                                        spacing: 6
                                        Text { text: "↺"; color: "#4f8ff7"; font.bold: true }
                                        Text { text: i18n.t("resetStock"); color: "#f3f4f6"; font.bold: true; font.pixelSize: 11 }
                                    }

                                    MouseArea {
                                        id: resetProfArea
                                        anchors.fill: parent
                                        hoverEnabled: true
                                        cursorShape: Qt.PointingHandCursor
                                        onClicked: controller.resetToStock()
                                    }
                                }
                            }

                            Rectangle {
                                Layout.fillWidth: true
                                height: 1
                                color: "#202531"
                            }

                            // Scrollable Profiles List (never clips vertically at 680px)
                            Flickable {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                clip: true
                                contentWidth: width
                                contentHeight: profilesCol.implicitHeight
                                boundsBehavior: Flickable.StopAtBounds

                                ColumnLayout {
                                    id: profilesCol
                                    width: parent.width
                                    spacing: 8

                                    Repeater {
                                        model: [
                                            {
                                                id: "tlou",
                                                title: i18n.t("profTlouTitle"),
                                                desc: i18n.t("profTlouDesc"),
                                                color: "#34c77b",
                                                l2Tag: "Aim: Spring 4",
                                                r2Tag: "Bow: Draw 7 / Snap 8"
                                            },
                                            {
                                                id: "fps",
                                                title: i18n.t("profFpsTitle"),
                                                desc: i18n.t("profFpsDesc"),
                                                color: "#4f8ff7",
                                                l2Tag: "Aim: Stop Wall",
                                                r2Tag: "Fire: Auto Recoil"
                                            },
                                            {
                                                id: "racing",
                                                title: i18n.t("profRaceTitle"),
                                                desc: i18n.t("profRaceDesc"),
                                                color: "#e59a32",
                                                l2Tag: "Brake: ABS Pulse",
                                                r2Tag: "Gas: Throttle 5"
                                            },
                                            {
                                                id: "spiderman",
                                                title: i18n.t("profSpideyTitle"),
                                                desc: i18n.t("profSpideyDesc"),
                                                color: "#e5534b",
                                                l2Tag: "L2: Web Tension",
                                                r2Tag: "R2: Attack Break"
                                            },
                                            {
                                                id: "stock",
                                                title: i18n.t("profStockTitle"),
                                                desc: i18n.t("profStockDesc"),
                                                color: "#9ca3af",
                                                l2Tag: "L2: Off",
                                                r2Tag: "R2: Off"
                                            }
                                        ]

                                        Rectangle {
                                            Layout.fillWidth: true
                                            height: 62
                                            radius: 10
                                            color: (controller.activeProfileId === modelData.id) ? "#19202e" : "#0e1015"
                                            border.color: (controller.activeProfileId === modelData.id) ? "#4f8ff7" : "#202531"
                                            border.width: 1

                                            Behavior on color { ColorAnimation { duration: 150 } }
                                            Behavior on border.color { ColorAnimation { duration: 150 } }

                                            RowLayout {
                                                anchors.fill: parent
                                                anchors.margins: 12
                                                spacing: 12

                                                Rectangle {
                                                    width: 10; height: 10; radius: 5
                                                    color: modelData.color
                                                }

                                                ColumnLayout {
                                                    Layout.fillWidth: true
                                                    Layout.minimumWidth: 0
                                                    spacing: 2

                                                    Text {
                                                        Layout.fillWidth: true
                                                        text: modelData.title
                                                        font.bold: true
                                                        color: "#f3f4f6"
                                                        font.pixelSize: 13
                                                        elide: Text.ElideRight
                                                    }
                                                    Text {
                                                        Layout.fillWidth: true
                                                        text: modelData.desc
                                                        color: "#9ca3af"
                                                        font.pixelSize: 11
                                                        elide: Text.ElideRight
                                                    }
                                                }

                                                // Tags (hidden smoothly on compact widths)
                                                Row {
                                                    visible: window.width >= 1060
                                                    spacing: 6

                                                    Rectangle {
                                                        height: 22; width: l2Txt.width + 12; radius: 5; color: "#1a1e28"
                                                        Text { id: l2Txt; anchors.centerIn: parent; text: modelData.l2Tag; font.pixelSize: 10; color: "#9ca3af" }
                                                    }
                                                    Rectangle {
                                                        height: 22; width: r2Txt.width + 12; radius: 5; color: "#1a1e28"
                                                        Text { id: r2Txt; anchors.centerIn: parent; text: modelData.r2Tag; font.pixelSize: 10; color: "#9ca3af" }
                                                    }
                                                }

                                                // Status Pill or Apply Button
                                                Item {
                                                    Layout.preferredWidth: 104
                                                    height: 32

                                                    Rectangle {
                                                        visible: controller.activeProfileId === modelData.id
                                                        anchors.fill: parent
                                                        radius: 7
                                                        color: "#0e2419"
                                                        border.color: "#1f5137"

                                                        Row {
                                                            anchors.centerIn: parent
                                                            spacing: 6
                                                            Text { text: "✓"; font.bold: true; font.pixelSize: 11; color: "#34c77b" }
                                                            Text { text: i18n.t("profActive"); font.bold: true; font.pixelSize: 11; color: "#34c77b" }
                                                        }
                                                    }

                                                    Rectangle {
                                                        visible: controller.activeProfileId !== modelData.id
                                                        anchors.fill: parent
                                                        radius: 7
                                                        color: applyArea.containsMouse ? "#ffffff" : "#f3f4f6"

                                                        Behavior on color { ColorAnimation { duration: 120 } }

                                                        Text {
                                                            anchors.centerIn: parent
                                                            text: i18n.t("profApply")
                                                            font.bold: true
                                                            font.pixelSize: 11
                                                            color: "#090a0d"
                                                        }

                                                        MouseArea {
                                                            id: applyArea
                                                            anchors.fill: parent
                                                            hoverEnabled: true
                                                            cursorShape: Qt.PointingHandCursor
                                                            onClicked: controller.applyProfile(modelData.id)
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    /* Floating Modern Aesthetic Toast (Adheres strictly to Rule 1) */
    CustomToast {
        id: toast
        anchors.horizontalCenter: parent.horizontalCenter
        z: 100
    }
}
