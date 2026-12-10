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
import QtQuick.Controls
import QtQuick.Window
import Esri.ArcGISRuntime.OpenSourceApps.DSA

Item {
    id: followHudRoot
    property real scaleFactor: (Screen.logicalPixelDensity * 25.4) / (Qt.platform.os === "windows" || Qt.platform.os === "linux" ? 96 : 72)

    function stopFollowing() {
        followPositionController.followMode = FollowPositionController.Disabled;
    }

    FollowPositionController {
        id: followPositionController
        onFollowModeChanged: {
            if (followPositionController.followMode === FollowPositionController.Disabled)
                followHud.state = disableLocation.name;
        }
    }

    state: disableLocation.name
    states: [
        State {
            name: disableLocation.name
            PropertyChanges {
                target: disableLocation
                highlighted: true
            }
        },
        State {
            name: followLocation.name
            PropertyChanges {
                target: followLocation
                highlighted: true
            }
        },
        State {
            name: northUpLocation.name
            PropertyChanges {
                target: northUpLocation
                highlighted: true
            }
        }
    ]

    visible: enabled

    onEnabledChanged: stopFollowing();

    width: backgroundRecatangle.width
    height: backgroundRecatangle.height
    property alias radius: backgroundRecatangle.radius

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        onClicked: mouse => mouse.accepted = true
        onDoubleClicked: mouse => mouse.accepted = true
        onWheel: wheel => wheel.accepted = true
    }

    Rectangle {
        id: backgroundRecatangle
        anchors {
            fill: followHudRow

        }
        color: Material.primary
        opacity: parent.opacity
    }

    Row {
        id: followHudRow

        anchors.margins: 5 * scaleFactor
        spacing: 10 * scaleFactor

        IconToolButton {
            id: disableLocation
            property string name: "Off"
            anchors.verticalCenter: parent.verticalCenter
            icon.source: DsaResources.iconFollowLocationOff
            icon.color: "transparent"
            background.visible: highlighted
            onClicked: {
                followHudRoot.state = name;
                followPositionController.followMode = FollowPositionController.Disabled;
            }
        }

        IconToolButton {
            id: followLocation
            property string name: "Follow"
            anchors.verticalCenter: parent.verticalCenter
            icon.source: DsaResources.iconFollowLocation
            icon.color: "transparent"
            background.visible: highlighted
            onClicked: {
                followHudRoot.state = name;
                followPositionController.followMode = FollowPositionController.TrackUp;
            }
        }

        IconToolButton {
            id: northUpLocation
            property string name: "North Up"
            anchors.verticalCenter: parent.verticalCenter
            icon.source: DsaResources.iconFollowLocationNorthUp
            icon.color: "transparent"
            background.visible: highlighted
            onClicked: {
                followHudRoot.state = name;
                followPositionController.followMode = FollowPositionController.NorthUp;
            }
        }
    }
}
