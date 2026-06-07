import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

Item {
    id: apiHealth

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        Label {
            text: "API Health Dashboard"
            font.pixelSize: 24
            font.bold: true
            color: "white"
        }

        // Layer health grid
        GridLayout {
            Layout.fillWidth: true
            columns: 4
            rowSpacing: 12
            columnSpacing: 12

            Repeater {
                model: [
                    { name: "Mobile App", status: "healthy", uptime: "99.9%" },
                    { name: "API Layer", status: "healthy", uptime: "99.7%" },
                    { name: "Middleware", status: "degraded", uptime: "98.2%" },
                    { name: "Vehicle HAL", status: "healthy", uptime: "99.5%" },
                    { name: "SOME/IP", status: "healthy", uptime: "99.8%" },
                    { name: "Gateway ECU", status: "healthy", uptime: "99.6%" },
                    { name: "CAN/CAN FD", status: "down", uptime: "95.1%" },
                    { name: "Instrument Cluster", status: "healthy", uptime: "99.9%" }
                ]

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 120
                    radius: 12
                    color: "#1e2a3a"
                    border.color: {
                        switch(modelData.status) {
                            case "healthy": return "#4caf50"
                            case "degraded": return "#ff9800"
                            case "down": return "#f44336"
                            default: return "#666"
                        }
                    }
                    border.width: 2

                    ColumnLayout {
                        anchors.centerIn: parent
                        spacing: 8

                        Rectangle {
                            width: 12; height: 12; radius: 6
                            color: parent.parent.border.color
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Label {
                            text: modelData.name
                            font.pixelSize: 14
                            font.bold: true
                            color: "white"
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Label {
                            text: modelData.uptime + " uptime"
                            font.pixelSize: 12
                            color: "#999"
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Label {
                            text: modelData.status.toUpperCase()
                            font.pixelSize: 11
                            color: parent.parent.border.color
                            Layout.alignment: Qt.AlignHCenter
                        }
                    }
                }
            }
        }

        // Metrics table
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 8
            color: "#1e2a3a"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 8

                Label {
                    text: "Layer Performance Metrics"
                    font.pixelSize: 16
                    font.bold: true
                    color: "white"
                }

                // Table header
                RowLayout {
                    Layout.fillWidth: true
                    Repeater {
                        model: ["Layer", "Requests", "Success Rate", "Avg Latency", "P99 Latency", "Errors"]
                        Label {
                            Layout.fillWidth: true
                            text: modelData
                            font.pixelSize: 11
                            font.bold: true
                            color: "#90caf9"
                        }
                    }
                }

                Rectangle { Layout.fillWidth: true; height: 1; color: "#333" }

                ListView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: dashboardController.layerLatencies

                    delegate: RowLayout {
                        width: parent ? parent.width : 0
                        height: 36

                        Label { Layout.fillWidth: true; text: modelData.layer || ""; color: "white"; font.pixelSize: 12 }
                        Label { Layout.fillWidth: true; text: (modelData.sampleCount || 0).toString(); color: "#ccc"; font.pixelSize: 12 }
                        Label { Layout.fillWidth: true; text: "99.2%"; color: "#4caf50"; font.pixelSize: 12 }
                        Label { Layout.fillWidth: true; text: (modelData.avgLatencyMs || 0) + "ms"; color: "#ccc"; font.pixelSize: 12 }
                        Label { Layout.fillWidth: true; text: (modelData.p99LatencyMs || 0) + "ms"; color: modelData.p99LatencyMs > 500 ? "#f44336" : "#ccc"; font.pixelSize: 12 }
                        Label { Layout.fillWidth: true; text: "0"; color: "#ccc"; font.pixelSize: 12 }
                    }
                }
            }
        }
    }
}
