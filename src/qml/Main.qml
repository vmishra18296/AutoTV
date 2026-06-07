import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts
import AutoTV

ApplicationWindow {
    id: root
    width: 1920
    height: 1080
    visible: true
    title: "AutoTV - Automotive End-to-End Observability Platform"

    Material.theme: Material.Dark
    Material.accent: Material.Blue
    Material.primary: Material.Indigo

    header: ToolBar {
        Material.background: "#1a237e"
        RowLayout {
            anchors.fill: parent
            spacing: 16

            Label {
                text: "AutoTV"
                font.pixelSize: 22
                font.bold: true
                color: "white"
                Layout.leftMargin: 16
            }

            Label {
                text: "Automotive Observability Platform"
                font.pixelSize: 14
                color: "#b3b3cc"
            }

            Item { Layout.fillWidth: true }

            Label {
                text: "Connected Layers: 8"
                font.pixelSize: 12
                color: "#90caf9"
            }

            Rectangle {
                width: 10; height: 10; radius: 5
                color: "#4caf50"
            }

            Label {
                text: "Live"
                color: "#4caf50"
                font.pixelSize: 12
                Layout.rightMargin: 16
            }
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        // Navigation Sidebar
        Rectangle {
            Layout.preferredWidth: 240
            Layout.fillHeight: true
            color: "#0d1b2a"

            ListView {
                id: navList
                anchors.fill: parent
                anchors.topMargin: 16
                currentIndex: 0
                model: ListModel {
                    ListElement { name: "Trace Monitor"; icon: "📡" }
                    ListElement { name: "API Health"; icon: "💚" }
                    ListElement { name: "Payload Inspector"; icon: "📦" }
                    ListElement { name: "Crash Analytics"; icon: "💥" }
                    ListElement { name: "Latency Heatmap"; icon: "🔥" }
                    ListElement { name: "Service Topology"; icon: "🔗" }
                    ListElement { name: "Replay Viewer"; icon: "⏮" }
                }

                delegate: ItemDelegate {
                    width: navList.width
                    height: 48
                    highlighted: navList.currentIndex === index

                    contentItem: RowLayout {
                        spacing: 12
                        Label {
                            text: model.icon
                            font.pixelSize: 18
                        }
                        Label {
                            text: model.name
                            font.pixelSize: 14
                            color: navList.currentIndex === index ? "#90caf9" : "#ccc"
                        }
                    }

                    background: Rectangle {
                        color: navList.currentIndex === index ? "#1a237e" : "transparent"
                        radius: 4
                    }

                    onClicked: {
                        navList.currentIndex = index
                        contentStack.currentIndex = index
                    }
                }
            }
        }

        // Main Content Area
        StackLayout {
            id: contentStack
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: 0

            TraceMonitor {}
            ApiHealthDashboard {}
            PayloadInspector {}
            CrashAnalytics {}
            LatencyHeatmap {}
            ServiceTopologyMap {}
            ReplaySessionViewer {}
        }
    }
}
