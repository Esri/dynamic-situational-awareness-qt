import QtQuick
import QtQuick.Controls
import Esri.ArcGISRuntime.OpenSourceApps.DSA
import Esri.ArcGISRuntime.Toolkit as Toolkit

Item {
    id: root
    property bool collapsed: false
    property bool isCollapsable: false

    height: contentArea.height < 1 ? bannerArea.height : parent.height
    visible: true
    clip: true

    readonly property int panelStateResults: 0
    readonly property int panelStatePopup: 1
    property int panelState: panelStateResults

    IdentifyController {
        id: controller

        onResultsChanged: {
            if (numberOfResults > 0)
            {
                root.visible = true;
                root.collapsed = false;
                panelState = numberOfResults > 1 ? panelStateResults : panelStatePopup
            }
        }
    }

    // OVERALL CONTAINER TO FILL THE ENTIRE PANEL ITEM AREA
    Rectangle {
        color: "transparent"
        anchors {
            fill: parent
        }

        onVisibleChanged: {
            collapsed = !visible
        }

        MouseArea {
            enabled: !root.collapsed
            propagateComposedEvents: false
            onWheel: (wheel) => {
                wheel.accepted = true
            }

            anchors {
                fill: parent
            }
        }

        // POPUP BANNER
        Rectangle {
            id: bannerArea
            height: 25
            color: "white"
            width: parent.width
            anchors {
                top: parent.top
            }

            // EXPAND COLLAPSE BUTTON
            Rectangle {
                color: "green"
                height: parent.height - 10
                width: height
                anchors {
                    right: lblBannerMain.left
                    verticalCenter: lblBannerMain.verticalCenter
                    rightMargin: 5
                }
                visible: isCollapsable

                MouseArea {
                    anchors {
                        fill: parent
                    }

                    onClicked: {
                        root.collapsed = !root.collapsed
                    }
                }
            }

            // IDENTIFY RESULTS LABEL
            Label {
                id: lblBannerMain
                text: "Identify Results"
                anchors {
                    centerIn: parent
                }
            }

            // CLOSE BUTTON
            Rectangle {
                color: "red"
                height: parent.height - 10
                width: height
                anchors {
                    left: lblBannerMain.right
                    verticalCenter: lblBannerMain.verticalCenter
                    leftMargin: 5
                }

                MouseArea {
                    anchors {
                        fill: parent
                    }

                    onClicked: {
                        root.visible = false;
                        controller.clearPopups();
                    }
                }
            }
        }

        // POPUPS COLLAPSIBLE CONTENT AREA
        Rectangle {
            id: contentArea
            height: root.collapsed ? 0 : parent.height - bannerArea.height
            anchors {
                top: bannerArea.bottom
            }
            width: parent.width
            clip: true
            color: "gray"

            Behavior on height {
                NumberAnimation { duration: 100 }
            }

            Item {
                anchors {
                    fill: parent
                }
                visible: panelState === panelStateResults

                Rectangle {
                    id: resultsFrameBorder
                    anchors {
                        fill: parent
                        leftMargin: 5
                        rightMargin: 5
                        bottomMargin: 5
                        topMargin: 15
                    }
                    border.color: "white"
                    border.width: 2
                    color: "transparent"
                    radius: 5

                    ListView {
                        id: resultsList
                        anchors {
                            fill: parent
                            leftMargin: 5
                            topMargin: 15
                            rightMargin: 5
                            bottomMargin: 5
                        }
                        model: controller.results
                        clip: true

                        delegate: Rectangle {
                            property bool expanded: true
                            id: layerRoot
                            width: resultsList.width
                            height: layerRoot.expanded ? btnLayerResultExpander.height + resultLayerArea.height : btnLayerResultExpander.height
                            clip: true

                            Rectangle {
                                id: btnLayerResultExpander
                                color: "blue"
                                height: 20
                                width: height
                                anchors {
                                    left: parent.left
                                    top: parent.top
                                }

                                MouseArea {
                                    anchors {
                                        fill: parent
                                    }

                                    onClicked: {
                                        layerRoot.expanded = !layerRoot.expanded
                                    }
                                }
                            }

                            Label {
                                text: layerName
                                anchors {
                                    left: btnLayerResultExpander.right
                                }
                                color: "black"

                                MouseArea {
                                    anchors {
                                        fill: parent
                                    }

                                    onClicked: {
                                        panelState = panelStatePopup
                                    }
                                }
                            }

                            Rectangle {
                                id: resultLayerArea
                                height: {
                                    var totalHeight = 0;
                                    for (var f in featuresList.children)
                                    {
                                        totalHeight += featuresList.children[f].height
                                    }
                                    return totalHeight;
                                }

                                width: resultsList.width
                                anchors {
                                    top: btnLayerResultExpander.bottom
                                    left: btnLayerResultExpander.right
                                }

                                ListView {
                                    id: featuresList
                                    anchors {
                                        fill: parent
                                    }
                                    model: resultsList.model.features(index)

                                    delegate: Rectangle {
                                        id: featureRoot
                                        property bool expanded: true
                                        width: resultsList.width
                                        height: featureRoot.expanded ? btnFeatureResultExpander.height + resultFeatureArea.height : btnFeatureResultExpander.height
                                        Rectangle {
                                            id: btnFeatureResultExpander
                                            color: "blue"
                                            height: 20
                                            width: height
                                            anchors {
                                                left: parent.left
                                                top: parent.top
                                            }

                                            MouseArea {
                                                anchors {
                                                    fill: parent
                                                }

                                                onClicked: {
                                                    featureRoot.expanded = !featureRoot.expanded
                                                }
                                            }
                                        }

                                        Label {
                                            text: title
                                            anchors {
                                                left: btnFeatureResultExpander.right
                                            }
                                            color: "black"

                                            MouseArea {
                                                anchors {
                                                    fill: parent
                                                }

                                                onClicked: {
                                                    panelState = panelStatePopup
                                                }
                                            }
                                        }

                                        Rectangle {
                                            id: resultFeatureArea
                                            height: featureRoot.expanded ? 15 * subFeatureResultCount : 0
                                            width: resultsList.width
                                            anchors {
                                                top: btnFeatureResultExpander.bottom
                                                left: btnFeatureResultExpander.right
                                            }

                                            ListView {
                                                id: subFeaturesList
                                                anchors {
                                                    fill: parent
                                                }
                                                clip: true

                                                model: featuresList.model.subFeatures(index)

                                                delegate: Rectangle {
                                                    height: 15
                                                    width: resultsList.width

                                                    Label {
                                                        text: timestamp
                                                        color: "blue"
                                                        anchors {
                                                            left: parent.left
                                                            leftMargin: 2
                                                            topMargin: 2
                                                            rightMargin: 2
                                                        }

                                                        MouseArea {
                                                            anchors {
                                                                fill: parent
                                                            }

                                                            onClicked: {
                                                                panelState = panelStatePopup
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    id: resultsFrameLabel
                    anchors {
                        left: parent.left
                        top: parent.top
                        leftMargin: 15
                        topMargin: 10
                    }
                    color: "gray"
                    height: resultsFrameLabelText.implicitHeight
                    width: resultsFrameLabelText.implicitWidth + 10
                    Label {
                        id: resultsFrameLabelText
                        text: "Results (" + controller.numberOfResults + ")"
                        color: "white"
                        font.bold: true
                        anchors {
                            centerIn: parent
                        }
                    }
                }
            }

            Rectangle {
                id: resultView
                anchors {
                    fill: parent
                }
                visible: panelState === panelStatePopup

                Rectangle {
                    id: resultHeader
                    color: "purple"
                    anchors {
                        margins: 5
                        top: parent.top
                        left: parent.left
                        right: parent.right
                    }
                    height: 25
                }

                Toolkit.PopupView {
                    id: resultPopup
                    anchors {
                        margins: 5
                        top: resultHeader.bottom
                        bottom: resultNavigation.top
                    }
                    width: parent.width
                    popup: controller.popup

                    closeCallback: null
                }

                Rectangle {
                    id: resultNavigation
                    color: "purple"
                    anchors {
                        margins: controller.numberOfResults > 1 ? 2 : 0
                        bottom: parent.bottom
                        left: parent.left
                        right: parent.right
                    }
                    height: controller.numberOfResults > 1 ? 25 : 0
                    clip: true

                    Image {
                        source: DsaResources.iconBack
                        height: parent.height
                        width: height
                        anchors {
                            left: parent.left
                            verticalCenter: parent.verticalCenter
                        }

                        MouseArea {
                            anchors {
                                fill: parent
                            }

                            onClicked: {
                                controller.prevPopup();
                            }
                        }
                    }

                    Rectangle {
                        height: parent.height
                        width: goToResults.width + resultsPositionLabel.width
                        anchors {
                            centerIn: parent
                        }
                        color: "transparent"

                        Image {
                            id: goToResults
                            source: DsaResources.iconListView
                            height: controller.numberOfResults > 1 ? 25 : 0
                            width: height
                            anchors {
                                left: parent.left
                            }

                            MouseArea {
                                anchors {
                                    fill: parent
                                }

                                onClicked: {
                                    panelState = panelStateResults;
                                }
                            }
                        }

                        Label {
                            id: resultsPositionLabel
                            text: controller.resultPositionLabel
                            anchors {
                                right: parent.right
                                verticalCenter: parent.verticalCenter
                            }
                        }
                    }

                    Image {
                        source: DsaResources.iconBack
                        rotation: 180
                        height: parent.height
                        width: height
                        anchors {
                            right: parent.right
                            verticalCenter: parent.verticalCenter
                        }

                        MouseArea {
                            anchors {
                                fill: parent
                            }

                            onClicked: {
                                controller.nextPopup();
                            }
                        }
                    }
                }
            }
        }
    }
}
