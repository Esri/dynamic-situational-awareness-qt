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
    id: tocRoot
    title: "Overlays"
    clip: true

    property bool isMobile

    onVisibleChanged: {
        if (visible) {
            toolController.updateLayerListModel();
            layersList.currentIndex = -1;
        }
    }

    // Create the controller
    TableOfContentsController {
        id: toolController
    }

    // Declare the ListView, which will display the list of files
    ListView {
        id: layersList
        anchors {
            top: tocRoot.titleBar.bottom
            left: parent.left
            right: parent.right
            bottom: parent.bottom
            margins: 8 * scaleFactor
        }
        interactive: true
        clip: true
        spacing: 5 * scaleFactor
        model: toolController.layerListModel ? toolController.layerListModel : null
        highlight: Rectangle {
            radius: 5 * scaleFactor
            color: C.Calcite.brand
            opacity: 0.5
        }
        highlightFollowsCurrentItem: isMobile
        highlightMoveVelocity: 10000
        delegate: ItemDelegate {
            id: tocItemDelegate
            width: layersList.width
            property bool spatialReferenceOk: toolController.spatialReferenceOk(index)
            property string layerName: name !== "" ? name : toolController.alternateName(index)
            leftPadding: layerCheckBox.x + layerCheckBox.width + spacing
            rightPadding: menuButton.width + menuButton.anchors.rightMargin + padding
            indicator: null
            text: spatialReferenceOk ? layerName : ""
            font.italic: !spatialReferenceOk
            icon.source: imageSourceForGeomType(index)
            icon.color: "transparent"
            onClicked: model.layerVisible = !model.layerVisible

            CheckBox {
                id: layerCheckBox
                x: parent.padding
                anchors.verticalCenter: parent.verticalCenter
                checked: model.layerVisible
                onClicked: model.layerVisible = checked
            }

            Label {
                anchors.left: parent.left
                anchors.leftMargin: tocItemDelegate.leftPadding
                                    + (tocItemDelegate.indicator ? tocItemDelegate.indicator.width + tocItemDelegate.spacing : 0)
                                    + (tocItemDelegate.icon.source.toString() !== "" ? tocItemDelegate.icon.width + tocItemDelegate.spacing : 0)
                anchors.right: parent.right
                anchors.rightMargin: tocItemDelegate.rightPadding
                anchors.verticalCenter: parent.verticalCenter
                visible: !tocItemDelegate.spatialReferenceOk
                text: tocItemDelegate.layerName
                color: "red"
                font: tocItemDelegate.font
                elide: Text.ElideMiddle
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
                        layersList.currentIndex = index;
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
                        property bool available: tocItemDelegate.spatialReferenceOk
                        text: "Zoom to"
                        visible: available
                        enabled: available
                        height: available ? implicitHeight : 0
                        onTriggered: {
                            vehicleMenu.close();
                            tocRoot.closed();
                            toolController.zoomTo(layersList.currentIndex);
                        }
                    }

                    MenuItem {
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        text: "Remove"
                        onTriggered: {
                            vehicleMenu.close()
                            toolController.removeAt(layersList.currentIndex);
                        }
                    }

                    MenuItem {
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        property bool available: layersList.currentIndex !== 0
                        text: "Move up"
                        visible: available
                        enabled: available
                        height: available ? implicitHeight : 0
                        onTriggered: {
                            vehicleMenu.close()
                            toolController.moveUp(layersList.currentIndex);
                        }
                    }

                    MenuItem {
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        property bool available: layersList.currentIndex + 1 !== layersList.count
                        text: "Move down"
                        visible: available
                        enabled: available
                        height: available ? implicitHeight : 0
                        onTriggered: {
                            vehicleMenu.close()
                            toolController.moveDown(layersList.currentIndex);
                        }
                    }
                }
            }

            function imageSourceForGeomType(i){
                var geomType = toolController.layerGeometryType(i);
                switch (geomType) {
                case TableOfContentsController.Unknown:
                    return "";
                case TableOfContentsController.Points:
                    return DsaResources.iconPoint;
                case TableOfContentsController.Polylines:
                    return DsaResources.iconPolyline;
                case TableOfContentsController.Polygons:
                    return DsaResources.iconPolygon;
                case TableOfContentsController.Raster:
                    return DsaResources.iconRaster;
                case TableOfContentsController.FreehandMarkup:
                    return DsaResources.iconSketch;
                case TableOfContentsController.Kml:
                    return DsaResources.iconKml;
                case TableOfContentsController.SceneLayer:
                    return DsaResources.iconSceneLayer;
                case TableOfContentsController.VectorTiles:
                    return DsaResources.iconChooseBasemap;
                }
            }
        }
    }

    Item {
        id: mobileMenu
        property bool isOpen: y === tocRoot.y + tocRoot.height - height
        property int closedY: tocRoot.y + tocRoot.height
        property int openY: tocRoot.y + tocRoot.height - height - anchors.margins
        anchors {
            left: parent.left
            right: parent.right
            margins: 5 * scaleFactor
        }
        height: tocRoot.height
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

            layersList.highlightFollowsCurrentItem = true;
            animateVertical.from = closedY;
            animateVertical.to = openY;
            animateVertical.start();
        }

        function close() {
            if (y === closedY)
                return;

            layersList.highlightFollowsCurrentItem = false;
            animateVertical.from = openY;
            animateVertical.to = closedY;
            animateVertical.start();
            layersList.currentIndex = -1;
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
                visible: toolController.spatialReferenceOk(layersList.currentIndex)
                onTriggered: {
                    var i = layersList.currentIndex;
                    mobileMenu.close();
                    tocRoot.closed();
                    toolController.zoomTo(i);
                }
            }

            MenuItem {
                font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                width: parent.width
                text: "Remove"
                onTriggered: {
                    toolController.removeAt(layersList.currentIndex);
                    mobileMenu.close()
                }
            }

            MenuItem {
                font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                width: parent.width
                text: "Move up"
                visible: layersList.currentIndex !== 0
                onTriggered: {
                    toolController.moveUp(layersList.currentIndex);
                    mobileMenu.close()
                }
            }

            MenuItem {
                font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                width: parent.width
                text: "Move down"
                visible: layersList.currentIndex + 1 !== layersList.count
                onTriggered: {
                    toolController.moveDown(layersList.currentIndex);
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
            top: tocRoot.titleBar.bottom
            margins: 15 * scaleFactor
        }
        visible: layersList.count === 0
        text: "No overlays have been added.\n\nSelect 'Add Data' to add overlays to the map."
        horizontalAlignment: Text.AlignHCenter
        font {
            pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
            family: DsaStyles.fontFamily
        }
    }
}

