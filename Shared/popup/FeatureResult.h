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
#include <QString>
#include "SubFeatureResultListModel.h"

namespace Dsa
{

  class FeatureResult
  {
  public:
    FeatureResult(QString title, bool canHaveSubFeatureResults = false);

    QString title() const;
    bool canHaveSubFeatureResults() const;
    SubFeatureResultListModel* subFeatures() const;

  private:
    QString m_title;
    bool m_canHaveSubFeatureResults = false;
    std::shared_ptr<SubFeatureResultListModel> m_subFeatures;
  };

} // namespace Dsa

#endif // FEATURERESULT_H
