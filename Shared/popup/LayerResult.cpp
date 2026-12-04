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

#include "LayerResult.h"

// Std
#include <utility>

namespace Dsa
{

  LayerResult::LayerResult(QString layerName) :
    m_layerName(std::move(layerName))
  {
    m_featureResults = std::make_shared<FeatureResultListModel>();
  }

  FeatureResultListModel* LayerResult::features() const
  {
    return m_featureResults.get();
  }

  QString LayerResult::layerName() const
  {
    return m_layerName;
  }

} // namespace Dsa
