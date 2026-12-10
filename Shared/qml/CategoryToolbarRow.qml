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
            Qt.quit();
        }
    }

    Row {
        spacing: 20 * scaleFactor
        anchors.horizontalCenter: parent.horizontalCenter
        topPadding: 20 * scaleFactor

        IconToolButton {
            id: homeIcon
            anchors.verticalCenter: parent.verticalCenter
            icon.source: DsaResources.iconDsaHome
            background.visible: highlighted
            onClicked: categoryToolbar.state = "home"
        }

        IconToolButton {
            id: mapIcon
            anchors.verticalCenter: parent.verticalCenter
            icon.source: DsaResources.iconMap
            background.visible: highlighted
            onClicked: categoryToolbar.state = "map"
        }

        IconToolButton {
            id: reportsIcon
            anchors.verticalCenter: parent.verticalCenter
            icon.source: DsaResources.iconReport
            background.visible: highlighted
            onClicked: categoryToolbar.state = "reports"
        }

        IconToolButton {
            id: analysisIcon
            anchors.verticalCenter: parent.verticalCenter
            icon.source: DsaResources.iconTools
            background.visible: highlighted
            onClicked: categoryToolbar.state = "analysis"
        }

        IconToolButton {
            id: alertIcon
            anchors.verticalCenter: parent.verticalCenter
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
            anchors.verticalCenter: parent.verticalCenter
            icon.source: DsaResources.iconDraw
            background.visible: highlighted
            onClicked: categoryToolbar.state = "markup"
        }
    }
}
