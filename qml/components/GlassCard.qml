import QtQuick
import QtQuick.Controls

Item {
    id: root

    property alias radius: bg.radius
    property color backgroundColor: "#13161d"
    property color borderColor: "#202531"
    property color hoverBorderColor: "#343d52"
    property bool hoverEnabled: true
    property int padding: 18

    default property alias content: contentLayout.children

    Rectangle {
        id: bg
        anchors.fill: parent
        radius: 14
        clip: true
        color: root.backgroundColor
        border.color: mouseArea.containsMouse && root.hoverEnabled ? root.hoverBorderColor : root.borderColor
        border.width: 1

        Behavior on border.color {
            ColorAnimation { duration: 200; easing.type: Easing.OutQuad }
        }

        Item {
            id: contentLayout
            anchors.fill: parent
            anchors.margins: root.padding
        }
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: root.hoverEnabled
        acceptedButtons: Qt.NoButton
    }
}
