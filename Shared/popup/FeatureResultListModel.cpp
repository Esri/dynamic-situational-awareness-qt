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
    m_roles.emplace(FeatureResultListRoles::SubFeatureResultCount, "subFeatureResultCount");
  }

  FeatureResultListModel::~FeatureResultListModel()
  {
    qDeleteAll(m_items);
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

    const FeatureResult* item = m_items.at(index.row());
    switch (role)
    {
      case FeatureResultListRoles::Title:
        return item->title();

      case FeatureResultListRoles::SubFeatureResultCount:
        return item->subFeatures()->count();

      default:
        return {};
    }
  }

  int FeatureResultListModel::count() const
  {
    return static_cast<int>(m_items.size());
  }

  void FeatureResultListModel::addFeatureResult(const QString& title)
  {
    const int s = count();
    beginInsertRows({}, s, s);
    auto* f = new FeatureResult(title, this);
    static int rotation = 0;
    for (int i = 0; i < rotation % 4; i++)
    {
      f->subFeatures()->addSubFeature(QString::number(i));
    }
    m_items.push_back(f);
    rotation++;
    endInsertRows();

    emit dataChanged();
  }

  QAbstractListModel* FeatureResultListModel::subFeatures(int index)
  {
    if (index < count())
    {
      return m_items.at(index)->subFeatures();
    }
    return nullptr;
  }

  QHash<int, QByteArray> FeatureResultListModel::roleNames() const
  {
    return m_roles;
  }

} // namespace Dsa
