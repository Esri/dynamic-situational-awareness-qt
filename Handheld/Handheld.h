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

#ifndef HANDHELD_H
#define HANDHELD_H

// Qt headers
#include <QMarginsF>
#include <QQuickItem>

namespace Esri::ArcGISRuntime {
  class SceneQuickView;
}

namespace Dsa {

class DsaController;

namespace Handheld {

class Handheld : public QQuickItem
{
  Q_OBJECT

public:
  Handheld(QQuickItem* parent = nullptr);
  ~Handheld();

  Q_PROPERTY(qreal marginLeft READ marginLeft NOTIFY marginsChanged)
  Q_PROPERTY(qreal marginTop READ marginTop NOTIFY marginsChanged)
  Q_PROPERTY(qreal marginRight READ marginRight NOTIFY marginsChanged)
  Q_PROPERTY(qreal marginBottom READ marginBottom NOTIFY marginsChanged)

  void componentComplete() override;
  Q_INVOKABLE void resetToDefaultScene();

signals:
  void errorOccurred(const QString& message, const QString& additionalMessage);
  void marginsChanged();

private:
  Esri::ArcGISRuntime::SceneQuickView*    m_sceneView = nullptr;
  DsaController*                          m_controller = nullptr;
  QMarginsF m_adjustedMargins{0, 0, 0, 0};
  QMetaObject::Connection m_adjustedMarginsChangedConnection;
  void adjustMargins(Qt::ScreenOrientation orientation = Qt::ScreenOrientation::PrimaryOrientation);

  qreal marginLeft() const;
  qreal marginTop() const;
  qreal marginRight() const;
  qreal marginBottom() const;
};

} // Handheld
} // Dsa

#endif // HANDHELD_H
