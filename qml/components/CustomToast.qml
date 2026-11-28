import QtQuick
import QtQuick.Controls

Item {
    id: root
    width: Math.min(390, parent ? parent.width - 32 : 390)
    height: 70
    visible: opacity > 0.01
    opacity: 0.0
    y: parent.height

    property string title: ""
    property string message: ""
    property string toastType: "info" // "success", "warning", "error", "info"
    property int durationMs: 3800

    function show(tTitle, tMessage, tType) {
        title = tTitle;
        message = tMessage;
        toastType = tType ? tType : "info";
        dismissTimer.stop();
        animIn.start();
        dismissTimer.start();
    }

    function hide() {
        dismissTimer.stop();
        animOut.start();
    }

    Rectangle {
        id: card
        anchors.fill: parent
        radius: 14
        color: "#161a23"
        border.color: {
            if (root.toastType === "success") return "#1f5137";
            if (root.toastType === "warning") return "#593e16";
            if (root.toastType === "error") return "#572224";
            return "#2c4f8a";
        }
        border.width: 1

        Row {
            anchors.fill: parent
            anchors.margins: 14
            spacing: 12

            /* Purpose Icon Badge */
            Rectangle {
                width: 36
                height: 36
                radius: 10
                anchors.verticalCenter: parent.verticalCenter
                color: {
                    if (root.toastType === "success") return "#0e2419";
                    if (root.toastType === "warning") return "#261b0c";
                    if (root.toastType === "error") return "#291314";
                    return "#132036";
                }

                Text {
                    anchors.centerIn: parent
                    text: {
                        if (root.toastType === "success") return "✓";
                        if (root.toastType === "warning") return "!";
                        if (root.toastType === "error") return "×";
                        return "i";
                    }
                    font.pixelSize: 16
                    font.bold: true
                    color: {
                        if (root.toastType === "success") return "#34c77b";
                        if (root.toastType === "warning") return "#e59a32";
                        if (root.toastType === "error") return "#e5534b";
                        return "#4f8ff7";
                    }
                }
            }

            /* Text Content */
            Column {
                anchors.verticalCenter: parent.verticalCenter
                spacing: 2
                width: parent.width - 78

                Text {
                    text: root.title
                    color: "#f3f4f6"
                    font.pixelSize: 13
                    font.bold: true
                    elide: Text.ElideRight
                    width: parent.width
                }

                Text {
                    text: root.message
                    color: "#9ca3af"
                    font.pixelSize: 11
                    elide: Text.ElideRight
                    width: parent.width
                }
            }

            /* Dismiss button */
            MouseArea {
                width: 24
                height: 24
                anchors.verticalCenter: parent.verticalCenter
                cursorShape: Qt.PointingHandCursor
                onClicked: root.hide()

                Text {
                    anchors.centerIn: parent
                    text: "×"
                    color: "#6b7280"
                    font.pixelSize: 18
                }
            }
        }

        /* Subtle animated progress bar */
        Rectangle {
            id: progressBar
            height: 2
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.margins: 8
            radius: 1
            color: {
                if (root.toastType === "success") return "#34c77b";
                if (root.toastType === "warning") return "#e59a32";
                if (root.toastType === "error") return "#e5534b";
                return "#4f8ff7";
            }
            opacity: 0.55

            NumberAnimation on width {
                id: progAnim
                from: card.width - 16
                to: 0
                duration: root.durationMs
                running: false
            }
        }
    }

    Timer {
        id: dismissTimer
        interval: root.durationMs
        onTriggered: root.hide()
    }

    ParallelAnimation {
        id: animIn
        NumberAnimation {
            target: root
            property: "opacity"
            from: 0.0
            to: 1.0
            duration: 220
            easing.type: Easing.OutCubic
        }
        NumberAnimation {
            target: root
            property: "y"
            from: root.parent ? root.parent.height : 600
            to: root.parent ? root.parent.height - root.height - 24 : 500
            duration: 320
            easing.type: Easing.OutBack
            easing.overshoot: 1.05
        }
        ScriptAction {
            script: progAnim.restart()
        }
    }

    ParallelAnimation {
        id: animOut
        NumberAnimation {
            target: root
            property: "opacity"
            to: 0.0
            duration: 220
            easing.type: Easing.InCubic
        }
        NumberAnimation {
            target: root
            property: "y"
            to: root.parent ? root.parent.height : 600
            duration: 220
            easing.type: Easing.InCubic
        }
    }
}
