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

#include "pch.hpp"

#include "FeatureResult.h"

// Std
#include <utility>

namespace Dsa
{

  FeatureResult::FeatureResult(QString title, bool canHaveSubFeatureResults) :
    m_title(std::move(title)),
    m_canHaveSubFeatureResults(canHaveSubFeatureResults)
  {
    m_subFeatures = std::make_shared<SubFeatureResultListModel>();
  }

  QString FeatureResult::title() const
  {
    return m_title;
  }

  bool FeatureResult::canHaveSubFeatureResults() const
  {
    return m_canHaveSubFeatureResults;
  }

  SubFeatureResultListModel* FeatureResult::subFeatures() const
  {
    return m_subFeatures.get();
  }

} // namespace Dsa
