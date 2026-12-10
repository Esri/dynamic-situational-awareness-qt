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
import Esri.ArcGISRuntime.OpenSourceApps.DSA

IconToolButton {
    id: control
    property url iconSource
    property alias toolName: control.text
    property bool selected: false
    signal toolSelected()

    width: Math.max(DsaStyles.primaryIconSize * scaleFactor, implicitContentWidth)
    height: implicitContentHeight
    spacing: 2 * scaleFactor
    icon.source: iconSource
    icon.width: DsaStyles.primaryIconSize * scaleFactor * 0.75
    icon.height: DsaStyles.primaryIconSize * scaleFactor * 0.75
    display: AbstractButton.TextUnderIcon
    font.family: DsaStyles.fontFamily
    font.pixelSize: DsaStyles.toolFontPixelSize * scaleFactor
    highlighted: selected
    background.visible: selected
    onClicked: toolSelected()
}
