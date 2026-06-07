import QtQuick
import QtQuick.Layouts

Rectangle {
    id: badge
    property string status: "success"
    property string text: status

    width: label.width + 16
    height: 22
    radius: 11
    color: {
        switch(status) {
            case "success": return "#1b5e20"
            case "failure": return "#b71c1c"
            case "timeout": return "#e65100"
            case "crash": return "#4a148c"
            case "retry": return "#f57f17"
            case "healthy": return "#1b5e20"
            case "degraded": return "#e65100"
            case "down": return "#b71c1c"
            default: return "#333"
        }
    }

    Label {
        id: label
        anchors.centerIn: parent
        text: badge.text
        font.pixelSize: 10
        font.bold: true
        color: "white"
    }
}
