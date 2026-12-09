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

#include "SubFeatureResult.h"

// C++ API
#include "Popup.h"
// Std
#include <utility>

using namespace Esri::ArcGISRuntime;

namespace Dsa
{

  SubFeatureResult::SubFeatureResult(Popup* popup, QString timestamp) :
    m_popup(popup),
    m_timestamp(std::move(timestamp))
  {
  }

  Esri::ArcGISRuntime::Popup* SubFeatureResult::popup() const
  {
    return m_popup;
  }

  QString SubFeatureResult::timestamp() const
  {
    return m_timestamp;
  }

  int SubFeatureResult::position() const
  {
    return m_position;
  }

  void SubFeatureResult::setPosition(int position)
  {
    m_position = position;
  }

} // namespace Dsa
