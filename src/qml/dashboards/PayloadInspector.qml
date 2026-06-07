import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

Item {
    id: payloadInspector

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        Label {
            text: "Payload Inspector"
            font.pixelSize: 24
            font.bold: true
            color: "white"
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 16

            // Left panel - Request payload
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 8
                color: "#1e2a3a"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 12

                    RowLayout {
                        Label {
                            text: "Request Payload"
                            font.pixelSize: 16
                            font.bold: true
                            color: "#4caf50"
                        }
                        Item { Layout.fillWidth: true }
                        Label {
                            text: "Layer: API Layer"
                            font.pixelSize: 11
                            color: "#888"
                        }
                    }

                    ScrollView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true

                        TextArea {
                            id: requestPayloadArea
                            readOnly: true
                            font.family: "monospace"
                            font.pixelSize: 12
                            color: "#e0e0e0"
                            wrapMode: TextArea.Wrap
                            text: '{\n  "vehicleId": "VIN123456789",\n  "command": "setClusterSpeed",\n  "params": {\n    "speed": 120,\n    "unit": "kmh"\n  },\n  "timestamp": "2026-06-07T10:30:00Z"\n}'
                        }
                    }
                }
            }

            // Middle - Diff view
            Rectangle {
                Layout.preferredWidth: 300
                Layout.fillHeight: true
                radius: 8
                color: "#0d1b2a"
                border.color: "#333"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 8

                    Label {
                        text: "Payload Diff"
                        font.pixelSize: 16
                        font.bold: true
                        color: "#ff9800"
                        Layout.alignment: Qt.AlignHCenter
                    }

                    Button {
                        text: "Compare Payloads"
                        Layout.fillWidth: true
                        Material.background: "#1a237e"
                        onClicked: {
                            // Call payload diff engine
                            var diffs = payloadDiff.comparePayloads(
                                JSON.parse(requestPayloadArea.text),
                                JSON.parse(responsePayloadArea.text))
                            diffResult.text = JSON.stringify(diffs, null, 2)
                        }
                    }

                    ScrollView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true

                        TextArea {
                            id: diffResult
                            readOnly: true
                            font.family: "monospace"
                            font.pixelSize: 11
                            color: "#ffcc80"
                            wrapMode: TextArea.Wrap
                            text: "Click Compare to see differences"
                        }
                    }
                }
            }

            // Right panel - Response payload
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 8
                color: "#1e2a3a"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 12

                    RowLayout {
                        Label {
                            text: "Response Payload"
                            font.pixelSize: 16
                            font.bold: true
                            color: "#2196f3"
                        }
                        Item { Layout.fillWidth: true }
                        Label {
                            text: "Layer: Instrument Cluster"
                            font.pixelSize: 11
                            color: "#888"
                        }
                    }

                    ScrollView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true

                        TextArea {
                            id: responsePayloadArea
                            readOnly: true
                            font.family: "monospace"
                            font.pixelSize: 12
                            color: "#e0e0e0"
                            wrapMode: TextArea.Wrap
                            text: '{\n  "vehicleId": "VIN123456789",\n  "command": "setClusterSpeed",\n  "result": "acknowledged",\n  "params": {\n    "speed": 120,\n    "unit": "kmh",\n    "displayUpdated": true\n  },\n  "latencyMs": 42\n}'
                        }
                    }
                }
            }
        }
    }
}
