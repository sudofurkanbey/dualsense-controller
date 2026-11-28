import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    width: 800
    height: 520

    property var i18n

    RowLayout {
        anchors.fill: parent
        spacing: 16

        /* Left Card: Audio-to-Haptics Engine (USB Exclusive) */
        GlassCard {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 1
            Layout.minimumWidth: 0

            ColumnLayout {
                anchors.fill: parent
                spacing: 14

                // Section Title
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 10

                    Rectangle {
                        width: 32; height: 32; radius: 8
                        color: "#1a1e28"
                        border.color: "#2a3142"
                        Layout.alignment: Qt.AlignTop
                        Text {
                            anchors.centerIn: parent
                            text: "≈"
                            font.pixelSize: 16
                            font.bold: true
                            color: "#4f8ff7"
                        }
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.minimumWidth: 0
                        spacing: 2
                        Text {
                            Layout.fillWidth: true
                            text: root.i18n.t("ahTitle")
                            font.pixelSize: 15
                            font.bold: true
                            color: "#f3f4f6"
                            wrapMode: Text.WordWrap
                        }
                        Text {
                            Layout.fillWidth: true
                            text: root.i18n.t("ahSubtitle")
                            font.pixelSize: 11
                            color: "#9ca3af"
                            wrapMode: Text.WordWrap
                        }
                    }

                    // USB Hardware Requirement Badge
                    Rectangle {
                        height: 24
                        Layout.preferredWidth: badgeText.implicitWidth + 18
                        Layout.alignment: Qt.AlignTop
                        radius: 12
                        color: controller.isUsbMode ? "#0e2419" : "#261b0c"
                        border.color: controller.isUsbMode ? "#1f5137" : "#593e16"

                        Text {
                            id: badgeText
                            anchors.centerIn: parent
                            text: controller.isUsbMode ? root.i18n.t("ahBadgeUsb") : root.i18n.t("ahBadgeReq")
                            font.pixelSize: 9
                            font.bold: true
                            color: controller.isUsbMode ? "#34c77b" : "#e59a32"
                        }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 1
                    color: "#202531"
                }

                // Status Banner
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: statusBannerRow.implicitHeight + 22
                    radius: 10
                    color: controller.isUsbMode ? "#0e2419" : "#261b0c"
                    border.color: controller.isUsbMode ? "#1f5137" : "#593e16"

                    RowLayout {
                        id: statusBannerRow
                        anchors.fill: parent
                        anchors.margins: 12
                        spacing: 12

                        Rectangle {
                            width: 24; height: 24; radius: 6
                            Layout.alignment: Qt.AlignTop
                            color: controller.isUsbMode ? "#143525" : "#3a2912"
                            Text {
                                anchors.centerIn: parent
                                text: controller.isUsbMode ? "✓" : "!"
                                font.bold: true
                                font.pixelSize: 12
                                color: controller.isUsbMode ? "#34c77b" : "#e59a32"
                            }
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            Layout.minimumWidth: 0
                            spacing: 3

                            Text {
                                Layout.fillWidth: true
                                text: controller.isUsbMode
                                      ? root.i18n.t("ahStatusUsbTitle")
                                      : root.i18n.t("ahStatusBtTitle")
                                font.bold: true
                                font.pixelSize: 12
                                color: controller.isUsbMode ? "#34c77b" : "#e59a32"
                                wrapMode: Text.WordWrap
                            }
                            Text {
                                Layout.fillWidth: true
                                text: controller.isUsbMode
                                      ? root.i18n.t("ahStatusUsbDesc")
                                      : root.i18n.t("ahStatusBtDesc")
                                font.pixelSize: 11
                                color: "#9ca3af"
                                wrapMode: Text.WordWrap
                            }
                        }
                    }
                }

                // Audio Haptics Loopback Toggle
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: loopbackRow.implicitHeight + 20
                    radius: 10
                    color: "#1a1e28"
                    border.color: "#262c3b"
                    opacity: controller.isUsbMode ? 1.0 : 0.45

                    RowLayout {
                        id: loopbackRow
                        anchors.fill: parent
                        anchors.leftMargin: 14
                        anchors.rightMargin: 14
                        anchors.topMargin: 10
                        anchors.bottomMargin: 10
                        spacing: 10

                        ColumnLayout {
                            Layout.fillWidth: true
                            Layout.minimumWidth: 0
                            spacing: 2
                            Text {
                                Layout.fillWidth: true
                                text: root.i18n.t("ahLoopbackTitle")
                                font.bold: true
                                font.pixelSize: 12
                                color: "#f3f4f6"
                                elide: Text.ElideRight
                            }
                            Text {
                                Layout.fillWidth: true
                                text: root.i18n.t("ahLoopbackDesc")
                                font.pixelSize: 10
                                color: "#9ca3af"
                                wrapMode: Text.WordWrap
                            }
                        }

                        Switch {
                            checked: controller.audioHapticsEnabled
                            enabled: controller.isUsbMode
                            onToggled: controller.setAudioHapticsEnabled(checked)
                        }
                    }
                }

                // Haptic Force / Gain Slider
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    opacity: controller.isUsbMode ? 1.0 : 0.45

                    RowLayout {
                        Layout.fillWidth: true
                        Text {
                            Layout.fillWidth: true
                            text: root.i18n.t("ahGainLabel")
                            color: "#d1d5db"
                            font.pixelSize: 12
                            elide: Text.ElideRight
                        }
                        Text {
                            text: controller.hapticGain + "%"
                            font.bold: true
                            color: "#4f8ff7"
                            font.pixelSize: 12
                        }
                    }

                    StudioSlider {
                        Layout.fillWidth: true
                        from: 0
                        to: 100
                        stepSize: 1
                        value: controller.hapticGain
                        enabled: controller.isUsbMode
                        accentColor: "#4f8ff7"
                        onMoved: controller.setHapticGain(Math.round(value))
                    }
                }

                Item { Layout.fillHeight: true }

                // Test Haptic Pulse Button
                Rectangle {
                    Layout.fillWidth: true
                    height: 42
                    radius: 8
                    color: testArea.containsMouse ? "#232938" : "#1a1e28"
                    border.color: testArea.containsMouse ? "#4f8ff7" : "#2a3142"
                    scale: testArea.pressed ? 0.985 : 1.0

                    Behavior on color { ColorAnimation { duration: 140 } }
                    Behavior on border.color { ColorAnimation { duration: 140 } }
                    Behavior on scale { NumberAnimation { duration: 90 } }

                    Text {
                        anchors.centerIn: parent
                        text: root.i18n.t("ahTestBtn")
                        font.bold: true
                        font.pixelSize: 12
                        color: "#f3f4f6"
                    }

                    MouseArea {
                        id: testArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: controller.playHapticTestPulse(75, 400)
                    }
                }
            }
        }

        /* Right Card: Dual Motor HID Rumble (Standard Emulation) */
        GlassCard {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 1
            Layout.minimumWidth: 0

            ColumnLayout {
                anchors.fill: parent
                spacing: 14

                // Section Title
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 10

                    Rectangle {
                        width: 32; height: 32; radius: 8
                        color: "#1a1e28"
                        border.color: "#2a3142"
                        Layout.alignment: Qt.AlignTop
                        Text {
                            anchors.centerIn: parent
                            text: "◈"
                            font.pixelSize: 15
                            font.bold: true
                            color: "#f3f4f6"
                        }
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.minimumWidth: 0
                        spacing: 2
                        Text {
                            Layout.fillWidth: true
                            text: root.i18n.t("rumbleTitle")
                            font.pixelSize: 15
                            font.bold: true
                            color: "#f3f4f6"
                            wrapMode: Text.WordWrap
                        }
                        Text {
                            Layout.fillWidth: true
                            text: root.i18n.t("rumbleSubtitle")
                            font.pixelSize: 11
                            color: "#9ca3af"
                            wrapMode: Text.WordWrap
                        }
                    }

                    Rectangle {
                        height: 24
                        Layout.preferredWidth: btBadgeText.implicitWidth + 18
                        Layout.alignment: Qt.AlignTop
                        radius: 12
                        color: "#132036"
                        border.color: "#2c4f8a"

                        Text {
                            id: btBadgeText
                            anchors.centerIn: parent
                            text: controller.isBluetoothMode ? root.i18n.t("rumbleBadgeBt") : root.i18n.t("rumbleBadgeBoth")
                            font.pixelSize: 9
                            font.bold: true
                            color: "#4f8ff7"
                        }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 1
                    color: "#202531"
                }

                // Explanatory note
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: rumbleNoteRow.implicitHeight + 22
                    radius: 10
                    color: "#1a1e28"
                    border.color: "#262c3b"

                    RowLayout {
                        id: rumbleNoteRow
                        anchors.fill: parent
                        anchors.margins: 12
                        spacing: 10

                        Rectangle {
                            width: 22; height: 22; radius: 6
                            Layout.alignment: Qt.AlignTop
                            color: "#222734"
                            Text {
                                anchors.centerIn: parent
                                text: "i"
                                font.bold: true
                                font.pixelSize: 11
                                color: "#4f8ff7"
                            }
                        }

                        Text {
                            text: root.i18n.t("rumbleNote")
                            font.pixelSize: 11
                            color: "#9ca3af"
                            wrapMode: Text.WordWrap
                            Layout.fillWidth: true
                            Layout.minimumWidth: 0
                        }
                    }
                }

                // Left Heavy Motor (Low Frequency)
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4

                    RowLayout {
                        Layout.fillWidth: true
                        Text {
                            Layout.fillWidth: true
                            text: root.i18n.t("rumbleHeavy")
                            color: "#d1d5db"
                            font.pixelSize: 12
                            elide: Text.ElideRight
                        }
                        Text { id: heavyVal; text: Math.round(heavySlider.value).toString(); font.bold: true; color: "#f3f4f6"; font.pixelSize: 12 }
                    }

                    StudioSlider {
                        id: heavySlider
                        Layout.fillWidth: true
                        from: 0; to: 255; stepSize: 1; value: 255
                        accentColor: "#4f8ff7"
                    }
                }

                // Right Light Motor (High Frequency)
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4

                    RowLayout {
                        Layout.fillWidth: true
                        Text {
                            Layout.fillWidth: true
                            text: root.i18n.t("rumbleLight")
                            color: "#d1d5db"
                            font.pixelSize: 12
                            elide: Text.ElideRight
                        }
                        Text { id: lightVal; text: Math.round(lightSlider.value).toString(); font.bold: true; color: "#f3f4f6"; font.pixelSize: 12 }
                    }

                    StudioSlider {
                        id: lightSlider
                        Layout.fillWidth: true
                        from: 0; to: 255; stepSize: 1; value: 200
                        accentColor: "#4f8ff7"
                    }
                }

                Item { Layout.fillHeight: true }

                // 1-Second Rumble Pulse Test Button
                Rectangle {
                    Layout.fillWidth: true
                    height: 42
                    radius: 8
                    color: rumbleTestArea.containsMouse ? "#ffffff" : "#f3f4f6"
                    scale: rumbleTestArea.pressed ? 0.985 : 1.0

                    Behavior on color { ColorAnimation { duration: 140 } }
                    Behavior on scale { NumberAnimation { duration: 90 } }

                    Text {
                        anchors.centerIn: parent
                        text: root.i18n.t("rumblePulseBtn")
                        font.bold: true
                        font.pixelSize: 12
                        color: "#090a0d"
                    }

                    MouseArea {
                        id: rumbleTestArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: controller.pulseRumble(Math.round(heavySlider.value), Math.round(lightSlider.value), 1000)
                    }
                }
            }
        }
    }
}
