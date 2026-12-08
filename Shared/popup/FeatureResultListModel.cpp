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

#include "FeatureResultListModel.h"

// DSA
#include "FeatureResult.h"
#include "SubFeatureResultListModel.h"

namespace Dsa
{

  FeatureResultListModel::FeatureResultListModel(QObject* parent) :
    QAbstractListModel(parent)
  {
    m_roles.emplace(FeatureResultListRoles::Title, "title");
    m_roles.emplace(FeatureResultListRoles::CanHaveSubFeatureResults, "canHaveSubFeatureResults");
    m_roles.emplace(FeatureResultListRoles::SubFeatureResultCount, "subFeatureResultCount");
  }

  int FeatureResultListModel::rowCount(const QModelIndex&) const
  {
    return count();
  }

  QVariant FeatureResultListModel::data(const QModelIndex& index, int role) const
  {
    if (index.row() < 0 || index.row() > count() - 1)
    {
      return {};
    }

    const FeatureResult& item = m_items.at(index.row());
    switch (role)
    {
      case FeatureResultListRoles::Title:
        return item.title();

      case FeatureResultListRoles::CanHaveSubFeatureResults:
        return item.canHaveSubFeatureResults();

      case FeatureResultListRoles::SubFeatureResultCount:
        return item.subFeatures()->count();

      default:
        return {};
    }
  }

  int FeatureResultListModel::count() const
  {
    return static_cast<int>(m_items.size());
  }

  void FeatureResultListModel::addFeatureResult(const QString& title, bool canHaveSubFeatureResults)
  {
    // if a dynamic entity observation is encountered before the entity itself
    // the layer result will already have the feature result so it should not be added
    const int itemCount = count();
    if (canHaveSubFeatureResults)
    {
      for (int i = 0; i < itemCount; ++i)
      {
        FeatureResult& featureResult = m_items.at(i);
        if (featureResult.title() == title)
        {
          return;
        }
      }
    }

    beginInsertRows({}, itemCount, itemCount);
    m_items.emplace_back(title, canHaveSubFeatureResults);
    endInsertRows();
  }

  void FeatureResultListModel::addSubFeatureResultForFeature(const QString& title, const QString& timestamp)
  {
    const int itemCount = count();
    for (int i = 0; i < itemCount; ++i)
    {
      FeatureResult& featureResult = m_items.at(i);
      if (featureResult.title() == title)
      {
        featureResult.subFeatures()->addSubFeature(timestamp);
        const QModelIndex loc = createIndex(i, 0);
        emit dataChanged(loc, loc);
        return;
      }
    }

    beginInsertRows({}, itemCount, itemCount);
    FeatureResult newFeatureResult{title, true};
    newFeatureResult.subFeatures()->addSubFeature(timestamp);
    m_items.push_back(newFeatureResult);
    endInsertRows();
  }

  QAbstractListModel* FeatureResultListModel::subFeatures(int index)
  {
    if (index < 0 && index > count() - 1)
    {
      return nullptr;
    }

    return m_items.at(index).subFeatures();
  }

  QHash<int, QByteArray> FeatureResultListModel::roleNames() const
  {
    return m_roles;
  }

} // namespace Dsa
