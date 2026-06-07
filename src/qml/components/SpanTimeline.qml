import QtQuick
import QtQuick.Layouts

Item {
    id: spanTimeline
    property var spans: []
    property int selectedIndex: -1

    signal spanSelected(int index)

    ColumnLayout {
        anchors.fill: parent
        spacing: 2

        Repeater {
            model: spans

            Rectangle {
                Layout.fillWidth: true
                height: 36
                radius: 4
                color: index === selectedIndex ? "#1a237e" : "#0d1b2a"
                border.color: index === selectedIndex ? "#2196f3" : "transparent"

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 6
                    spacing: 8

                    Rectangle {
                        width: 4; height: 24; radius: 2
                        color: modelData.status === "success" ? "#4caf50" : "#f44336"
                    }

                    Label {
                        text: modelData.layer || ""
                        font.pixelSize: 11
                        font.bold: true
                        color: "white"
                        Layout.preferredWidth: 120
                    }

                    // Latency bar
                    Rectangle {
                        Layout.fillWidth: true
                        height: 8
                        radius: 4
                        color: "#1e2a3a"

                        Rectangle {
                            width: parent.width * Math.min(1, (modelData.latencyMs || 0) / 100)
                            height: parent.height
                            radius: 4
                            color: (modelData.latencyMs || 0) > 50 ? "#f44336" : "#4caf50"
                        }
                    }

                    Label {
                        text: (modelData.latencyMs || 0) + "ms"
                        font.pixelSize: 10
                        color: "#90caf9"
                        Layout.preferredWidth: 50
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: spanTimeline.spanSelected(index)
                }
            }
        }
    }
}
