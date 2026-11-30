/*******************************************************************************
 *  Copyright 2012-2026 Esri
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

#ifndef LAYERRESULT_H
#define LAYERRESULT_H

// Qt
#include <QObject>
#include <QString>

Q_MOC_INCLUDE("FeatureResultListModel.h")

namespace Dsa
{
  class FeatureResultListModel;

  class LayerResult : public QObject
  {
    Q_OBJECT

    Q_PROPERTY(FeatureResultListModel* features READ features NOTIFY featuresChanged)

  public:
    LayerResult(QString layerName, QObject* parent = nullptr);
    ~LayerResult();

    QString layerName() const;
    FeatureResultListModel* features() const;

  signals:
    void featuresChanged();

  private:
    QString m_layerName;
    FeatureResultListModel* m_featureResults;
  };

} // namespace Dsa

#endif // LAYERRESULT_H
