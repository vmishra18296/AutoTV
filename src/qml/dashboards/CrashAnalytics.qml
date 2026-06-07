import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

Item {
    id: crashAnalytics

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        Label {
            text: "Crash Analytics"
            font.pixelSize: 24
            font.bold: true
            color: "white"
        }

        // Summary cards
        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Repeater {
                model: [
                    { label: "Total Crashes", value: "23", color: "#f44336" },
                    { label: "Unique Issues", value: "8", color: "#ff9800" },
                    { label: "Resolved", value: "15", color: "#4caf50" },
                    { label: "Unresolved", value: "8", color: "#9c27b0" },
                    { label: "Most Affected", value: "Gateway ECU", color: "#2196f3" }
                ]

                Rectangle {
                    Layout.fillWidth: true
                    height: 80
                    radius: 8
                    color: "#1e2a3a"

                    ColumnLayout {
                        anchors.centerIn: parent
                        spacing: 4
                        Label {
                            text: modelData.value
                            font.pixelSize: 22
                            font.bold: true
                            color: modelData.color
                            Layout.alignment: Qt.AlignHCenter
                        }
                        Label {
                            text: modelData.label
                            font.pixelSize: 11
                            color: "#999"
                            Layout.alignment: Qt.AlignHCenter
                        }
                    }
                }
            }
        }

        // Crash list
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 8
            color: "#1e2a3a"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 8

                RowLayout {
                    Label {
                        text: "Recent Crashes"
                        font.pixelSize: 16
                        font.bold: true
                        color: "white"
                    }
                    Item { Layout.fillWidth: true }
                    ComboBox {
                        model: ["All Layers", "Mobile App", "API Layer", "Middleware",
                                "Vehicle HAL", "SOME/IP", "Gateway ECU", "CAN/CAN FD",
                                "Instrument Cluster"]
                        Material.background: "#0d1b2a"
                    }
                }

                ListView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    spacing: 8
                    model: healthController.crashes

                    delegate: Rectangle {
                        width: parent ? parent.width : 0
                        height: 80
                        radius: 8
                        color: "#0d1b2a"
                        border.color: modelData.isResolved ? "#333" : "#f44336"

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 12
                            spacing: 12

                            Rectangle {
                                width: 4; height: 56
                                radius: 2
                                color: modelData.isResolved ? "#4caf50" : "#f44336"
                            }

                            ColumnLayout {
                                spacing: 4
                                Layout.fillWidth: true

                                Label {
                                    text: modelData.errorMessage || "Unknown error"
                                    font.pixelSize: 13
                                    font.bold: true
                                    color: "white"
                                    elide: Text.ElideRight
                                    Layout.fillWidth: true
                                }

                                RowLayout {
                                    spacing: 16
                                    Label {
                                        text: "Layer: " + (modelData.layer || "Unknown")
                                        font.pixelSize: 11
                                        color: "#90caf9"
                                    }
                                    Label {
                                        text: "Service: " + (modelData.serviceName || "")
                                        font.pixelSize: 11
                                        color: "#888"
                                    }
                                    Label {
                                        text: "Occurrences: " + (modelData.occurrenceCount || 1)
                                        font.pixelSize: 11
                                        color: "#ff9800"
                                    }
                                }
                            }

                            Button {
                                text: modelData.isResolved ? "Resolved" : "Resolve"
                                enabled: !modelData.isResolved
                                Material.background: modelData.isResolved ? "#333" : "#4caf50"
                                font.pixelSize: 11
                                onClicked: healthController.resolveCrash(modelData.crashId)
                            }
                        }
                    }
                }
            }
        }
    }
}
