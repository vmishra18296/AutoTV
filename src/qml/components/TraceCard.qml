import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

Rectangle {
    id: traceCard
    property var traceData: ({})
    property bool selected: false

    width: parent ? parent.width : 300
    height: 72
    radius: 8
    color: selected ? "#2a3a5a" : (mouseArea.containsMouse ? "#2a3a4a" : "#1e2a3a")
    border.color: selected ? "#2196f3" : "transparent"

    signal clicked()

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        onClicked: traceCard.clicked()
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 12

        Rectangle {
            width: 8; height: 8; radius: 4
            color: {
                var status = traceData.status || ""
                switch(status) {
                    case "success": return "#4caf50"
                    case "failure": return "#f44336"
                    case "timeout": return "#ff9800"
                    case "crash": return "#9c27b0"
                    default: return "#666"
                }
            }
        }

        ColumnLayout {
            spacing: 4
            Layout.fillWidth: true
            Label {
                text: traceData.transactionName || "Unknown"
                font.pixelSize: 14
                font.bold: true
                color: "white"
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            Label {
                text: traceData.traceId || ""
                font.pixelSize: 10
                font.family: "monospace"
                color: "#888"
            }
        }

        Label {
            text: (traceData.totalLatencyMs || 0) + "ms"
            font.pixelSize: 14
            color: (traceData.totalLatencyMs || 0) > 1000 ? "#f44336" : "#4caf50"
        }
    }
}
