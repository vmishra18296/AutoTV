import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

RowLayout {
    id: searchFilter
    property alias searchText: searchField.text
    property alias filterModel: filterCombo.model
    property string selectedFilter: filterCombo.currentText

    signal searchChanged(string text)
    signal filterChanged(string filter)

    spacing: 8

    TextField {
        id: searchField
        Layout.fillWidth: true
        placeholderText: "Search..."
        Material.background: "#1e2a3a"
        onTextChanged: searchFilter.searchChanged(text)
    }

    ComboBox {
        id: filterCombo
        Material.background: "#1e2a3a"
        onCurrentTextChanged: searchFilter.filterChanged(currentText)
    }
}
