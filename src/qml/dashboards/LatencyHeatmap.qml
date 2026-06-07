import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

Item {
    id: latencyHeatmap

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        RowLayout {
            Label {
                text: "Latency Heatmap"
                font.pixelSize: 24
                font.bold: true
                color: "white"
            }
            Item { Layout.fillWidth: true }
            ComboBox {
                id: timeRange
                model: ["Last 1 Hour", "Last 6 Hours", "Last 24 Hours", "Last 7 Days"]
                Material.background: "#1e2a3a"
            }
            Button {
                text: "Refresh"
                Material.background: "#1a237e"
                onClicked: dashboardController.refresh()
            }
        }

        // Heatmap visualization
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 8
            color: "#1e2a3a"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 12

                // Layer rows
                Repeater {
                    model: [
                        { name: "Mobile App", values: [12, 15, 18, 22, 14, 11, 45, 13, 16, 19, 25, 12] },
                        { name: "API Layer", values: [8, 10, 12, 9, 35, 8, 11, 9, 10, 8, 12, 9] },
                        { name: "Middleware", values: [5, 6, 7, 5, 8, 6, 5, 7, 6, 5, 9, 6] },
                        { name: "Vehicle HAL", values: [3, 4, 3, 5, 4, 3, 4, 3, 4, 3, 5, 4] },
                        { name: "SOME/IP", values: [2, 2, 3, 2, 2, 3, 2, 2, 3, 2, 2, 3] },
                        { name: "Gateway ECU", values: [4, 5, 4, 6, 5, 4, 5, 4, 6, 5, 4, 5] },
                        { name: "CAN/CAN FD", values: [1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 2] },
                        { name: "Instrument Cluster", values: [3, 3, 4, 3, 3, 4, 3, 3, 4, 3, 3, 4] }
                    ]

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 4

                        Label {
                            Layout.preferredWidth: 160
                            text: modelData.name
                            font.pixelSize: 12
                            color: "#ccc"
                            horizontalAlignment: Text.AlignRight
                        }

                        // Heatmap cells
                        Repeater {
                            model: modelData.values

                            Rectangle {
                                Layout.fillWidth: true
                                Layout.preferredHeight: 40
                                radius: 4
                                color: {
                                    var val = modelData
                                    if (val > 30) return "#d32f2f"
                                    if (val > 20) return "#f57c00"
                                    if (val > 10) return "#fbc02d"
                                    if (val > 5) return "#388e3c"
                                    return "#1b5e20"
                                }
                                opacity: 0.8

                                Label {
                                    anchors.centerIn: parent
                                    text: modelData + "ms"
                                    font.pixelSize: 10
                                    color: "white"
                                }

                                ToolTip.visible: hoverArea.containsMouse
                                ToolTip.text: modelData + "ms latency"

                                MouseArea {
                                    id: hoverArea
                                    anchors.fill: parent
                                    hoverEnabled: true
                                }
                            }
                        }
                    }
                }

                // Legend
                RowLayout {
                    Layout.alignment: Qt.AlignHCenter
                    spacing: 16
                    Label { text: "Legend:"; color: "#888"; font.pixelSize: 11 }
                    Repeater {
                        model: [
                            { label: "< 5ms", color: "#1b5e20" },
                            { label: "5-10ms", color: "#388e3c" },
                            { label: "10-20ms", color: "#fbc02d" },
                            { label: "20-30ms", color: "#f57c00" },
                            { label: "> 30ms", color: "#d32f2f" }
                        ]
                        RowLayout {
                            spacing: 4
                            Rectangle { width: 12; height: 12; radius: 2; color: modelData.color }
                            Label { text: modelData.label; font.pixelSize: 10; color: "#ccc" }
                        }
                    }
                }
            }
        }
    }
}
