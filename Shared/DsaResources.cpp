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

// PCH header
#include "pch.hpp"

#include "DsaResources.h"
#include "MessageFeedConstants.h"

#include <QUrl>

namespace Dsa {

/*!
  \class Dsa::DsaResources
  \inmodule Dsa
  \inherits QObject
  \brief Helper class which presents a series of resources such as icon URLs.
 */

/*!
  \brief Constructor for a model taking an optional \a parent.
 */
DsaResources::DsaResources(QObject* parent):
  QObject(parent)
{  
}

/*!
  \brief Destructor.
 */
DsaResources::~DsaResources()
{ 
}

/*!
 * \brief Sets the string for the Maps SDK version from the #define for ARCGIS_MAPS_SDK_VERSION in main.cpp
 */
void DsaResources::setArcGISMapsSDKVersion(const char* arcGISMapsSDKVersion)
{
  m_arcGISMapsSDKVersion = QString(arcGISMapsSDKVersion);
  emit arcGISMapsSDKVersionChanged();
}

QStringList DsaResources::trackDisplayColors()
{
  return MessageFeedConstants::MESSAGE_FEEDS_TRACK_DISPLAY_COLORS;
}

/*!
 * \brief Returns the version string of the Maps SDK that is used by the project
 */
QString DsaResources::arcGISMapsSDKVersion() const
{
  return m_arcGISMapsSDKVersion;
}

QString DsaResources::defaultConfigurationDownloadPrompt() const
{
  return QStringLiteral("App configuration data not found.\n\nDownload the default configuration data from Esri?");
}

/*!
  \brief Returns the URL to the "2D" icon.
 */
QUrl DsaResources::icon2d() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/2d-24.svg"));
}

/*!
  \brief Returns the URL to the "3D" icon.
 */
QUrl DsaResources::icon3d() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/3d-24.svg"));
}

/*!
  \brief Returns the URL to the "About Map" icon.
 */
QUrl DsaResources::iconAboutMap() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/map-information-24.svg"));
}

/*!
  \brief Returns the URL to the "Add" icon.
 */
QUrl DsaResources::iconAdd() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/plus-24.svg"));
}

/*!
  \brief Returns the URL to the "Add Layer" icon.
 */
QUrl DsaResources::iconAddLayer() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/add-layer-24.svg"));
}

/*!
  \brief Returns the URL to the "Alert" icon.
 */
QUrl DsaResources::iconAlert() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/exclamation-mark-triangle-24.svg"));
}


/*!
  \brief Returns the URL to the Critical Alert icon.
 */
QUrl DsaResources::iconAlertCritical() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/xhdpi/Alert_Critical.png"));
}

/*!
  \brief Returns the URL to the High Alert icon.
 */
QUrl DsaResources::iconAlertHigh() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/xhdpi/Alert_High.png"));
}

/*!
  \brief Returns the URL to the Low Alert icon.
 */
QUrl DsaResources::iconAlertLow() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/xhdpi/Alert_Low.png"));
}

/*!
  \brief Returns the URL to the Moderate Alert icon.
 */
QUrl DsaResources::iconAlertModerate() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/xhdpi/Alert_Moderate.png"));
}

/*!
  \brief Returns the URL to the "Alert Condition List" icon.
 */
QUrl DsaResources::iconAlertConditionList() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/list-check-24.svg"));
}

/*!
  \brief Returns the URL to the "Alert List" icon.
 */
QUrl DsaResources::iconAlertList() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/bell-24.svg"));
}

/*!
  \brief Returns the URL to the "App Logo" icon.
 */
QUrl DsaResources::iconAppLogo() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/xhdpi/applogo.png"));
}

/*!
  \brief Returns the URL to the "Browse" icon.
 */
QUrl DsaResources::iconBrowse() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/folder-open-24.svg"));
}

/*!
  \brief Returns the URL to the "Back" icon.
 */
QUrl DsaResources::iconBack() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/chevron-left-24.svg"));
}

/*!
  \brief Returns the URL to the "Choose Basemap" icon.
 */
QUrl DsaResources::iconChooseBasemap() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/basemap-24.svg"));
}

/*!
  \brief Returns the URL to the "Close" icon.
 */
QUrl DsaResources::iconClose() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/x-24.svg"));
}

/*!
  \brief Returns the URL to the "Color Palette" icon.
 */
QUrl DsaResources::iconColorPalette() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/palette-24.svg"));
}

/*!
  \brief Returns the URL to the "Complete" icon.
 */
QUrl DsaResources::iconComplete() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/check-24.svg"));
}

/*!
  \brief Returns the URL to the "Coordinate Conversion" icon.
 */
QUrl DsaResources::iconCoordinateConversion() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/coordinate-system-24.svg"));
}

/*!
  \brief Returns the URL to the "Create Report" icon.
 */
QUrl DsaResources::iconCreateReport() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/pencil-square-24.svg"));
}

/*!
  \brief Returns the URL to the "Current Location" icon.
 */
QUrl DsaResources::iconCurrentLocation() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/gps-on-24.svg"));
}

/*!
  \brief Returns the URL to the "Distress (Gray)" icon.
 */
QUrl DsaResources::iconDistressGray() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/xhdpi/distressIconGray.png"));
}

/*!
  \brief Returns the URL to the "Distress (Red)" icon.
 */
QUrl DsaResources::iconDistressRed() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/xhdpi/distressIconRed.png"));
}

/*!
  \brief Returns the URL to the "Download" icon.
 */
QUrl DsaResources::iconDownload() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/download-24.svg"));
}

/*!
  \brief Returns the URL to the "Draw" icon.
 */
QUrl DsaResources::iconDraw() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/pencil-24.svg"));
}

