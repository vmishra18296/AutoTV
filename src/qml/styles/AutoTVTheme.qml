pragma Singleton
import QtQuick

QtObject {
    readonly property color primaryDark: "#0d1b2a"
    readonly property color primaryMedium: "#1e2a3a"
    readonly property color accent: "#1a237e"
    readonly property color accentLight: "#90caf9"

    readonly property color success: "#4caf50"
    readonly property color warning: "#ff9800"
    readonly property color error: "#f44336"
    readonly property color critical: "#9c27b0"
    readonly property color info: "#2196f3"

    readonly property color textPrimary: "#ffffff"
    readonly property color textSecondary: "#cccccc"
    readonly property color textMuted: "#888888"
    readonly property color border: "#333333"

    readonly property int fontSizeH1: 24
    readonly property int fontSizeH2: 18
    readonly property int fontSizeH3: 16
    readonly property int fontSizeBody: 14
    readonly property int fontSizeSmall: 12
    readonly property int fontSizeTiny: 10

    readonly property int radiusSmall: 4
    readonly property int radiusMedium: 8
    readonly property int radiusLarge: 12
    readonly property int radiusCircle: 50

    readonly property int spacingSmall: 4
    readonly property int spacingMedium: 8
    readonly property int spacingLarge: 16
    readonly property int spacingXLarge: 24
}
