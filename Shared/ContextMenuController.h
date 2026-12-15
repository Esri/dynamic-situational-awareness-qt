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

#ifndef CONTEXTMENUCONTROLLER_H
#define CONTEXTMENUCONTROLLER_H

// C++ API headers
#include "Point.h"

// Qt headers
#include <QHash>
#include <QMouseEvent>
#include <QStringListModel>

// DSA headers
#include "AbstractTool.h"

namespace Esri::ArcGISRuntime {
  class DynamicEntity;
  class DynamicEntityLayer;
  class DynamicEntityObservation;
  class Feature;
  class FeatureLayer;
  class GeoElement;
}

namespace Dsa {

  using FeatureEntityLayerVariant = std::variant<Esri::ArcGISRuntime::FeatureLayer*, Esri::ArcGISRuntime::DynamicEntityLayer*>;
  using EntityList = QList<Esri::ArcGISRuntime::DynamicEntity*>;
  using ObservationList = QList<Esri::ArcGISRuntime::DynamicEntityObservation*>;
  using FeatureList = QList<Esri::ArcGISRuntime::Feature*>;
  using LayerElementListPair = std::pair<FeatureEntityLayerVariant, std::variant<EntityList, ObservationList, FeatureList>>;
  using LayerIdPair = std::pair<FeatureEntityLayerVariant, QString>;


class ContextMenuController : public AbstractTool
{
  Q_OBJECT

  Q_PROPERTY(bool contextActive READ isContextActive WRITE setContextActive NOTIFY contextActiveChanged)
  Q_PROPERTY(QPoint contextScreenPosition READ contextScreenPosition NOTIFY contextScreenPositionChanged)
  Q_PROPERTY(QAbstractItemModel* options READ options NOTIFY optionsChanged)
  Q_PROPERTY(QString result READ result NOTIFY resultChanged)
  Q_PROPERTY(QString resultTitle READ resultTitle NOTIFY resultTitleChanged)

public:
  inline static const QString OPTION_COORDINATES = QStringLiteral("Coordinates");
  inline static const QString OPTION_ELEVATION = QStringLiteral("Elevation");
  inline static const QString OPTION_FOLLOW = QStringLiteral("Follow");
  inline static const QString OPTION_IDENTIFY = QStringLiteral("Identify");
  inline static const QString OPTION_LINE_OF_SIGHT = QStringLiteral("Line of sight");
  inline static const QString OPTION_ZOOM_TO = QStringLiteral("Zoom to");
  inline static const QString OPTION_VIEWSHED = QStringLiteral("Viewshed");
  inline static const QString OPTION_OBSERVATION_REPORT = QStringLiteral("Observation");

  explicit ContextMenuController(QObject* parent = nullptr);
  ~ContextMenuController();

  QString toolName() const override;

  bool isContextActive() const;
  void setContextActive(bool contexActive);

  QPoint contextScreenPosition() const;
  void setContextScreenPosition(const QPoint& contextScreenPosition);

  QStringListModel* options() const;

  Q_INVOKABLE void selectOption(const QString& option);
  Q_INVOKABLE void clearSelection();

  QString result() const;
  QString resultTitle() const;

  Esri::ArcGISRuntime::Point contextLocation() const;
  void setContextLocation(const Esri::ArcGISRuntime::Point& location);

signals:
  void contextActiveChanged();
  void contextScreenPositionChanged();
  void optionsChanged();
  void resultChanged();
  void resultTitleChanged();

private slots:
  void onMousePressedAndHeld(QMouseEvent& event);

private:
  void addOption(const QString& option);
  void clearOptions();
  void setResult(const QString& result);
  void setResultTitle(const QString& resultTitle);
  void processGeoElements();
  void invokeIdentifyOnGeoView();

  bool m_contextActive = false;
  QPoint m_contextScreenPosition{0, 0};
  QStringListModel* m_options;
  QString m_result;
  QString m_resultTitle;
  Esri::ArcGISRuntime::Point m_contextLocation;
  Esri::ArcGISRuntime::Point m_contextBaseSurfaceLocation;
  QHash<QString, QList<Esri::ArcGISRuntime::GeoElement*>> m_contextGeoElements;
  QMetaObject::Connection m_messageFeedsControllerConnection;
  std::vector<LayerElementListPair> m_layerSelectionsNew;
  std::vector<LayerIdPair> m_layerSelectionsPrevious;
};

} // Dsa

#endif // CONTEXTMENUCONTROLLER_H
