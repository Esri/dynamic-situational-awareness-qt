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
import QtQuick.Window
import Esri.ArcGISRuntime.OpenSourceApps.DSA

Item {
    property real scaleFactor: (Screen.logicalPixelDensity * 25.4) / (Qt.platform.os === "windows" || Qt.platform.os === "linux" ? 96 : 72)

    NavigationController {
        id: navController
        objectName: "navigationController"
    }
    height: controlsColumn.height + 10 * scaleFactor
    width: controlsColumn.width + 10 * scaleFactor
    property alias radius: backgroundRectangle.radius

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        onClicked: mouse => mouse.accepted = true
        onDoubleClicked: mouse => mouse.accepted = true
        onWheel: wheel => wheel.accepted = true
    }

    function startFollowing() {
        followingButton.checked = true;
        followHud.enabled = true;
        locationController.locationVisible = true;
    }

    Rectangle {
        id: backgroundRectangle
        anchors.fill: parent
        color: Material.background
        opacity: parent.opacity
    }

    Column {
        id: controlsColumn
        anchors.centerIn: parent
        spacing: 5 * scaleFactor

        IconToolButton {
            icon.source: DsaResources.iconHome
            onClicked: {
                followHud.stopFollowing();
                navController.zoomToInitialLocation();
            }
        }

        IconToolButton {
            icon.source: DsaResources.iconAdd
            onClicked: {
                navController.zoomFactor = 2.0;
                navController.zoomIn();
            }
        }

        IconToolButton {
            icon.source: DsaResources.iconRemove
            onClicked: {
                navController.zoomFactor = 0.5;
                navController.zoomOut();
            }
        }

        IconToolButton {
            icon.source: DsaResources.icon2d
            onClicked: {
                navController.set2D();
            }
        }

        IconToolButton {
            id: followingButton
            checkable: true
            icon.source: checked ? DsaResources.iconGps : DsaResources.iconGpsOff
            onClicked: {
                followHud.enabled = checked;
                locationController.locationVisible = checked;
            }
        }

        IconToolButton {
            checkable: true
            icon.source: DsaResources.iconRotate
            onClicked: {
                if (checked)
                    navController.setRotation();
                else
                    navController.pan();
            }
        }

        IconToolButton {
            id: overlayButtonGrid
            checkable: true
            icon.source: DsaResources.iconRaster
            Component.onCompleted: checked = gridController.gridVisible
            onClicked: {
                gridController.gridVisible = checked;
            }
        }
    }
}
