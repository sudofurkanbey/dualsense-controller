import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    width: 860
    height: 480

    property color lightbarColor: "#4f8ff7"

    ColumnLayout {
        anchors.fill: parent
        spacing: 14

        /* Top Row: Left Stick Radar - Triggers & Bumpers - Right Stick Radar */
        RowLayout {
            Layout.fillWidth: true
            spacing: 14

            /* Left Stick Radar */
            GlassCard {
                Layout.preferredWidth: Math.min(240, Math.max(180, root.width * 0.27))
                Layout.minimumWidth: 175
                Layout.preferredHeight: 204

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 8

                    RowLayout {
                        Layout.fillWidth: true
                        Text {
                            text: "LEFT ANALOG"
                            font.bold: true
                            font.pixelSize: 10
                            color: "#9ca3af"
                        }
                        Item { Layout.fillWidth: true }
                        Rectangle {
                            width: 30; height: 20; radius: 6
                            color: controller.btnL3 ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.btnL3 ? "#7ab0ff" : "#262c3b"
                            Text {
                                anchors.centerIn: parent
                                text: "L3"
                                font.bold: true
                                font.pixelSize: 10
                                color: controller.btnL3 ? "#090a0d" : "#9ca3af"
                            }
                        }
                    }

                    // Radar Scope
                    Rectangle {
                        Layout.alignment: Qt.AlignHCenter
                        width: 112; height: 112; radius: 56
                        color: "#090a0d"
                        border.color: "#262c3b"
                        border.width: 1

                        Rectangle {
                            width: 74; height: 74; radius: 37
                            color: "transparent"
                            border.color: "#1a1e28"
                            anchors.centerIn: parent
                        }
                        Rectangle {
                            width: 36; height: 36; radius: 18
                            color: "transparent"
                            border.color: "#151820"
                            anchors.centerIn: parent
                        }

                        Rectangle { width: parent.width; height: 1; color: "#1c202b"; anchors.centerIn: parent }
                        Rectangle { width: 1; height: parent.height; color: "#1c202b"; anchors.centerIn: parent }

                        Rectangle {
                            id: lHalo
                            width: 24; height: 24; radius: 12
                            color: controller.btnL3 ? "#4f8ff744" : "#4f8ff722"
                            anchors.centerIn: lStickDot
                        }

                        Rectangle {
                            id: lStickDot
                            width: 14; height: 14; radius: 7
                            color: controller.btnL3 ? "#f3f4f6" : "#4f8ff7"
                            border.color: "#f3f4f6"
                            border.width: 1.5

                            x: (parent.width - width) / 2 + (controller.stickLX * 44)
                            y: (parent.height - height) / 2 + (controller.stickLY * 44)

                            Behavior on x { NumberAnimation { duration: 25; easing.type: Easing.OutQuad } }
                            Behavior on y { NumberAnimation { duration: 25; easing.type: Easing.OutQuad } }
                        }
                    }

                    Text {
                        Layout.alignment: Qt.AlignHCenter
                        text: "X: " + (controller.stickLX >= 0 ? "+" : "") + controller.stickLX.toFixed(2) + "  Y: " + (controller.stickLY >= 0 ? "+" : "") + controller.stickLY.toFixed(2)
                        font.pixelSize: 10
                        font.family: "Monospace"
                        font.bold: true
                        color: "#d1d5db"
                    }
                }
            }

            /* Center: L2/R2 Precision Pressure Meters & L1/R1 Bumpers */
            GlassCard {
                Layout.fillWidth: true
                Layout.minimumWidth: 0
                Layout.preferredHeight: 204

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 10

                    Text {
                        text: "PRECISION TRIGGERS & BUMPERS"
                        font.bold: true
                        font.pixelSize: 10
                        color: "#9ca3af"
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 10

                        Rectangle {
                            Layout.fillWidth: true
                            height: 30; radius: 6
                            color: controller.btnL1 ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.btnL1 ? "#7ab0ff" : "#262c3b"
                            border.width: 1

                            Behavior on color { ColorAnimation { duration: 80 } }

                            Text {
                                anchors.centerIn: parent
                                text: "L1 BUMPER"
                                font.bold: true
                                font.pixelSize: 10
                                color: controller.btnL1 ? "#090a0d" : "#9ca3af"
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            height: 30; radius: 6
                            color: controller.btnR1 ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.btnR1 ? "#7ab0ff" : "#262c3b"
                            border.width: 1

                            Behavior on color { ColorAnimation { duration: 80 } }

                            Text {
                                anchors.centerIn: parent
                                text: "R1 BUMPER"
                                font.bold: true
                                font.pixelSize: 10
                                color: controller.btnR1 ? "#090a0d" : "#9ca3af"
                            }
                        }
                    }

                    // L2 Pressure Gauge
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4

                        RowLayout {
                            Layout.fillWidth: true
                            Text { Layout.fillWidth: true; text: "L2 Analog Pressure"; font.bold: true; font.pixelSize: 11; color: "#f3f4f6"; elide: Text.ElideRight }
                            Text {
                                text: Math.round(controller.triggerL2 * 100) + "%"
                                font.bold: true; font.pixelSize: 11
                                color: (controller.triggerL2 > 0.05) ? "#4f8ff7" : "#9ca3af"
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            height: 12; radius: 6
                            color: "#090a0d"
                            border.color: controller.btnL2 ? "#4f8ff7" : "#262c3b"

                            Rectangle {
                                width: Math.max(12, parent.width * controller.triggerL2)
                                height: parent.height; radius: 6
                                color: (controller.triggerL2 > 0.85) ? "#34c77b" : "#4f8ff7"

                                Behavior on width { NumberAnimation { duration: 25 } }
                            }
                        }
                    }

                    // R2 Pressure Gauge
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4

                        RowLayout {
                            Layout.fillWidth: true
                            Text { Layout.fillWidth: true; text: "R2 Analog Pressure"; font.bold: true; font.pixelSize: 11; color: "#f3f4f6"; elide: Text.ElideRight }
                            Text {
                                text: Math.round(controller.triggerR2 * 100) + "%"
                                font.bold: true; font.pixelSize: 11
                                color: (controller.triggerR2 > 0.05) ? "#4f8ff7" : "#9ca3af"
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            height: 12; radius: 6
                            color: "#090a0d"
                            border.color: controller.btnR2 ? "#4f8ff7" : "#262c3b"

                            Rectangle {
                                width: Math.max(12, parent.width * controller.triggerR2)
                                height: parent.height; radius: 6
                                color: (controller.triggerR2 > 0.85) ? "#34c77b" : "#4f8ff7"

                                Behavior on width { NumberAnimation { duration: 25 } }
                            }
                        }
                    }
                }
            }

            /* Right Stick Radar */
            GlassCard {
                Layout.preferredWidth: Math.min(240, Math.max(180, root.width * 0.27))
                Layout.minimumWidth: 175
                Layout.preferredHeight: 204

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 8

                    RowLayout {
                        Layout.fillWidth: true
                        Text {
                            text: "RIGHT ANALOG"
                            font.bold: true
                            font.pixelSize: 10
                            color: "#9ca3af"
                        }
                        Item { Layout.fillWidth: true }
                        Rectangle {
                            width: 30; height: 20; radius: 6
                            color: controller.btnR3 ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.btnR3 ? "#7ab0ff" : "#262c3b"
                            Text {
                                anchors.centerIn: parent
                                text: "R3"
                                font.bold: true
                                font.pixelSize: 10
                                color: controller.btnR3 ? "#090a0d" : "#9ca3af"
                            }
                        }
                    }

                    // Radar Scope
                    Rectangle {
                        Layout.alignment: Qt.AlignHCenter
                        width: 112; height: 112; radius: 56
                        color: "#090a0d"
                        border.color: "#262c3b"
                        border.width: 1

                        Rectangle {
                            width: 74; height: 74; radius: 37
                            color: "transparent"
                            border.color: "#1a1e28"
                            anchors.centerIn: parent
                        }
                        Rectangle {
                            width: 36; height: 36; radius: 18
                            color: "transparent"
                            border.color: "#151820"
                            anchors.centerIn: parent
                        }

                        Rectangle { width: parent.width; height: 1; color: "#1c202b"; anchors.centerIn: parent }
                        Rectangle { width: 1; height: parent.height; color: "#1c202b"; anchors.centerIn: parent }

                        Rectangle {
                            id: rHalo
                            width: 24; height: 24; radius: 12
                            color: controller.btnR3 ? "#4f8ff744" : "#4f8ff722"
                            anchors.centerIn: rStickDot
                        }

                        Rectangle {
                            id: rStickDot
                            width: 14; height: 14; radius: 7
                            color: controller.btnR3 ? "#f3f4f6" : "#4f8ff7"
                            border.color: "#f3f4f6"
                            border.width: 1.5

                            x: (parent.width - width) / 2 + (controller.stickRX * 44)
                            y: (parent.height - height) / 2 + (controller.stickRY * 44)

                            Behavior on x { NumberAnimation { duration: 25; easing.type: Easing.OutQuad } }
                            Behavior on y { NumberAnimation { duration: 25; easing.type: Easing.OutQuad } }
                        }
                    }

                    Text {
                        Layout.alignment: Qt.AlignHCenter
                        text: "X: " + (controller.stickRX >= 0 ? "+" : "") + controller.stickRX.toFixed(2) + "  Y: " + (controller.stickRY >= 0 ? "+" : "") + controller.stickRY.toFixed(2)
                        font.pixelSize: 10
                        font.family: "Monospace"
                        font.bold: true
                        color: "#d1d5db"
                    }
                }
            }
        }

        /* Bottom Row: Authentic PlayStation Control Matrix */
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 14

            /* Left: Directional Pad */
            GlassCard {
                Layout.preferredWidth: Math.min(220, Math.max(170, root.width * 0.24))
                Layout.minimumWidth: 165
                Layout.fillHeight: true

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 8

                    Text { text: "DIRECTIONAL PAD"; font.bold: true; font.pixelSize: 10; color: "#9ca3af" }

                    Item {
                        Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                        width: 120
                        height: 120

                        Rectangle {
                            x: 44; y: 4; width: 32; height: 34; radius: 6
                            color: controller.dpadUp ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.dpadUp ? "#7ab0ff" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "▲"; color: controller.dpadUp ? "#090a0d" : "#9ca3af"; font.pixelSize: 12 }
                        }

                        Rectangle {
                            x: 6; y: 42; width: 34; height: 32; radius: 6
                            color: controller.dpadLeft ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.dpadLeft ? "#7ab0ff" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "◀"; color: controller.dpadLeft ? "#090a0d" : "#9ca3af"; font.pixelSize: 12 }
                        }

                        Rectangle {
                            x: 42; y: 40; width: 36; height: 36; radius: 4
                            color: "#13161d"
                        }

                        Rectangle {
                            x: 80; y: 42; width: 34; height: 32; radius: 6
                            color: controller.dpadRight ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.dpadRight ? "#7ab0ff" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "▶"; color: controller.dpadRight ? "#090a0d" : "#9ca3af"; font.pixelSize: 12 }
                        }

                        Rectangle {
                            x: 44; y: 78; width: 32; height: 34; radius: 6
                            color: controller.dpadDown ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.dpadDown ? "#7ab0ff" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "▼"; color: controller.dpadDown ? "#090a0d" : "#9ca3af"; font.pixelSize: 12 }
                        }
                    }
                }
            }

            /* Center: System Console & Touchpad */
            GlassCard {
                Layout.fillWidth: true
                Layout.minimumWidth: 0
                Layout.fillHeight: true

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 10

                    // System Buttons Row
                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 6

                        Rectangle {
                            Layout.fillWidth: true; height: 28; radius: 6
                            color: controller.btnCreate ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.btnCreate ? "#7ab0ff" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "SHARE"; font.bold: true; font.pixelSize: 9; color: controller.btnCreate ? "#090a0d" : "#9ca3af" }
                        }

                        Rectangle {
                            Layout.preferredWidth: 56; height: 28; radius: 14
                            color: controller.btnPs ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.btnPs ? "#7ab0ff" : "#2c4f8a"
                            Text { anchors.centerIn: parent; text: "PS"; font.bold: true; font.pixelSize: 10; color: controller.btnPs ? "#090a0d" : "#4f8ff7" }
                        }

                        Rectangle {
                            Layout.preferredWidth: 54; height: 28; radius: 6
                            color: controller.btnMute ? "#e59a32" : "#1a1e28"
                            border.color: controller.btnMute ? "#f3b760" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "MIC"; font.bold: true; font.pixelSize: 9; color: controller.btnMute ? "#090a0d" : "#9ca3af" }
                        }

                        Rectangle {
                            Layout.fillWidth: true; height: 28; radius: 6
                            color: controller.btnOptions ? "#4f8ff7" : "#1a1e28"
                            border.color: controller.btnOptions ? "#7ab0ff" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "OPTIONS"; font.bold: true; font.pixelSize: 9; color: controller.btnOptions ? "#090a0d" : "#9ca3af" }
                        }
                    }

                    // Multi-Touchpad Surface
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        radius: 8
                        color: "#090a0d"
                        border.color: controller.btnTouchpad ? "#4f8ff7" : "#262c3b"

                        Text {
                            anchors.centerIn: parent
                            visible: !controller.touch0Active && !controller.touch1Active
                            text: controller.btnTouchpad ? "TOUCHPAD CLICK" : "Touchpad Surface Inactive"
                            font.pixelSize: 11
                            color: controller.btnTouchpad ? "#4f8ff7" : "#6b7280"
                        }

                        Rectangle {
                            visible: controller.touch0Active
                            width: 14; height: 14; radius: 7
                            color: "#4f8ff7"
                            border.color: "#f3f4f6"; border.width: 1.5
                            x: (parent.width - 14) * controller.touch0X
                            y: (parent.height - 14) * controller.touch0Y
                        }

                        Rectangle {
                            visible: controller.touch1Active
                            width: 14; height: 14; radius: 7
                            color: "#34c77b"
                            border.color: "#f3f4f6"; border.width: 1.5
                            x: (parent.width - 14) * controller.touch1X
                            y: (parent.height - 14) * controller.touch1Y
                        }
                    }
                }
            }

            /* Right: Action Buttons */
            GlassCard {
                Layout.preferredWidth: Math.min(220, Math.max(170, root.width * 0.24))
                Layout.minimumWidth: 165
                Layout.fillHeight: true

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 8

                    Text { text: "ACTION CLUSTER"; font.bold: true; font.pixelSize: 10; color: "#9ca3af" }

                    Item {
                        Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                        width: 120
                        height: 120

                        Rectangle {
                            x: 44; y: 4; width: 34; height: 34; radius: 17
                            color: controller.btnTriangle ? "#1f5137" : "#1a1e28"
                            border.color: controller.btnTriangle ? "#34c77b" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "▲"; color: controller.btnTriangle ? "#f3f4f6" : "#34c77b"; font.bold: true; font.pixelSize: 13 }
                        }

                        Rectangle {
                            x: 6; y: 42; width: 34; height: 34; radius: 17
                            color: controller.btnSquare ? "#4a223a" : "#1a1e28"
                            border.color: controller.btnSquare ? "#d16da8" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "■"; color: controller.btnSquare ? "#f3f4f6" : "#d16da8"; font.bold: true; font.pixelSize: 13 }
                        }

                        Rectangle {
                            x: 82; y: 42; width: 34; height: 34; radius: 17
                            color: controller.btnCircle ? "#572224" : "#1a1e28"
                            border.color: controller.btnCircle ? "#e5534b" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "●"; color: controller.btnCircle ? "#f3f4f6" : "#e5534b"; font.bold: true; font.pixelSize: 13 }
                        }

                        Rectangle {
                            x: 44; y: 80; width: 34; height: 34; radius: 17
                            color: controller.btnCross ? "#1d3861" : "#1a1e28"
                            border.color: controller.btnCross ? "#4f8ff7" : "#262c3b"
                            Text { anchors.centerIn: parent; text: "✕"; color: controller.btnCross ? "#f3f4f6" : "#4f8ff7"; font.bold: true; font.pixelSize: 13 }
                        }
                    }
                }
            }
        }
    }
}
