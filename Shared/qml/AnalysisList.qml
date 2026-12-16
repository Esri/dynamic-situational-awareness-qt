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
import QtQml.Models
import QtQuick.Controls
import QtQuick.Window
import Calcite as C
import Esri.ArcGISRuntime.OpenSourceApps.DSA

DsaPanel {
    id: analysisRoot
    title: "Analysis List"
    clip: true

    property bool isMobile

    // Create the controller
    AnalysisListController {
        id: toolController
    }

    ListView {
        id: analysisList
        anchors {
            top: analysisRoot.titleBar.bottom
            left: parent.left
            right: parent.right
            bottom: parent.bottom
            margins: 8 * scaleFactor
        }
        interactive: true
        clip: true
        spacing: 5 * scaleFactor
        model: toolController.analysisList
        highlightFollowsCurrentItem: isMobile
        highlight: Rectangle {
            radius: 5 * scaleFactor
            color: C.Calcite.brand
            opacity: 0.5
        }
        delegate: ItemDelegate {
            width: analysisList.width
            leftPadding: analysisCheckBox.x + analysisCheckBox.width + spacing
            rightPadding: menuButton.width + menuButton.anchors.rightMargin + padding
            indicator: null
            text: analysisName
            icon.source: imageSourceForAnalysisType(analysisType)
            icon.color: "transparent"
            onClicked: analysisVisible = !analysisVisible

            CheckBox {
                id: analysisCheckBox
                x: parent.padding
                anchors.verticalCenter: parent.verticalCenter
                checked: analysisVisible
                onClicked: analysisVisible = checked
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
                        analysisList.currentIndex = index;
                        if (!isMobile) {
                            vehicleMenu.open();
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
                    id: vehicleMenu
                    width: 125 * scaleFactor
                    background: Rectangle {
                        color: C.Calcite.foreground1
                    }

                    MenuItem {
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        text: "Zoom to"
                        onTriggered: {
                            vehicleMenu.close();
                            toolController.zoomTo(analysisList.currentIndex);
                        }
                    }

                    MenuItem {
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        text: "Remove"
                        onTriggered: {
                            vehicleMenu.close()
                            toolController.removeAt(analysisList.currentIndex);
                        }
                    }
                }
            }

            function imageSourceForAnalysisType(analysisType){

                if (analysisType === "lineOfSight") {
                    return DsaResources.iconLineOfSight;
                } else if (analysisType === "viewshed") {
                    return DsaResources.iconViewshed;
                }

                return "";
            }
        }
    }

    Item {
        id: mobileMenu
        property bool isOpen: y === analysisRoot.y + analysisRoot.height - height
        property int closedY: analysisRoot.y + analysisRoot.height
        property int openY: analysisRoot.y + analysisRoot.height - height - anchors.margins
        anchors {
            left: parent.left
            right: parent.right
            margins: 5 * scaleFactor
        }
        height: analysisRoot.height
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

            analysisList.highlightFollowsCurrentItem = true;
            animateVertical.from = closedY;
            animateVertical.to = openY;
            animateVertical.start();
        }

        function close() {
            if (y === closedY)
                return;

            analysisList.highlightFollowsCurrentItem = false;
            animateVertical.from = openY;
            animateVertical.to = closedY;
            animateVertical.start();
            analysisList.currentIndex = -1;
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
                    var i = analysisList.currentIndex;
                    mobileMenu.close();
                    analysisRoot.closed();
                    toolController.zoomTo(i);
                }
            }

            MenuItem {
                font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                width: parent.width
                text: "Remove"
                onTriggered: {
                    toolController.removeAt(analysisList.currentIndex);
                    mobileMenu.close()
                }
            }

            MenuItem {
                font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                width: parent.width
                text: "Cancel"
                onTriggered: {
                    mobileMenu.close();
                }
            }
        }
    }

    Label {
        anchors {
            left: parent.left
            right: parent.right
            top: analysisRoot.titleBar.bottom
            margins: 15 * scaleFactor
        }
        visible: analysisList.count === 0
        text: "No analyses have been added.\n\nSelect 'Line of Sight' or 'Viewshed' \nto perform analysis."
        horizontalAlignment: Text.AlignHCenter
        font {
            pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
            family: DsaStyles.fontFamily
        }
    }
}
