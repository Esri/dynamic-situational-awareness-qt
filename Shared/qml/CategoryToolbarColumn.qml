/*******************************************************************************
 *  Copyright 2012-2018 Esri
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 ******************************************************************************/

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import Esri.ArcGISRuntime.OpenSourceApps.DSA

CategoryToolbar {

    Connections {
        target: appRoot
        function onCloseDialogAccepted() {
            Qt.quit()
        }
    }

    Column {
        spacing: 2 * scaleFactor
        anchors {
            fill: parent
            topMargin: 10 * scaleFactor
        }

        IconToolButton {
            id: homeIcon
            anchors.horizontalCenter: parent.horizontalCenter
            icon.source: DsaResources.iconDsaHome
            background.visible: highlighted
            onClicked: categoryToolbar.state = "home"
        }

        IconToolButton {
            id: mapIcon
            anchors.horizontalCenter: parent.horizontalCenter
            icon.source: DsaResources.iconMap
            background.visible: highlighted
            onClicked: categoryToolbar.state = "map"
        }

        IconToolButton {
            id: reportsIcon
            anchors.horizontalCenter: parent.horizontalCenter
            icon.source: DsaResources.iconReport
            background.visible: highlighted
            onClicked: categoryToolbar.state = "reports"
        }

        IconToolButton {
            id: analysisIcon
            anchors.horizontalCenter: parent.horizontalCenter
            icon.source: DsaResources.iconTools
            background.visible: highlighted
            onClicked: categoryToolbar.state = "analysis"
        }

        IconToolButton {
            id: alertIcon
            anchors.horizontalCenter: parent.horizontalCenter
            icon.source: DsaResources.iconAlert
            background.visible: highlighted
            onClicked: categoryToolbar.state = "alerts"

            ViewedAlerts {
                anchors {
                    right: parent.right
                    top: parent.top
                }
            }
        }

        IconToolButton {
            id: markupIcon
            anchors.horizontalCenter: parent.horizontalCenter
            icon.source: DsaResources.iconDraw
            background.visible: highlighted
            onClicked: categoryToolbar.state = "markup"
        }
    }

    IconToolButton {
        id: optionsIcon
        anchors {
            bottom: parent.bottom
            horizontalCenter: parent.horizontalCenter
        }
        icon.source: DsaResources.iconSettings
        background.visible: highlighted
        onClicked: menu.open()

        Menu {
            id: menu
            MenuItem {
                text: "About"
                font {
                    pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                    family: DsaStyles.fontFamily
                }
                onTriggered: aboutClicked()
            }
            MenuItem {
                text: "Settings"
                font {
                    pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                    family: DsaStyles.fontFamily
                }
                onTriggered: settingsClicked()
            }
            MenuItem {
                text: "Close"
                font {
                    pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                    family: DsaStyles.fontFamily
                }
                onTriggered: appRoot.showCloseDialog("Are you sure you want to close?");
            }
        }
    }
}
