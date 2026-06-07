import QtQuick

Rectangle {
    id: latencyBar
    property real value: 0
    property real maxValue: 100
    property string label: ""

    height: 24
    radius: 4
    color: "#1e2a3a"

    Rectangle {
        width: parent.width * Math.min(1, value / maxValue)
        height: parent.height
        radius: 4
        color: value > maxValue * 0.8 ? "#f44336" :
               value > maxValue * 0.5 ? "#ff9800" : "#4caf50"

        Behavior on width { NumberAnimation { duration: 300 } }
    }

    Label {
        anchors.centerIn: parent
        text: label || (value + "ms")
        font.pixelSize: 10
        color: "white"
    }
}
