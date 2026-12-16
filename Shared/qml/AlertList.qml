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
import Calcite as C
import Esri.ArcGISRuntime.OpenSourceApps.DSA

DsaPanel {
    id: alertsRoot
    title: qsTr("Active Alerts")
    clip: true

    property int hightlightIndex: -1
    property bool isMobile

    AlertListController {
        id: toolController

        onHighlightStopped: hightlightIndex = -1;
    }

    ListView {
        id: alertsView
        anchors {
            top: titleBar.bottom
            left: parent.left
            right: parent.right
            bottom: filtersRow.top
            margins: 8 * scaleFactor
        }
        interactive: true
        model: toolController.alertListModel
        clip: true
        spacing: 5 * scaleFactor
        highlight: Rectangle {
            radius: 5 * scaleFactor
            color: C.Calcite.brand
            opacity: 0.5
        }
        highlightFollowsCurrentItem: isMobile
        highlightMoveVelocity: 10000

        delegate: ItemDelegate {
            width: alertsView.width
            rightPadding: menuButton.width + menuButton.anchors.rightMargin + padding
            text: name
            icon.color: "transparent"
            icon.source: level === 1 ?
                          DsaResources.iconAlertLow
                        : ( level === 2 ? DsaResources.iconAlertModerate
                                        : ( level === 3 ? DsaResources.iconAlertHigh
                                                        : DsaResources.iconAlertCritical) )

            Component.onCompleted: {
                if (visible)
                    toolController.setViewed(index);
            }

            Image {
                id: menuButton
                anchors {
                    right: parent.right
                    verticalCenter: parent.verticalCenter
                    margins: 5 * scaleFactor
                }
                rotation: 90
                source: DsaResources.iconMenu
                height: Math.min(32 * scaleFactor, parent.height)
                width: height

                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        alertsView.currentIndex = index;
                        if (!isMobile) {
                            alertMenu.open();
                        } else {
                            if (mobileMenu.isOpen) {
                                mobileMenu.close();
                            } else {
                                mobileMenu.open();
                            }
                        }
                    }
                }

                // Menu for Vehicle
                Menu {
                    id: alertMenu
                    width: 125 * scaleFactor
                    
                    background: Rectangle {
                        color: C.Calcite.foreground1
                    }
                    MenuItem {
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        text: "Zoom to"
                        onTriggered: {
                            alertMenu.close();
                            toolController.zoomTo(index);
                        }
                    }

                    MenuItem {
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        text: index === hightlightIndex ? "Highlight (off)" : "Highlight"
                        onTriggered: {
                            alertMenu.close();
                            if (hightlightIndex === index) {
                                toolController.highlight(index, false);
                                hightlightIndex = -1;
                            }
                            else {
                                toolController.highlight(hightlightIndex, false);
                                toolController.highlight(index, true);
                                hightlightIndex = index;
                            }
                        }
                    }

                    MenuItem {
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        text: "Dismiss"
                        onTriggered: {
                            alertMenu.close();
                            toolController.dismiss(index);
                        }
                    }
                }
            }
        }
    }

    Row {
        id: filtersRow
        spacing: 8 * scaleFactor
        anchors {
            bottom: levelRow.top
            left: parent.left
            right: parent.right
            margins: 8 * scaleFactor
        }

        Label {
            id: viewCountLabel

            anchors.verticalCenter: parent.verticalCenter
            elide: Text.ElideRight
            wrapMode: Text.WrapAtWordBoundaryOrAnywhere
            text: "Viewing " + alertsView.count + " of " + toolController.allAlertsCount
            verticalAlignment: Text.AlignVCenter
            font {
                pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                family: DsaStyles.fontFamily
            }
        }

        Button {
            id: clearAllFiltersButton

            visible: alertsView.count < toolController.allAlertsCount
            anchors.verticalCenter: parent.verticalCenter
            text: "Clear filters"
            font {
                pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                family: DsaStyles.fontFamily
            }

            onClicked: {
                levelFilter.currentIndex = 0;
                toolController.clearAllFilters();
            }
        }
    }

    Row {
        id: levelRow
        spacing: 8 * scaleFactor
        anchors {
            bottom: parent.bottom
            left: parent.left
            right: parent.right
            margins: 8 * scaleFactor
        }

        Label {
            anchors.verticalCenter: levelFilter.verticalCenter
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: DsaStyles.toolFontPixelSize * scaleFactor
            color: "white"
            text: "Minimum level"
        }

        ComboBox {
            id: levelFilter
            width: 128 * scaleFactor
            model: ["Low", "Medium", "High", "Critical"]
            currentIndex: 0
            onCurrentIndexChanged: toolController.setMinLevel(currentIndex+1);
            font.pixelSize: DsaStyles.toolFontPixelSize * scaleFactor
        }
    }

    Label {
        anchors {
            left: parent.left
            right: parent.right
            top: titleBar.bottom
            margins: 15 * scaleFactor
        }
        visible: alertsView.count === 0
        text: "No active alerts.\n\nSelect 'Conditions' to set up alert queries."
        horizontalAlignment: Text.AlignHCenter
        font {
            pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
            family: DsaStyles.fontFamily
        }
    }

    onVisibleChanged: {
        if (!visible)
            return;

        for (var i = 0; i < alertsView.count; ++i)
            toolController.setViewed(i);
    }

    Item {
        id: mobileMenu
        property bool isOpen: y === alertsRoot.y + alertsRoot.height - height
        property int closedY: alertsRoot.y + alertsRoot.height
        property int openY: alertsRoot.y + alertsRoot.height - height - anchors.margins
        anchors {
            left: parent.left
            right: parent.right
            margins: 5 * scaleFactor
        }
        height: alertsRoot.height
        y: closedY

        Pane {
            padding: 0
            anchors {
                fill: mobileActionColumn
                margins: -10 * scaleFactor
            }
            background: Rectangle {
                color: C.Calcite.foreground1
            }
        }

        MouseArea {
            anchors.fill: parent
            onClicked: mobileMenu.close()
        }

        function open() {
            if (y === openY)
                return;

            alertsView.highlightFollowsCurrentItem = true;
            animateVertical.from = closedY;
            animateVertical.to = openY;
            animateVertical.start();
        }

        function close() {
            if (y === closedY)
                return;

            alertsView.highlightFollowsCurrentItem = false;
            animateVertical.from = openY;
            animateVertical.to = closedY;
            animateVertical.start();
            alertsView.currentIndex = -1;
        }

        NumberAnimation {
            id: animateVertical
            target: mobileMenu
            properties: "y"
            duration: 250
            easing.type: Easing.OutQuad
        }

        Column {
            id: mobileActionColumn
            anchors {
                left: parent.left
                right: parent.right
                bottom: parent.bottom
                margins: 10 * scaleFactor
            }
            MenuItem {
                font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                width: parent.width
                text: "Zoom to"
                onTriggered: {
                    toolController.zoomTo(alertsView.currentIndex);
                    mobileMenu.close();
                }
            }

            MenuItem {
                font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                width: parent.width
                text: alertsView.currentIndex === hightlightIndex ? "Highlight (off)" : "Highlight"
                onTriggered: {
                    if (hightlightIndex === alertsView.currentIndex) {
                        toolController.highlight(alertsView.currentIndex, false);
                        hightlightIndex = -1;
                    }
                    else {
                        toolController.highlight(hightlightIndex, false);
                        toolController.highlight(alertsView.currentIndex, true);
                        hightlightIndex = alertsView.currentIndex;
                    }
                    mobileMenu.close();
                }
            }

            MenuItem {
                font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                width: parent.width
                text: "Dismiss"
                onTriggered: {
                    toolController.dismiss(alertsView.currentIndex);
                    mobileMenu.close();
                }
            }
        }
    }

    Timer {
        id: flashTimer
        interval: 500

        property bool highlightOn: true
        running: alertsView.count > 0
        repeat: true
        onTriggered: {
            toolController.flashAll(highlightOn);
            highlightOn = !highlightOn;
        }

        onRunningChanged: {
            if (!running) {
                highlightOn = false;
                toolController.flashAll(highlightOn);
            }
        }
    }
}
