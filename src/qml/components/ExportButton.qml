import QtQuick
import QtQuick.Controls.Material

Button {
    id: exportBtn
    property var exportData: []

    text: "Export"
    icon.name: "document-save"
    Material.background: "#1a237e"

    onClicked: exportMenu.open()

    Menu {
        id: exportMenu

        MenuItem {
            text: "Export as CSV"
            onTriggered: exportController.exportData(exportData, "export.csv", "csv")
        }
        MenuItem {
            text: "Export as JSON"
            onTriggered: exportController.exportData(exportData, "export.json", "json")
        }
        MenuItem {
            text: "Export as PDF"
            onTriggered: exportController.exportData(exportData, "export.pdf", "pdf")
        }
    }
}
