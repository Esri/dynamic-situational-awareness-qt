import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window
import Esri.ArcGISRuntime.OpenSourceApps.DSA

RowLayout {
    id: footer

    property real scaleFactor: (Screen.logicalPixelDensity * 25.4) / (Qt.platform.os === "windows" || Qt.platform.os === "linux" ? 96 : 72)
    property real bottomMargin: 0
    property bool backEnabled: false
    property bool nextEnabled: false
    property bool createEnabled: false

    signal backRequested()
    signal nextRequested()
    signal createRequested()
    signal cancelRequested()

    anchors {
        bottom: parent.bottom
        horizontalCenter: parent.horizontalCenter
        bottomMargin: footer.bottomMargin
    }
    width: Math.min(implicitWidth, Math.max(0, parent.width - 16 * scaleFactor))

    Button {
        enabled: footer.backEnabled
        opacity: enabled ? 1.0 : 0.0
        Layout.margins: 4 * footer.scaleFactor
        Layout.fillWidth: true
        Layout.minimumWidth: 0
        Layout.preferredHeight: 32 * footer.scaleFactor
        Layout.preferredWidth: 64 * footer.scaleFactor
        text: "Back"
        leftPadding: 0
        rightPadding: 0
        topPadding: 0
        bottomPadding: 0
        font.pixelSize: DsaStyles.toolFontPixelSize

        onClicked: footer.backRequested()
    }

    LabeledToolButton {
        Layout.margins: {
            left: 0
            top: 4 * footer.scaleFactor
            right: 4 * footer.scaleFactor
            bottom: 4 * footer.scaleFactor
        }
        enabled: footer.createEnabled
        opacity: enabled ? 1.0 : 0.5
        iconSource: DsaResources.iconComplete
        toolName: "Create"
        onToolSelected: footer.createRequested()
    }

    LabeledToolButton {
        Layout.margins: {
            left: 0
            top: 4 * footer.scaleFactor
            right: 4 * footer.scaleFactor
            bottom: 4 * footer.scaleFactor
        }
        toolName: "Cancel"
        iconSource: DsaResources.iconClose
        onToolSelected: footer.cancelRequested()
    }

    Button {
        enabled: footer.nextEnabled
        opacity: enabled ? 1.0 : 0.0
        Layout.fillWidth: true
        Layout.minimumWidth: 0
        Layout.preferredHeight: 32 * footer.scaleFactor
        Layout.preferredWidth: 64 * footer.scaleFactor
        Layout.margins: {
            left: 0
            top: 4 * footer.scaleFactor
            right: 4 * footer.scaleFactor
            bottom: 4 * footer.scaleFactor
        }
        text: "Next"
        leftPadding: 0
        rightPadding: 0
        topPadding: 0
        bottomPadding: 0
        font.pixelSize: DsaStyles.toolFontPixelSize

        onClicked: footer.nextRequested()
    }
}