/*!
  \brief Returns the URL to the "Drawer" icon.
 */
QUrl DsaResources::iconDrawer() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/hamburger-24.svg"));
}

/*!
  \brief Returns the URL to the "Dsa Home" icon.
 */
QUrl DsaResources::iconDsaHome() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/xhdpi/dsa_home.png"));
}

/*!
  \brief Returns the URL to the "Follow Location" icon.
 */
QUrl DsaResources::iconFollowLocation() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/compass-24.svg"));
}

/*!
  \brief Returns the URL to the "Follow Location (North Up)" icon.
 */
QUrl DsaResources::iconFollowLocationNorthUp() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/compass-north-circle-24.svg"));
}

/*!
  \brief Returns the URL to the "Follow Location (Off)" icon.
 */
QUrl DsaResources::iconFollowLocationOff() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/gps-off-24.svg"));
}

/*!
  \brief Returns the URL to the "GPS" icon.
 */
QUrl DsaResources::iconGps() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/gps-on-24.svg"));
}

/*!
  \brief Returns the URL to the "GPS (Off)" icon.
 */
QUrl DsaResources::iconGpsOff() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/gps-off-24.svg"));
}

/*!
  \brief Returns the URL to the "Home" icon.
 */
QUrl DsaResources::iconHome() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/home-24.svg"));
}

/*!
  \brief Returns the URL to the "KML" icon.
 */
QUrl DsaResources::iconKml() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/layer-kml-24.svg"));
}

/*!
  \brief Returns the URL to the "Layers" icon.
 */
QUrl DsaResources::iconLayers() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/layers-24.svg"));
}

/*!
  \brief Returns the URL to the "Line Width" icon.
 */
QUrl DsaResources::iconLineWidth() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/line-solid-24.svg"));
}

/*!
  \brief Returns the URL to the "List View" icon.
 */
QUrl DsaResources::iconListView() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/list-24.svg"));
}

/*!
  \brief Returns the URL to the "Map" icon.
 */
QUrl DsaResources::iconMap() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/map-24.svg"));
}

/*!
  \brief Returns the URL to the "Menu" icon.
 */
QUrl DsaResources::iconMenu() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/ellipsis-24.svg"));
}

/*!
  \brief Returns the URL to the "Messages" icon.
 */
QUrl DsaResources::iconMessages() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/rss-24.svg"));
}

/*!
  \brief Returns the URL to the "Pin" icon.
 */
QUrl DsaResources::iconPin() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/pin-24.svg"));
}

/*!
  \brief Returns the URL to the "Point" icon.
 */
QUrl DsaResources::iconPoint() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/layer-points-24.svg"));
}

/*!
  \brief Returns the URL to the "Polygon" icon.
 */
QUrl DsaResources::iconPolygon() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/layer-polygon-24.svg"));
}

/*!
  \brief Returns the URL to the "Polyline" icon.
 */
QUrl DsaResources::iconPolyline() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/layer-line-24.svg"));
}

/*!
  \brief Returns the URL to the "Raster" icon.
 */
QUrl DsaResources::iconRaster() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/image-layer-24.svg"));
}

/*!
  \brief Returns the URL to the "Remove" icon.
 */
QUrl DsaResources::iconRemove() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/minus-24.svg"));
}

/*!
  \brief Returns the URL to the "Report" icon.
 */
QUrl DsaResources::iconReport() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/file-report-24.svg"));
}

/*!
  \brief Returns the URL to the "Rotate" icon.
 */
QUrl DsaResources::iconRotate() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/rotate-24.svg"));
}

/*!
  \brief Returns the URL to the "Save" icon.
 */
QUrl DsaResources::iconSave() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/save-24.svg"));
}

/*!
  \brief Returns the URL to the "Scene Layer" icon.
 */
QUrl DsaResources::iconSceneLayer() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/layer-3d-24.svg"));
}

/*!
  \brief Returns the URL to the "Send Map" icon.
 */
QUrl DsaResources::iconSendMap() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/share-24.svg"));
}

/*!
  \brief Returns the URL to the "Settings" icon.
 */
QUrl DsaResources::iconSettings() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/gear-24.svg"));
}

/*!
  \brief Returns the URL to the "Sketch" icon.
 */
QUrl DsaResources::iconSketch() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/freehand-24.svg"));
}

/*!
  \brief Returns the URL to the "Tile Layer" icon.
 */
QUrl DsaResources::iconTileLayer() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/tile-layer-24.svg"));
}

/*!
  \brief Returns the URL to the "Tools" icon.
 */
QUrl DsaResources::iconTools() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/analysis-24.svg"));
}

/*!
  \brief Returns the URL to the "Touch" icon.
 */
QUrl DsaResources::iconTouch() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/touch-24.svg"));
}

/*!
  \brief Returns the URL to the "Trash" icon.
 */
QUrl DsaResources::iconTrash() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/trash-24.svg"));
}

/*!
  \brief Returns the URL to the "Viewshed" icon.
 */
QUrl DsaResources::iconViewshed() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/viewshed-24.svg"));
}

/*!
  \brief Returns the URL to the "Zoom To" icon.
 */
QUrl DsaResources::iconZoomTo() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/layer-zoom-to-24.svg"));
}

/*!
  \brief Returns the URL to the "Line Of Sight" icon.
 */
QUrl DsaResources::iconLineOfSight() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/line-of-sight-24.svg"));
}

/*!
  \brief Returns the URL to the "Open Scene" icon.
 */
QUrl DsaResources::iconOpenScene() const
{
  return QUrl(QStringLiteral("qrc:/Resources/icons/calcite/package-24.svg"));
}

} // Dsa
