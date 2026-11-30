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

#ifndef FEATURERESULT_H
#define FEATURERESULT_H

// Qt
#include <QObject>
#include <QString>

Q_MOC_INCLUDE("SubFeatureResultListModel.h")

namespace Dsa
{
  class SubFeatureResultListModel;

  class FeatureResult : public QObject
  {
    Q_OBJECT

    Q_PROPERTY(SubFeatureResultListModel* subFeatures READ subFeatures NOTIFY subFeaturesChanged)

  public:
    FeatureResult(QString title, QObject* parent = nullptr);
    ~FeatureResult();

    QString title() const;
    SubFeatureResultListModel* subFeatures() const;

  signals:
    void subFeaturesChanged();

  private:
    QString m_title;
    SubFeatureResultListModel* m_subFeatures;
  };

} // namespace Dsa

#endif // FEATURERESULT_H
