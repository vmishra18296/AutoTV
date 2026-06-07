import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

Item {
    id: topologyMap

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        Label {
            text: "Service Topology Map"
            font.pixelSize: 24
            font.bold: true
            color: "white"
        }

        // Topology visualization - horizontal flow
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 8
            color: "#0d1b2a"

            // Flow diagram of layers
            Row {
                anchors.centerIn: parent
                spacing: 0

                Repeater {
                    model: [
                        { name: "Mobile\nApp", color: "#2196f3", status: "healthy" },
                        { name: "API\nLayer", color: "#4caf50", status: "healthy" },
                        { name: "Middle-\nware", color: "#ff9800", status: "degraded" },
                        { name: "Vehicle\nHAL", color: "#9c27b0", status: "healthy" },
                        { name: "SOME/IP", color: "#00bcd4", status: "healthy" },
                        { name: "Gateway\nECU", color: "#f44336", status: "healthy" },
                        { name: "CAN/\nCAN FD", color: "#ffeb3b", status: "healthy" },
                        { name: "Instrument\nCluster", color: "#e91e63", status: "healthy" }
                    ]

                    Row {
                        spacing: 0

                        // Node
                        Column {
                            spacing: 8
                            anchors.verticalCenter: parent.verticalCenter

                            Rectangle {
                                width: 100
                                height: 100
                                radius: 50
                                color: "transparent"
                                border.color: modelData.color
                                border.width: 3
                                anchors.horizontalCenter: parent.horizontalCenter

                                Rectangle {
                                    anchors.centerIn: parent
                                    width: 80; height: 80; radius: 40
                                    color: modelData.color
                                    opacity: 0.2
                                }

                                Label {
                                    anchors.centerIn: parent
                                    text: modelData.name
                                    font.pixelSize: 11
                                    font.bold: true
                                    color: "white"
                                    horizontalAlignment: Text.AlignHCenter
                                }

                                // Status dot
                                Rectangle {
                                    anchors.right: parent.right
                                    anchors.top: parent.top
                                    width: 14; height: 14; radius: 7
                                    color: modelData.status === "healthy" ? "#4caf50" :
                                           modelData.status === "degraded" ? "#ff9800" : "#f44336"
                                    border.color: "#0d1b2a"
                                    border.width: 2
                                }
                            }

                            // Metrics below node
                            Column {
                                anchors.horizontalCenter: parent.horizontalCenter
                                spacing: 2
                                Label {
                                    text: "~" + (Math.floor(Math.random() * 50) + 5) + "ms"
                                    font.pixelSize: 10
                                    color: "#888"
                                    anchors.horizontalCenter: parent.horizontalCenter
                                }
                                Label {
                                    text: (Math.floor(Math.random() * 100) + 900) + " req/s"
                                    font.pixelSize: 10
                                    color: "#666"
                                    anchors.horizontalCenter: parent.horizontalCenter
                                }
                            }
                        }

                        // Connector arrow (except last)
                        Rectangle {
                            visible: index < 7
                            width: 60
                            height: 3
                            color: "#444"
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.verticalCenterOffset: -20

                            // Arrow head
                            Canvas {
                                anchors.right: parent.right
                                anchors.verticalCenter: parent.verticalCenter
                                width: 10; height: 10
                                onPaint: {
                                    var ctx = getContext("2d")
                                    ctx.fillStyle = "#444"
                                    ctx.beginPath()
                                    ctx.moveTo(0, 0)
                                    ctx.lineTo(10, 5)
                                    ctx.lineTo(0, 10)
                                    ctx.fill()
                                }
                            }
                        }
                    }
                }
            }

            // Data flow label
            Label {
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 20
                anchors.horizontalCenter: parent.horizontalCenter
                text: "IVI → Cluster Data Flow (End-to-End)"
                font.pixelSize: 14
                color: "#666"
            }
        }
    }
}
