import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

Item {
    id: replayViewer

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        RowLayout {
            Label {
                text: "Replay Session Viewer"
                font.pixelSize: 24
                font.bold: true
                color: "white"
            }
            Item { Layout.fillWidth: true }

            TextField {
                id: traceIdInput
                placeholderText: "Enter Trace ID to replay..."
                Layout.preferredWidth: 350
                Material.background: "#1e2a3a"
            }

            Button {
                text: "Load"
                Material.background: "#1a237e"
                onClicked: replayController.loadTrace(traceIdInput.text)
            }
        }

        // Playback controls
        Rectangle {
            Layout.fillWidth: true
            height: 60
            radius: 8
            color: "#1e2a3a"

            RowLayout {
                anchors.fill: parent
                anchors.margins: 12
                spacing: 16

                Button {
                    text: "⏮"
                    font.pixelSize: 18
                    flat: true
                    onClicked: replayController.stop()
                }

                Button {
                    text: "⏪"
                    font.pixelSize: 18
                    flat: true
                    onClicked: replayController.stepBackward()
                }

                Button {
                    text: replayController.isPlaying ? "⏸" : "▶"
                    font.pixelSize: 24
                    flat: true
                    onClicked: {
                        if (replayController.isPlaying) {
                            replayController.pause()
                        } else {
                            replayController.play()
                        }
                    }
                }

                Button {
                    text: "⏩"
                    font.pixelSize: 18
                    flat: true
                    onClicked: replayController.stepForward()
                }

                // Progress slider
                Slider {
                    Layout.fillWidth: true
                    from: 0
                    to: replayController.totalSpans > 0 ? replayController.totalSpans - 1 : 0
                    value: replayController.currentIndex
                    stepSize: 1
                    onMoved: replayController.seekTo(value)

                    Material.accent: "#2196f3"
                }

                Label {
                    text: (replayController.currentIndex + 1) + " / " + replayController.totalSpans
                    font.pixelSize: 12
                    color: "#ccc"
                }

                // Speed control
                Label { text: "Speed:"; color: "#888"; font.pixelSize: 12 }
                ComboBox {
                    model: ["0.5x", "1x", "2x", "5x", "10x"]
                    currentIndex: 1
                    Material.background: "#0d1b2a"
                    onCurrentTextChanged: {
                        var speed = parseFloat(currentText)
                        replayController.speed = speed
                    }
                }
            }
        }

        // Timeline and span detail
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 16

            // Span timeline
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 8
                color: "#1e2a3a"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 8

                    Label {
                        text: "Span Timeline"
                        font.pixelSize: 16
                        font.bold: true
                        color: "white"
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        model: replayController.getTimeline()
                        spacing: 4

                        delegate: Rectangle {
                            width: parent ? parent.width : 0
                            height: 48
                            radius: 4
                            color: index === replayController.currentIndex ? "#1a237e" : "#0d1b2a"
                            border.color: index === replayController.currentIndex ? "#2196f3" : "transparent"

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 8
                                spacing: 8

                                Rectangle {
                                    width: 6; height: 32; radius: 3
                                    color: {
                                        if (!modelData) return "#666"
                                        switch(modelData.status) {
                                            case "success": return "#4caf50"
                                            case "failure": return "#f44336"
                                            default: return "#ff9800"
                                        }
                                    }
                                }

                                ColumnLayout {
                                    spacing: 2
                                    Label {
                                        text: modelData ? (modelData.layer || "") : ""
                                        font.pixelSize: 12
                                        font.bold: true
                                        color: "white"
                                    }
                                    Label {
                                        text: modelData ? (modelData.operationName || "") : ""
                                        font.pixelSize: 10
                                        color: "#888"
                                    }
                                }

                                Item { Layout.fillWidth: true }

                                Label {
                                    text: modelData ? ((modelData.latencyMs || 0) + "ms") : ""
                                    font.pixelSize: 12
                                    color: "#90caf9"
                                }
                            }
                        }
                    }
                }
            }

            // Current span detail
            Rectangle {
                Layout.preferredWidth: 400
                Layout.fillHeight: true
                radius: 8
                color: "#1e2a3a"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 8

                    Label {
                        text: "Current Span Detail"
                        font.pixelSize: 16
                        font.bold: true
                        color: "white"
                    }

                    ScrollView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true

                        TextArea {
                            readOnly: true
                            font.family: "monospace"
                            font.pixelSize: 11
                            color: "#e0e0e0"
                            wrapMode: TextArea.Wrap
                            text: JSON.stringify(replayController.currentSpan, null, 2)
                        }
                    }
                }
            }
        }
    }
}
