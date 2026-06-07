import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

Rectangle {
    id: viewer
    property var payload: ({})
    property string title: "Payload"

    radius: 8
    color: "#1e2a3a"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12

        Label {
            text: title
            font.pixelSize: 14
            font.bold: true
            color: "#90caf9"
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
                text: JSON.stringify(payload, null, 2)
                selectByMouse: true
            }
        }
    }
}
