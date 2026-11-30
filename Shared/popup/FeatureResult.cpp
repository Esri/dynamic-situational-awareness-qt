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

#include "SubFeatureResultListModel.h"

// Std
#include <utility>

namespace Dsa
{

  FeatureResult::FeatureResult(QString title, QObject* parent) :
    QObject(parent),
    m_title(std::move(title)),
    m_subFeatures(new SubFeatureResultListModel(this))
  {
  }

  FeatureResult::~FeatureResult()
  {
    delete m_subFeatures;
  }

  QString FeatureResult::title() const
  {
    return m_title;
  }

  SubFeatureResultListModel* FeatureResult::subFeatures() const
  {
    return m_subFeatures;
  }

} // namespace Dsa
