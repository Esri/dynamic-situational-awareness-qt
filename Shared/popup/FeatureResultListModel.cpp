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
// C++ API
#include "Popup.h"

using namespace Esri::ArcGISRuntime;

namespace Dsa
{

  FeatureResultListModel::FeatureResultListModel(QObject* parent) :
    QAbstractListModel(parent)
  {
    m_roles.emplace(FeatureResultListRoles::Title, "title");
    m_roles.emplace(FeatureResultListRoles::CanHaveSubFeatureResults, "canHaveSubFeatureResults");
    m_roles.emplace(FeatureResultListRoles::SubFeatureResultCount, "subFeatureResultCount");
    m_roles.emplace(FeatureResultListRoles::Position, "position");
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

      case FeatureResultListModel::Position:
        return item.position();

      default:
        return {};
    }
  }

  bool FeatureResultListModel::setData(const QModelIndex& index, const QVariant& value, int role)
  {
    if (!index.isValid() || index.row() < 0 || index.row() > count() - 1)
    {
      return {};
    }

    FeatureResult& item = m_items.at(index.row());
    bool ok = false;
    switch (role)
    {
      case FeatureResultListModel::Position:
        if (int newPosition = value.toInt(&ok); ok)
        {
          item.setPosition(newPosition);
          return true;
        }

        return false;

      case FeatureResultListRoles::Title:
      case FeatureResultListRoles::CanHaveSubFeatureResults:
      case FeatureResultListRoles::SubFeatureResultCount:
      default:
        return false;
    }
  }

  int FeatureResultListModel::count() const
  {
    return static_cast<int>(m_items.size());
  }

  Popup* FeatureResultListModel::popup(int index) const
  {
    if (index < 0 && index > count() - 1)
    {
      return nullptr;
    }

    return m_items.at(index).popup();
  }

  void FeatureResultListModel::addFeatureResult(Popup* popup, const QString& title, bool canHaveSubFeatureResults)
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
    m_items.emplace_back(popup, title, canHaveSubFeatureResults);
    endInsertRows();
  }

  void FeatureResultListModel::addSubFeatureResultForFeature(Popup* popup, const QString& title, const QString& timestamp)
  {
    const int itemCount = count();
    for (int i = 0; i < itemCount; ++i)
    {
      FeatureResult& featureResult = m_items.at(i);
      if (featureResult.title() == title)
      {
        featureResult.subFeatures()->addSubFeature(popup, timestamp);
        const QModelIndex loc = createIndex(i, 0);
        emit dataChanged(loc, loc);
        return;
      }
    }

    beginInsertRows({}, itemCount, itemCount);
    FeatureResult newFeatureResult{popup, title, true};
    newFeatureResult.subFeatures()->addSubFeature(popup, timestamp);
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
