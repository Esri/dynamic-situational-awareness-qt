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

#include "LayerResultListModel.h"

// DSA
#include "LayerResult.h"
#include "FeatureResultListModel.h"

namespace Dsa
{
  LayerResultListModel::LayerResultListModel(QObject* parent) :
    QAbstractListModel(parent)
  {
    m_roles.emplace(LayerResultListRoles::LayerName, "layerName");
    m_roles.emplace(LayerResultListRoles::FeatureResultCount, "featureResultCount");
  }

  LayerResultListModel::~LayerResultListModel()
  {
    qDeleteAll(m_items);
  }

  int LayerResultListModel::rowCount(const QModelIndex&) const
  {
    return count();
  }

  QVariant LayerResultListModel::data(const QModelIndex& index, int role) const
  {
    if (index.row() < 0 || index.row() > count() - 1)
    {
      return {};
    }

    const LayerResult* item = m_items.at(index.row());
    switch (role)
    {
      case LayerResultListRoles::LayerName:
        return item->layerName();

      case LayerResultListRoles::FeatureResultCount:
        return item->features()->count();

      default:
        return {};
    }
  }

  int LayerResultListModel::count() const
  {
    return static_cast<int>(m_items.size());
  }

  void LayerResultListModel::addFeatureResultForLayer(const QString& layerName, const QString& featureTitle)
  {
    for (LayerResult* layerResult : m_items)
    {
      if (layerResult->layerName() == layerName)
      {
        layerResult->features()->addFeatureResult(featureTitle);
        emit dataChanged();
        return;
      }
    }

    const int s = count();
    beginInsertRows({}, s, s);
    auto* newLayerResult = new LayerResult(layerName, this);
    newLayerResult->features()->addFeatureResult(featureTitle);
    m_items.push_back(newLayerResult);
    endInsertRows();
  }

  void LayerResultListModel::addSubFeatureResultForFeature(const QString& layerName, const QString& featureTitle, const QString& subFeatureTimeStamp)
  {
  }

  QAbstractListModel* LayerResultListModel::features(int index)
  {
    if (index < count())
    {
      return m_items.at(index)->features();
    }
    return nullptr;
  }

  QHash<int, QByteArray> LayerResultListModel::roleNames() const
  {
    return m_roles;
  }
} // namespace Dsa
