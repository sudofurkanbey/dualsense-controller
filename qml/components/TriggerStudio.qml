import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    width: 820
    height: 520

    signal triggerApplied(string name, string side)
    signal toastRequested(string title, string message, string type)

    property var i18n
    property bool safeLockEnabled: true
    property int activeSide: 2 // 0 = Left, 1 = Right, 2 = Both
    property int selectedMode: 1 // 0=Off, 1=Resistance, 2=Weapon, 3=MachineGun, 4=Bow, 5=Galloping

    // Sliders
    property int startPos: 2
    property int endPos: 7
    property int strength: 6
    property int frequency: 8

    RowLayout {
        anchors.fill: parent
        spacing: 16

        /* Left Side: Preset Modes Selection */
        GlassCard {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 46
            Layout.minimumWidth: 0

            ColumnLayout {
                anchors.fill: parent
                spacing: 12

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    Text {
                        Layout.fillWidth: true
                        text: root.i18n.t("tsTitle")
                        font.pixelSize: 16
                        font.bold: true
                        color: "#f3f4f6"
                        elide: Text.ElideRight
                    }
                    Text {
                        Layout.fillWidth: true
                        text: root.i18n.t("tsSubtitle")
                        font.pixelSize: 11
                        color: "#9ca3af"
                        wrapMode: Text.WordWrap
                    }
                }

                // Side selector: Left / Both / Right
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    Repeater {
                        model: [
                            { name: root.i18n.t("tsSideLeft"), val: 0 },
                            { name: root.i18n.t("tsSideBoth"), val: 2 },
                            { name: root.i18n.t("tsSideRight"), val: 1 }
                        ]

                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredWidth: 1
                            height: 32
                            radius: 7
                            color: (root.activeSide === modelData.val) ? "#f3f4f6" : (sideArea.containsMouse ? "#232938" : "#1a1e28")
                            border.color: (root.activeSide === modelData.val) ? "#f3f4f6" : "#262c3b"

                            Behavior on color { ColorAnimation { duration: 120 } }

                            Text {
                                anchors.centerIn: parent
                                text: modelData.name
                                font.pixelSize: 11
                                font.bold: true
                                color: (root.activeSide === modelData.val) ? "#090a0d" : "#d1d5db"
                            }

                            MouseArea {
                                id: sideArea
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: root.activeSide = modelData.val
                            }
                        }
                    }
                }

                // Modes list
                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 6

                    Repeater {
                        model: [
                            { id: 0, title: root.i18n.t("tsMode0Title"), desc: root.i18n.t("tsMode0Desc") },
                            { id: 1, title: root.i18n.t("tsMode1Title"), desc: root.i18n.t("tsMode1Desc") },
                            { id: 2, title: root.i18n.t("tsMode2Title"), desc: root.i18n.t("tsMode2Desc") },
                            { id: 3, title: root.i18n.t("tsMode3Title"), desc: root.i18n.t("tsMode3Desc") },
                            { id: 4, title: root.i18n.t("tsMode4Title"), desc: root.i18n.t("tsMode4Desc") },
                            { id: 5, title: root.i18n.t("tsMode5Title"), desc: root.i18n.t("tsMode5Desc") }
                        ]

                        Rectangle {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            Layout.minimumHeight: 42
                            radius: 9
                            color: (root.selectedMode === modelData.id) ? "#19202e" : (modeMouse.containsMouse ? "#161a23" : "#0e1015")
                            border.color: (root.selectedMode === modelData.id) ? "#4f8ff7" : "#202531"

                            Behavior on color { ColorAnimation { duration: 120 } }
                            Behavior on border.color { ColorAnimation { duration: 120 } }

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 12
                                anchors.rightMargin: 12
                                spacing: 10

                                Rectangle {
                                    width: 7; height: 7; radius: 4
                                    Layout.alignment: Qt.AlignVCenter
                                    color: (root.selectedMode === modelData.id) ? "#4f8ff7" : "#343d52"
                                }

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    Layout.minimumWidth: 0
                                    Layout.alignment: Qt.AlignVCenter
                                    spacing: 1
                                    Text {
                                        Layout.fillWidth: true
                                        text: modelData.title
                                        font.pixelSize: 12
                                        font.bold: true
                                        color: (root.selectedMode === modelData.id) ? "#f3f4f6" : "#d1d5db"
                                        elide: Text.ElideRight
                                    }
                                    Text {
                                        Layout.fillWidth: true
                                        text: modelData.desc
                                        font.pixelSize: 10
                                        color: "#9ca3af"
                                        elide: Text.ElideRight
                                    }
                                }
                            }

                            MouseArea {
                                id: modeMouse
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: {
                                    root.selectedMode = modelData.id;
                                }
                            }
                        }
                    }
                }
            }
        }

        /* Right Side: Fine-Tuning & Apply Controls */
        GlassCard {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 54
            Layout.minimumWidth: 0

            ColumnLayout {
                anchors.fill: parent
                spacing: 14

                Text {
                    Layout.fillWidth: true
                    text: root.i18n.t("tsFineTune")
                    font.pixelSize: 16
                    font.bold: true
                    color: "#f3f4f6"
                }

                /* Strength / Stiffness Slider with Safe Zone Lock */
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 6
                    visible: root.selectedMode !== 0

                    RowLayout {
                        Layout.fillWidth: true
                        Text {
                            Layout.fillWidth: true
                            text: root.i18n.t("tsStrengthLabel")
                            color: "#d1d5db"
                            font.pixelSize: 12
                            elide: Text.ElideRight
                        }
                        Text {
                            text: root.strength + " / " + (root.safeLockEnabled ? "6" : "8") + (root.strength >= 7 ? root.i18n.t("tsOverload") : (root.safeLockEnabled ? root.i18n.t("tsProtected") : root.i18n.t("tsSafe")))
                            color: (root.strength >= 7) ? "#e59a32" : (root.safeLockEnabled ? "#34c77b" : "#4f8ff7")
                            font.bold: true
                            font.pixelSize: 12
                        }
                    }

                    StudioSlider {
                        Layout.fillWidth: true
                        from: 1
                        to: root.safeLockEnabled ? 6 : 8
                        stepSize: 1
                        value: root.strength
                        accentColor: (root.strength >= 7) ? "#e59a32" : (root.safeLockEnabled ? "#34c77b" : "#4f8ff7")
                        onMoved: root.strength = Math.round(value)
                    }

                    /* Motor Protection Health & Safe Zone Lock Toggle */
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: lockLayout.implicitHeight + 18
                        radius: 10
                        color: root.safeLockEnabled ? "#0e2419" : (root.strength >= 7 ? "#261b0c" : "#1a1e28")
                        border.color: root.safeLockEnabled ? "#1f5137" : (root.strength >= 7 ? "#593e16" : "#2a3142")
                        border.width: 1

                        Behavior on color { ColorAnimation { duration: 150 } }
                        Behavior on border.color { ColorAnimation { duration: 150 } }

                        RowLayout {
                            id: lockLayout
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 10

                            Rectangle {
                                width: 26; height: 26; radius: 7
                                Layout.alignment: Qt.AlignVCenter
                                color: root.safeLockEnabled ? "#143525" : (root.strength >= 7 ? "#3a2912" : "#222734")
                                Text {
                                    anchors.centerIn: parent
                                    text: root.safeLockEnabled ? "✓" : "!"
                                    font.bold: true
                                    font.pixelSize: 12
                                    color: root.safeLockEnabled ? "#34c77b" : (root.strength >= 7 ? "#e59a32" : "#9ca3af")
                                }
                            }

                            ColumnLayout {
                                Layout.fillWidth: true
                                Layout.minimumWidth: 0
                                Layout.alignment: Qt.AlignVCenter
                                spacing: 2

                                Text {
                                    Layout.fillWidth: true
                                    text: root.safeLockEnabled
                                          ? root.i18n.t("tsLockActiveTitle")
                                          : (root.strength >= 7 ? root.i18n.t("tsHighTorqueTitle") : root.i18n.t("tsLockOpenTitle"))
                                    font.pixelSize: 11
                                    font.bold: true
                                    color: root.safeLockEnabled ? "#34c77b" : (root.strength >= 7 ? "#e59a32" : "#d1d5db")
                                    elide: Text.ElideRight
                                }

                                Text {
                                    Layout.fillWidth: true
                                    text: root.safeLockEnabled
                                          ? root.i18n.t("tsLockActiveDesc")
                                          : (root.strength >= 7 ? root.i18n.t("tsHighTorqueDesc") : root.i18n.t("tsLockOpenDesc"))
                                    font.pixelSize: 10
                                    color: "#9ca3af"
                                    wrapMode: Text.WordWrap
                                }
                            }

                            // Lock / Unlock Toggle Button
                            Rectangle {
                                Layout.preferredWidth: lockLabel.implicitWidth + 20
                                height: 28
                                radius: 6
                                Layout.alignment: Qt.AlignVCenter
                                color: lockBtnArea.containsMouse ? (root.safeLockEnabled ? "#143525" : "#232938") : "#13161d"
                                border.color: root.safeLockEnabled ? "#1f5137" : "#4f8ff7"

                                Behavior on color { ColorAnimation { duration: 120 } }

                                Text {
                                    id: lockLabel
                                    anchors.centerIn: parent
                                    text: root.safeLockEnabled ? root.i18n.t("tsUnlockBtn") : root.i18n.t("tsLockBtn")
                                    font.pixelSize: 10
                                    font.bold: true
                                    color: root.safeLockEnabled ? "#34c77b" : "#4f8ff7"
                                }

                                MouseArea {
                                    id: lockBtnArea
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: {
                                        if (root.safeLockEnabled) {
                                            root.safeLockEnabled = false;
                                            root.toastRequested(root.i18n.t("tsToastUnlockTitle"), root.i18n.t("tsToastUnlockMsg"), "warning");
                                        } else {
                                            root.safeLockEnabled = true;
                                            if (root.strength > 6) {
                                                root.strength = 6;
                                            }
                                            root.toastRequested(root.i18n.t("tsToastLockTitle"), root.i18n.t("tsToastLockMsg"), "success");
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                /* Start Position Slider (0-8) */
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    visible: root.selectedMode !== 0
                    RowLayout {
                        Layout.fillWidth: true
                        Text { Layout.fillWidth: true; text: root.i18n.t("tsStartDepth"); color: "#d1d5db"; font.pixelSize: 12; elide: Text.ElideRight }
                        Text { text: root.startPos + " / 8"; color: "#4f8ff7"; font.bold: true; font.pixelSize: 12 }
                    }
                    StudioSlider {
                        Layout.fillWidth: true
                        from: 0; to: 8; stepSize: 1
                        value: root.startPos
                        onMoved: root.startPos = Math.round(value)
                    }
                }

                /* End Position Slider (1-9) */
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    visible: root.selectedMode === 2 || root.selectedMode === 4
                    RowLayout {
                        Layout.fillWidth: true
                        Text { Layout.fillWidth: true; text: root.i18n.t("tsEndDepth"); color: "#d1d5db"; font.pixelSize: 12; elide: Text.ElideRight }
                        Text { text: root.endPos + " / 9"; color: "#4f8ff7"; font.bold: true; font.pixelSize: 12 }
                    }
                    StudioSlider {
                        Layout.fillWidth: true
                        from: 1; to: 9; stepSize: 1
                        value: root.endPos
                        onMoved: root.endPos = Math.round(value)
                    }
                }

                /* Frequency Slider (1-15) */
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    visible: root.selectedMode === 3 || root.selectedMode === 5
                    RowLayout {
                        Layout.fillWidth: true
                        Text { Layout.fillWidth: true; text: root.i18n.t("tsFreqLabel"); color: "#d1d5db"; font.pixelSize: 12; elide: Text.ElideRight }
                        Text { text: root.frequency + " Hz"; color: "#4f8ff7"; font.bold: true; font.pixelSize: 12 }
                    }
                    StudioSlider {
                        Layout.fillWidth: true
                        from: 1; to: 15; stepSize: 1
                        value: root.frequency
                        onMoved: root.frequency = Math.round(value)
                    }
                }

                Item { Layout.fillHeight: true }

                /* Action Buttons Row */
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 10

                    // Reset / Turn Off
                    Rectangle {
                        Layout.preferredWidth: 120
                        height: 44
                        radius: 8
                        color: offBtnArea.containsMouse ? "#232938" : "#1a1e28"
                        border.color: "#2a3142"
                        scale: offBtnArea.pressed ? 0.98 : 1.0

                        Behavior on color { ColorAnimation { duration: 120 } }
                        Behavior on scale { NumberAnimation { duration: 90 } }

                        Text {
                            anchors.centerIn: parent
                            text: root.i18n.t("tsDisableBtn")
                            font.bold: true
                            font.pixelSize: 12
                            color: "#9ca3af"
                        }

                        MouseArea {
                            id: offBtnArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                controller.setTriggerOff(root.activeSide);
                                root.triggerApplied(root.i18n.t("tsMode0Title"), getSideName());
                            }
                        }
                    }

                    // Apply & Test Button (Crisp Alabaster CTA)
                    Rectangle {
                        Layout.fillWidth: true
                        height: 44
                        radius: 8
                        color: applyBtnArea.containsMouse ? "#ffffff" : "#f3f4f6"
                        scale: applyBtnArea.pressed ? 0.985 : 1.0

                        Behavior on color { ColorAnimation { duration: 120 } }
                        Behavior on scale { NumberAnimation { duration: 90 } }

                        Text {
                            anchors.centerIn: parent
                            text: root.i18n.t("tsApplyBtn")
                            font.pixelSize: 12
                            font.bold: true
                            color: "#090a0d"
                        }

                        MouseArea {
                            id: applyBtnArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                applyTrigger();
                                root.triggerApplied(getModeName(), getSideName());
                            }
                        }
                    }
                }
            }
        }
    }

    function getModeName() {
        if (selectedMode === 0) return root.i18n.t("tsMode0Title");
        if (selectedMode === 1) return root.i18n.t("tsMode1Title");
        if (selectedMode === 2) return root.i18n.t("tsMode2Title");
        if (selectedMode === 3) return root.i18n.t("tsMode3Title");
        if (selectedMode === 4) return root.i18n.t("tsMode4Title");
        return root.i18n.t("tsMode5Title");
    }

    function getSideName() {
        if (activeSide === 0) return root.i18n.t("tsSideLeft");
        if (activeSide === 1) return root.i18n.t("tsSideRight");
        return root.i18n.t("tsSideBoth");
    }

    function applyTrigger() {
        if (selectedMode === 0) {
            controller.setTriggerOff(activeSide);
        } else if (selectedMode === 1) {
            controller.setTriggerFeedback(activeSide, startPos, strength);
        } else if (selectedMode === 2) {
            controller.setTriggerWeapon(activeSide, startPos, endPos, strength);
        } else if (selectedMode === 3) {
            controller.setTriggerVibration(activeSide, startPos, strength, frequency);
        } else if (selectedMode === 4) {
            controller.setTriggerBow(activeSide, startPos, endPos, strength, 8);
        } else if (selectedMode === 5) {
            controller.setTriggerMachine(activeSide, startPos, endPos, strength, frequency);
        }
    }
}
