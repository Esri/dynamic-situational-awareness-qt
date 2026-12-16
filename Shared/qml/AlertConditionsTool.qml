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
    id: manageAlertsRoot
    clip: true
    title: qsTr("Alert Conditions")

    property bool isMobile
    property alias pickMode: toolController.pickMode
    property bool  toolActive: toolController.active
    property real scaleFactor: (Screen.logicalPixelDensity * 25.4) / (Qt.platform.os === "windows" || Qt.platform.os === "linux" ? 96 : 72)

    AlertConditionsController {
        id: toolController
        active: isMobile ? (manageAlertsRoot.visible || pickMode) : manageAlertsRoot.visible

        onActiveChanged: {
            if (!active && manageAlertsRoot.visible)
                manageAlertsRoot.visible = false;
        }
    }

    ListView {
        id: conditionsList
        property string currentName
        property int currentLevel
        clip: true
        anchors {
            margins: 8 * scaleFactor
            top: titleBar.bottom
            bottom: createNewConditionButton.top
            left: parent.left
            right: parent.right
        }
        highlight: Rectangle {
            radius: 5 * scaleFactor
            color: C.Calcite.brand
            opacity: 0.5
        }
        highlightFollowsCurrentItem: isMobile
        highlightMoveVelocity: 10000
        interactive: true
        model: toolController.conditionsList
        currentIndex: -1
        spacing: 8 * scaleFactor

        delegate: ItemDelegate {
            id: conditionDelegate
            width: conditionsList.width
            readonly property real headerHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                                                          implicitContentHeight + 2 * topPadding,
                                                          conditionCheckBox.implicitHeight,
                                                          menuButton.height)
            readonly property real descriptionHeight: descriptionLabel.text.length > 0
                                                       ? descriptionLabel.implicitHeight + topPadding : 0
            height: headerHeight + descriptionHeight
            leftPadding: conditionCheckBox.x + conditionCheckBox.width + spacing
            rightPadding: menuButton.width + menuButton.anchors.rightMargin + padding
            bottomPadding: topPadding + descriptionHeight
            indicator: null
            text: conditionName
            icon.color: "transparent"
            icon.source: level === 1 ?
                          DsaResources.iconAlertLow
                        : ( level === 2 ? DsaResources.iconAlertModerate
                                        : ( level === 3 ? DsaResources.iconAlertHigh
                                                        : level === 4 ? DsaResources.iconAlertCritical
                                                                      : "") )
            onClicked: conditionEnabled = !conditionEnabled

            CheckBox {
                id: conditionCheckBox
                x: parent.padding
                anchors.verticalCenter: conditionDelegate.contentItem.verticalCenter
                checked: conditionEnabled
                onClicked: conditionEnabled = checked
            }

            Image {
                id: menuButton
                anchors {
                    right: parent.right
                    verticalCenter: conditionDelegate.contentItem.verticalCenter
                    margins: 5 * scaleFactor
                }
                rotation: 90
                source: DsaResources.iconMenu
                height: 32 * scaleFactor
                width: height

                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        conditionsList.currentIndex = index;
                        if (!isMobile) {
                            conditionMenu.open();
                        } else {
                            if (mobileMenu.isOpen) {
                                mobileMenu.close();
                            } else {
                                conditionsList.currentLevel = level;
                                conditionsList.currentName = conditionName;
                                mobileMenu.open();
                            }
                        }
                    }
                }

                // Menu for Vehicle
                Menu {
                    id: conditionMenu
                    width: 125 * scaleFactor

                    background: Rectangle {
                        color: C.Calcite.foreground1
                    }   

                    MenuItem {
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        text: "Edit"
                        onTriggered: {
                            conditionMenu.close();
                            editMenu.open();
                        }
                    }

                    MenuItem {
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        text: "Delete"
                        onTriggered: {
                            conditionMenu.close();
                            toolController.removeConditionAt(index);
                        }
                    }
                }
            }

            Label {
                id: descriptionLabel
                anchors {
                    left: parent.left
                    leftMargin: conditionDelegate.leftPadding
                                + (conditionDelegate.icon.source.toString() !== ""
                                   ? conditionDelegate.icon.width + conditionDelegate.spacing : 0)
                    right: parent.right
                    rightMargin: conditionDelegate.padding
                    top: parent.top
                    topMargin: conditionDelegate.headerHeight
                }
                text: description
                wrapMode: Text.WrapAtWordBoundaryOrAnywhere
                font {
                    pixelSize: DsaStyles.toolFontPixelSize * scaleFactor
                    family: DsaStyles.fontFamily
                }
            }

            Menu {
                id: editMenu
                width: parent.width

                background: Rectangle {
                    color: C.Calcite.foreground1
                }

                Column {
                    anchors.margins: 10 * scaleFactor
                    width: parent.width
                    spacing: 10 * scaleFactor
                    leftPadding: 10 * scaleFactor
                    property bool nameAlreadyInUse: toolController.conditionAlreadyAdded(editConditionName.text)
                    property bool valid: editConditionName.length > 0 && !nameAlreadyInUse

                    ComboBox {
                        id: editLevelBox
                        width: parent.width * 0.9
                        font.pixelSize: DsaStyles.toolFontPixelSize * scaleFactor
                        textRole: "display"
                        model: toolController.levelNames

                        currentIndex: level - 1
                    }

                    TextField {
                        id: editConditionName
                        font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                        width: parent.width * 0.9
                        horizontalAlignment: Text.AlignLeft
                        verticalAlignment: Text.AlignVCenter
                        text: conditionName

                        Binding on color {
                            when: editConditionName.parent.nameAlreadyInUse
                            value: C.Calcite.danger
                        }
                    }

                    Row {
                        spacing: 10 * scaleFactor

                        IconToolButton {
                            id: keepEditsButton
                            icon.source: DsaResources.iconComplete
                            enabled: parent.parent.valid
                            background.visible: highlighted

                            onClicked: {
                                editMenu.close();

                                if (conditionName !== editConditionName.text)
                                    conditionName = editConditionName.text;

                                if (level !== editLevelBox.currentIndex + 1)
                                    level = editLevelBox.currentIndex + 1;
                            }
                        }

                        IconToolButton {
                            id: cancelEditsButton
                            icon.source: DsaResources.iconClose
                            background.visible: highlighted

                            onClicked: {
                                editMenu.close();
                            }
                        }
                    }
                }
            }
        }
    }

    Menu {
        id: editMobileMenu
        width: parent.width
        y: parent.height - height

        background: Rectangle {
            color: C.Calcite.foreground1
        }

        Column {
            anchors.margins: 10 * scaleFactor
            width: parent.width
            spacing: 10 * scaleFactor
            leftPadding: 10 * scaleFactor
            property bool nameAlreadyInUseMobile: toolController.conditionAlreadyAdded(editConditionMobileName.text)
            property bool validMobile: editConditionMobileName.length > 0 && !nameAlreadyInUseMobile

            ComboBox {
                id: editLevelMobileBox
                width: parent.width * 0.9
                font.pixelSize: DsaStyles.toolFontPixelSize * scaleFactor
                textRole: "display"
                model: toolController.levelNames

                currentIndex: conditionsList.currentLevel - 1
            }

            TextField {
                id: editConditionMobileName
                font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                width: parent.width * 0.9
                horizontalAlignment: Text.AlignLeft
                verticalAlignment: Text.AlignVCenter
                text: conditionsList.currentName

                Binding on color {
                    when: editConditionMobileName.parent.nameAlreadyInUseMobile
                    value: C.Calcite.danger
                }
            }

            Row {
                spacing: 10 * scaleFactor

                IconToolButton {
                    icon.source: DsaResources.iconComplete
                    enabled: parent.parent.validMobile
                    background.visible: highlighted

                    onClicked: {
                        if (conditionsList.currentName !== editConditionMobileName.text)
                            toolController.updateConditionName(conditionsList.currentIndex, editConditionMobileName.text);

                        if (conditionsList.currentLevel !== editLevelMobileBox.currentIndex + 1)
                            toolController.updateConditionLevel(conditionsList.currentIndex, editLevelMobileBox.currentIndex + 1);

                        editMobileMenu.close();
                        conditionsList.currentIndex = -1;
                    }
                }

                IconToolButton {
                    icon.source: DsaResources.iconClose
                    background.visible: highlighted

                    onClicked: {
                        editMobileMenu.close();
                        conditionsList.currentIndex = -1;
                    }
                }
            }
        }
    }

    Button {
        id: createNewConditionButton
        anchors {
            bottom: parent.bottom
            horizontalCenter: parent.horizontalCenter
            margins: 8 * scaleFactor
        }
        text: "Create new"

        onClicked: {
            createNewWizard.visible = true;
        }
    }

    Item {
        id: mobileMenu
        property bool isOpen: y === manageAlertsRoot.y + manageAlertsRoot.height - height
        property int closedY: manageAlertsRoot.y + manageAlertsRoot.height
        property int openY: manageAlertsRoot.y + manageAlertsRoot.height - height - anchors.margins
        anchors {
            left: parent.left
            right: parent.right
            margins: 5 * scaleFactor
        }
        height: manageAlertsRoot.height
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

            conditionsList.highlightFollowsCurrentItem = true;
            animateVertical.from = closedY;
            animateVertical.to = openY;
            animateVertical.start();
        }

        function close(reset) {
            if (y === closedY)
                return;

            conditionsList.highlightFollowsCurrentItem = false;
            animateVertical.from = openY;
            animateVertical.to = closedY;
            animateVertical.start();
            if (reset)
              conditionsList.currentIndex = -1;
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
                text: "Edit"
                onTriggered: {
                    editMobileMenu.open();
                    mobileMenu.close(false);
                }
            }

            MenuItem {
                font.pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
                width: parent.width
                text: "Delete"
                onTriggered: {
                    toolController.removeConditionAt(conditionsList.currentIndex);
                    mobileMenu.close(true);
                }
            }
        }
    }

    Label {
        anchors {
            left: parent.left
            right: parent.right
            top: titleBar.bottom
            margins: 15 * scaleFactor
        }
        visible: conditionsList.count === 0
        text: "No Conditions.\n\nSelect 'Create New' to set up alert queries."
        horizontalAlignment: Text.AlignHCenter
        font {
            pixelSize: DsaStyles.bodyFontPixelSize * scaleFactor
            family: DsaStyles.fontFamily
        }
    }

    AlertConditionsWizard {
        id: createNewWizard
        visible:  false
        anchors.fill: parent
    }
}
