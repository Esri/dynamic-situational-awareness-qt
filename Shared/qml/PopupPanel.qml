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
    property bool showingPopup: (controller.popup && panelState === panelStatePopup)

    signal closed();

    IdentifyController {
        id: controller

        onResultsChanged: {
            if (numberOfResults > 0) {
                root.visible = true;
                root.collapsed = false;
                panelState = numberOfResults > 1 ? panelStateResults : panelStatePopup;
            }
        }
    }

    // OVERALL CONTAINER TO FILL THE ENTIRE PANEL ITEM AREA
    Rectangle {
        color: Material.primaryColor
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
            height: 40 * scaleFactor
            color: Material.primaryColor
            width: parent.width
            anchors {
                top: parent.top
            }

            // EXPAND COLLAPSE BUTTON
            Image {
                source: DsaResources.iconBack
                rotation: root.collapsed ? 180 : 270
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

                Behavior on rotation {
                    NumberAnimation {
                        duration: 100
                    }
                }
            }

            // IDENTIFY RESULTS LABEL
            Label {
                id: lblBannerMain
                anchors {
                    centerIn: parent
                    leftMargin: 12 * scaleFactor
                    rightMargin: 12 * scaleFactor
                }
                text: "Identify Results"
                color: Material.foreground
                font.pixelSize: DsaStyles.titleFontPixelSize * scaleFactor
                elide: Text.ElideRight
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            // CLOSE BUTTON
            Image {
                source: DsaResources.iconClose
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
                        closed();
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
            color: Material.background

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
                    border.color: Material.foreground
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
                            color: Material.background
                            height: layerRoot.expanded ? btnLayerResultExpander.height + resultLayerArea.height : btnLayerResultExpander.height
                            clip: true

                            Image {
                                id: btnLayerResultExpander
                                source: DsaResources.iconBack
                                rotation: layerRoot.expanded ? 270 : 180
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
                                color: Material.foreground

                                MouseArea {
                                    anchors {
                                        fill: parent
                                    }

                                    onClicked: {
                                        layerRoot.expanded = !layerRoot.expanded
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
                                        color: Material.background
                                        width: resultsList.width
                                        height: featureRoot.expanded ? btnFeatureResultExpander.height + resultFeatureArea.height : btnFeatureResultExpander.height
                                        Image {
                                            id: btnFeatureResultExpander
                                            source: DsaResources.iconBack
                                            rotation: featureRoot.expanded ? 270 : 180
                                            visible: subFeatureResultCount > 0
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


                                        Rectangle {
                                            id: rectLiveIndicator
                                            width: visible ? 8.0 * scaleFactor : 0.0
                                            height: width
                                            radius: width / 2.0
                                            color: "#30D158"
                                            opacity: 0.0
                                            visible: canHaveSubFeatureResults
                                            anchors {
                                                left: btnFeatureResultExpander.right
                                                verticalCenter: lblFeatureResultTitle.verticalCenter
                                            }

                                            SequentialAnimation {
                                                running: true
                                                NumberAnimation {
                                                    target: rectLiveIndicator
                                                    properties: "opacity"
                                                    from: 0.0
                                                    to: 1.0
                                                    duration: 250
                                                }
                                                NumberAnimation {
                                                    target: rectLiveIndicator
                                                    properties: "opacity"
                                                    from: 1.0
                                                    to: 0.0
                                                    duration: 1000
                                                }
                                                loops: Animation.Infinite
                                            }
                                        }

                                        Label {
                                            id: lblFeatureResultTitle
                                            text: title
                                            anchors {
                                                left: rectLiveIndicator.right
                                                leftMargin: 4
                                            }
                                            color: Material.foreground

                                            MouseArea {
                                                anchors {
                                                    fill: parent
                                                }

                                                onClicked: {
                                                    panelState = panelStatePopup
                                                    controller.showPopup(position)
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
                                                    color: Material.background

                                                    Label {
                                                        text: timestamp
                                                        color: Material.foreground
                                                        font.italic: true
                                                        anchors {
                                                            left: parent.left
                                                            leftMargin: 2
                                                            rightMargin: 2
                                                            bottomMargin: 2
                                                        }

                                                        MouseArea {
                                                            anchors {
                                                                fill: parent
                                                            }

                                                            onClicked: {
                                                                panelState = panelStatePopup
                                                                controller.showPopup(position);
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
                    color: Material.background
                    height: resultsFrameLabelText.implicitHeight
                    width: resultsFrameLabelText.implicitWidth + 10
                    Label {
                        id: resultsFrameLabelText
                        text: "Results (" + controller.numberOfResults + ")"
                        color: Material.foreground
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
                color: Material.primaryColor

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
                        topMargin: 1
                        bottomMargin: 1
                        top: resultHeader.bottom
                        bottom: resultNavigation.top
                    }
                    width: parent.width
                    popup: controller.popup

                    closeCallback: null
                }

                Rectangle {
                    id: resultNavigation
                    anchors {
                        bottom: parent.bottom
                        left: parent.left
                        right: parent.right
                        margins: 5
                    }
                    color: Material.primaryColor
                    height: controller.numberOfResults > 1 ? 35 : 0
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
                        width: goToResults.implicitWidth + resultsPositionLabel.implicitWidth
                        anchors {
                            centerIn: parent
                        }
                        color: Material.backgroundColor
                        border.color: Material.accentColor
                        border.width: 1

                        Image {
                            id: goToResults
                            source: DsaResources.iconListView
                            height: controller.numberOfResults > 1 ? 35 : 0
                            width: height
                            anchors {
                                left: parent.left
                                leftMargin: 5
                                topMargin: 10
                                bottomMargin: 10
                            }
                        }

                        Label {
                            id: resultsPositionLabel
                            text: controller.resultPositionLabel
                            font.pixelSize: DsaStyles.secondaryTitleFontPixelSize * scaleFactor
                            anchors {
                                right: parent.right
                                verticalCenter: parent.verticalCenter
                                rightMargin: 5
                                topMargin: 10
                                bottomMargin: 10
                            }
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
