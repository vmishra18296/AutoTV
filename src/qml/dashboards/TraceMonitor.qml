import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

Item {
    id: traceMonitor

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        // Header with stats
        RowLayout {
            Layout.fillWidth: true
            spacing: 16

            Label {
                text: "Real-time Trace Monitor"
                font.pixelSize: 24
                font.bold: true
                color: "white"
            }

            Item { Layout.fillWidth: true }

            // Stats cards
            Repeater {
                model: [
                    { label: "Active Traces", value: traceController.activeTraceCount, color: "#2196f3" },
                    { label: "Errors", value: traceController.errorCount, color: "#f44336" },
                    { label: "Avg Latency", value: "42ms", color: "#ff9800" }
                ]

                Rectangle {
                    width: 150; height: 60
                    radius: 8
                    color: "#1e2a3a"
                    border.color: modelData.color
                    border.width: 1

                    ColumnLayout {
                        anchors.centerIn: parent
                        Label {
                            text: modelData.value
                            font.pixelSize: 20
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

        // Search/Filter bar
        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            TextField {
                id: searchField
                Layout.fillWidth: true
                placeholderText: "Search traces by ID, transaction name..."
                Material.background: "#1e2a3a"

                onTextChanged: {
                    if (text.length > 2) {
                        traceList.model = traceController.searchTraces(text)
                    } else {
                        traceList.model = traceController.recentTraces
                    }
                }
            }

            ComboBox {
                id: statusFilter
                model: ["All", "success", "failure", "timeout", "crash", "retry"]
                Material.background: "#1e2a3a"
                onCurrentTextChanged: {
                    if (currentText === "All") {
                        traceList.model = traceController.recentTraces
                    } else {
                        traceList.model = traceController.filterByStatus(currentText)
                    }
                }
            }

            Button {
                text: "Export"
                Material.background: "#1a237e"
                onClicked: exportDialog.open()
            }
        }

        // Trace List
        ListView {
            id: traceList
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 4
            model: traceController.recentTraces

            delegate: Rectangle {
                width: traceList.width
                height: 72
                radius: 8
                color: mouseArea.containsMouse ? "#2a3a4a" : "#1e2a3a"

                MouseArea {
                    id: mouseArea
                    anchors.fill: parent
                    hoverEnabled: true
                    onClicked: {
                        traceController.selectedTraceId = modelData.traceId
                        detailPanel.visible = true
                    }
                }

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 16

                    // Status indicator
                    Rectangle {
                        width: 8; height: 8; radius: 4
                        color: {
                            switch(modelData.status) {
                                case "success": return "#4caf50"
                                case "failure": return "#f44336"
                                case "timeout": return "#ff9800"
                                case "crash": return "#9c27b0"
                                case "retry": return "#ffeb3b"
                                default: return "#666"
                            }
                        }
                    }

                    ColumnLayout {
                        spacing: 4
                        Label {
                            text: modelData.transactionName || "Unknown Transaction"
                            font.pixelSize: 14
                            font.bold: true
                            color: "white"
                        }
                        Label {
                            text: modelData.traceId || ""
                            font.pixelSize: 11
                            font.family: "monospace"
                            color: "#888"
                        }
                    }

                    Item { Layout.fillWidth: true }

                    ColumnLayout {
                        spacing: 4
                        Label {
                            text: (modelData.totalLatencyMs || 0) + "ms"
                            font.pixelSize: 14
                            color: modelData.totalLatencyMs > 1000 ? "#f44336" : "#4caf50"
                            Layout.alignment: Qt.AlignRight
                        }
                        Label {
                            text: (modelData.spanCount || 0) + " spans"
                            font.pixelSize: 11
                            color: "#888"
                            Layout.alignment: Qt.AlignRight
                        }
                    }

                    Label {
                        text: modelData.status || "unknown"
                        font.pixelSize: 11
                        padding: 4
                        background: Rectangle {
                            radius: 4
                            color: {
                                switch(modelData.status) {
                                    case "success": return "#1b5e20"
                                    case "failure": return "#b71c1c"
                                    case "timeout": return "#e65100"
                                    default: return "#333"
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // Trace Detail Panel
    Rectangle {
        id: detailPanel
        visible: false
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: 400
        color: "#0d1b2a"
        border.color: "#333"

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 12

            RowLayout {
                Label {
                    text: "Trace Detail"
                    font.pixelSize: 18
                    font.bold: true
                    color: "white"
                }
                Item { Layout.fillWidth: true }
                Button {
                    text: "✕"
                    flat: true
                    onClicked: detailPanel.visible = false
                }
            }

            Label {
                text: "Trace ID: " + traceController.selectedTraceId
                font.pixelSize: 11
                font.family: "monospace"
                color: "#90caf9"
                wrapMode: Text.WrapAnywhere
            }

            Button {
                text: "Analyze Root Cause"
                Material.background: "#b71c1c"
                onClicked: {
                    var result = traceController.analyzeRootCause(traceController.selectedTraceId)
                    rcaResult.text = JSON.stringify(result, null, 2)
                }
            }

            ScrollView {
                Layout.fillWidth: true
                Layout.fillHeight: true

                TextArea {
                    id: rcaResult
                    readOnly: true
                    font.family: "monospace"
                    font.pixelSize: 11
                    color: "#ddd"
                    wrapMode: TextArea.Wrap
                }
            }
        }
    }
}
