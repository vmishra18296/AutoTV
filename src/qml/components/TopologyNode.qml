import QtQuick

Item {
    id: node
    property string nodeName: ""
    property string status: "healthy"
    property color nodeColor: "#2196f3"
    property real nodeSize: 80

    width: nodeSize
    height: nodeSize + 30

    Rectangle {
        id: circle
        width: nodeSize; height: nodeSize
        radius: nodeSize / 2
        color: "transparent"
        border.color: nodeColor
        border.width: 3

        Rectangle {
            anchors.centerIn: parent
            width: nodeSize - 20; height: nodeSize - 20
            radius: width / 2
            color: nodeColor
            opacity: 0.2
        }

        Label {
            anchors.centerIn: parent
            text: nodeName
            font.pixelSize: 10
            font.bold: true
            color: "white"
            horizontalAlignment: Text.AlignHCenter
            width: parent.width - 10
            wrapMode: Text.WordWrap
        }

        Rectangle {
            anchors.right: parent.right
            anchors.top: parent.top
            width: 12; height: 12; radius: 6
            color: status === "healthy" ? "#4caf50" :
                   status === "degraded" ? "#ff9800" : "#f44336"
        }
    }
}
