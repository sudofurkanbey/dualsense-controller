import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    width: 800
    height: 520

    signal colorChanged(color c)

    property var i18n
    property int redVal: 79
    property int greenVal: 143
    property int blueVal: 247

    property int activePlayer: 1
    property int micMode: 0 // 0=Off, 1=On, 2=Pulse

    RowLayout {
        anchors.fill: parent
        spacing: 16

        /* Left: RGB Lightbar */
        GlassCard {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 1
            Layout.minimumWidth: 0

            ColumnLayout {
                anchors.fill: parent
                spacing: 16

                Text {
                    Layout.fillWidth: true
                    text: root.i18n.t("lightTitle")
                    font.pixelSize: 16
                    font.bold: true
                    color: "#f3f4f6"
                }

                // Current Color Preview Box
                Rectangle {
                    Layout.fillWidth: true
                    height: 54
                    radius: 10
                    color: Qt.rgba(root.redVal / 255.0, root.greenVal / 255.0, root.blueVal / 255.0, 1.0)
                    border.color: "#2a3142"
                    border.width: 1

                    Text {
                        anchors.centerIn: parent
                        text: "RGB (" + root.redVal + ", " + root.greenVal + ", " + root.blueVal + ")"
                        color: (root.redVal + root.greenVal + root.blueVal > 380) ? "#090a0d" : "#f3f4f6"
                        font.bold: true
                        font.pixelSize: 13
                    }
                }

                // Preset Swatches
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    Item { Layout.fillWidth: true }

                    Repeater {
                        model: [
                            { r: 0, g: 67, b: 156 },    // Sony Classic Blue
                            { r: 79, g: 143, b: 247 },  // Glacier Steel
                            { r: 52, g: 199, b: 123 },  // Sage Green
                            { r: 229, g: 154, b: 50 },  // Ochre Amber
                            { r: 229, g: 83, b: 75 },   // Coral Crimson
                            { r: 156, g: 163, b: 175 }, // Titanium
                            { r: 243, g: 244, b: 246 }  // Alabaster White
                        ]

                        Rectangle {
                            width: 30
                            height: 30
                            radius: 15
                            color: Qt.rgba(modelData.r / 255.0, modelData.g / 255.0, modelData.b / 255.0, 1.0)
                            border.color: "#f3f4f6"
                            border.width: (root.redVal === modelData.r && root.greenVal === modelData.g && root.blueVal === modelData.b) ? 2 : 0
                            scale: swatchArea.containsMouse ? 1.1 : 1.0

                            Behavior on scale { NumberAnimation { duration: 100 } }

                            MouseArea {
                                id: swatchArea
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: {
                                    root.redVal = modelData.r;
                                    root.greenVal = modelData.g;
                                    root.blueVal = modelData.b;
                                    sendColor();
                                }
                            }
                        }
                    }

                    Item { Layout.fillWidth: true }
                }

                /* Red Slider */
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 3
                    RowLayout {
                        Layout.fillWidth: true
                        Text { Layout.fillWidth: true; text: root.i18n.t("lightRed"); color: "#e5534b"; font.pixelSize: 12 }
                        Text { text: root.redVal.toString(); color: "#9ca3af"; font.pixelSize: 12 }
                    }
                    StudioSlider {
                        Layout.fillWidth: true; from: 0; to: 255; stepSize: 1
                        value: root.redVal
                        accentColor: "#e5534b"
                        onMoved: { root.redVal = Math.round(value); sendColor(); }
                    }
                }

                /* Green Slider */
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 3
                    RowLayout {
                        Layout.fillWidth: true
                        Text { Layout.fillWidth: true; text: root.i18n.t("lightGreen"); color: "#34c77b"; font.pixelSize: 12 }
                        Text { text: root.greenVal.toString(); color: "#9ca3af"; font.pixelSize: 12 }
                    }
                    StudioSlider {
                        Layout.fillWidth: true; from: 0; to: 255; stepSize: 1
                        value: root.greenVal
                        accentColor: "#34c77b"
                        onMoved: { root.greenVal = Math.round(value); sendColor(); }
                    }
                }

                /* Blue Slider */
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 3
                    RowLayout {
                        Layout.fillWidth: true
                        Text { Layout.fillWidth: true; text: root.i18n.t("lightBlue"); color: "#4f8ff7"; font.pixelSize: 12 }
                        Text { text: root.blueVal.toString(); color: "#9ca3af"; font.pixelSize: 12 }
                    }
                    StudioSlider {
                        Layout.fillWidth: true; from: 0; to: 255; stepSize: 1
                        value: root.blueVal
                        accentColor: "#4f8ff7"
                        onMoved: { root.blueVal = Math.round(value); sendColor(); }
                    }
                }

                Item { Layout.fillHeight: true }
            }
        }

        /* Right: Player LEDs & Rumble Motors */
        GlassCard {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 1
            Layout.minimumWidth: 0

            ColumnLayout {
                anchors.fill: parent
                spacing: 20

                Text {
                    Layout.fillWidth: true
                    text: root.i18n.t("playerTitle")
                    font.pixelSize: 16
                    font.bold: true
                    color: "#f3f4f6"
                }

                /* Player LED Selection */
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    Text { text: root.i18n.t("playerNumber"); color: "#d1d5db"; font.pixelSize: 12 }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8
                        Repeater {
                            model: [1, 2, 3, 4, 5]
                            Rectangle {
                                Layout.fillWidth: true
                                Layout.preferredWidth: 1
                                height: 36; radius: 8
                                color: (root.activePlayer === modelData) ? "#f3f4f6" : (pArea.containsMouse ? "#232938" : "#1a1e28")
                                border.color: (root.activePlayer === modelData) ? "#f3f4f6" : "#262c3b"

                                Behavior on color { ColorAnimation { duration: 120 } }

                                Text {
                                    anchors.centerIn: parent
                                    text: "P" + modelData
                                    font.bold: true
                                    color: (root.activePlayer === modelData) ? "#090a0d" : "#9ca3af"
                                }

                                MouseArea {
                                    id: pArea
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: {
                                        root.activePlayer = modelData;
                                        controller.setPlayerLeds(modelData);
                                    }
                                }
                            }
                        }
                    }
                }

                /* Mic Mute LED */
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    Text { text: root.i18n.t("micTitle"); color: "#d1d5db"; font.pixelSize: 12 }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8
                        Repeater {
                            model: [
                                { name: root.i18n.t("micOff"), val: 0 },
                                { name: root.i18n.t("micSolid"), val: 1 },
                                { name: root.i18n.t("micPulse"), val: 2 }
                            ]
                            Rectangle {
                                Layout.fillWidth: true
                                Layout.preferredWidth: 1
                                height: 34; radius: 8
                                color: (root.micMode === modelData.val) ? "#261b0c" : (micArea.containsMouse ? "#232938" : "#1a1e28")
                                border.color: (root.micMode === modelData.val) ? "#e59a32" : "#262c3b"

                                Behavior on color { ColorAnimation { duration: 120 } }

                                Text {
                                    anchors.centerIn: parent
                                    text: modelData.name
                                    font.pixelSize: 11
                                    font.bold: true
                                    color: (root.micMode === modelData.val) ? "#e59a32" : "#9ca3af"
                                }

                                MouseArea {
                                    id: micArea
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: {
                                        root.micMode = modelData.val;
                                        controller.setMicLed(modelData.val);
                                    }
                                }
                            }
                        }
                    }
                }

                /* Test Rumble Motors */
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 10

                    Text { text: root.i18n.t("rumbleCardTitle"); color: "#d1d5db"; font.pixelSize: 12 }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 44
                        radius: 8
                        color: rumbleBtnArea.containsMouse ? "#ffffff" : "#f3f4f6"
                        scale: rumbleBtnArea.pressed ? 0.985 : 1.0

                        Behavior on color { ColorAnimation { duration: 120 } }
                        Behavior on scale { NumberAnimation { duration: 90 } }

                        Text {
                            anchors.centerIn: parent
                            text: root.i18n.t("rumblePulseBtn")
                            font.bold: true
                            color: "#090a0d"
                            font.pixelSize: 12
                        }

                        MouseArea {
                            id: rumbleBtnArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: controller.pulseRumble(255, 255, 1000)
                        }
                    }
                }

                Item { Layout.fillHeight: true }
            }
        }
    }

    function sendColor() {
        controller.setLightbar(root.redVal, root.greenVal, root.blueVal);
        root.colorChanged(Qt.rgba(root.redVal / 255.0, root.greenVal / 255.0, root.blueVal / 255.0, 1.0));
    }
}
