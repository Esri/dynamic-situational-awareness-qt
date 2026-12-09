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

#include "SubFeatureResultListModel.h"

// DSA
#include "SubFeatureResult.h"
// C++ API
#include "Popup.h"

using namespace Esri::ArcGISRuntime;

namespace Dsa
{

  SubFeatureResultListModel::SubFeatureResultListModel(QObject* parent) :
    QAbstractListModel(parent)
  {
    m_roles.emplace(SubFeatureListRoles::TimeStamp, "timestamp");
    m_roles.emplace(SubFeatureListRoles::Position, "position");
  }

  int SubFeatureResultListModel::rowCount(const QModelIndex&) const
  {
    return count();
  }

  QVariant SubFeatureResultListModel::data(const QModelIndex& index, int role) const
  {
    if (index.row() < 0 || index.row() > count() - 1)
    {
      return {};
    }

    const SubFeatureResult& item = m_items.at(index.row());
    switch (role)
    {
      case SubFeatureListRoles::TimeStamp:
        return item.timestamp();

      case SubFeatureListRoles::Position:
        return item.position();

      default:
        return {};
    }
  }

  bool SubFeatureResultListModel::setData(const QModelIndex& index, const QVariant& value, int role)
  {
    if (!index.isValid() || index.row() < 0 || index.row() > count() - 1)
    {
      return false;
    }

    SubFeatureResult& item = m_items.at(index.row());
    bool ok = false;
    switch (role)
    {
      case SubFeatureListRoles::Position:
        if (int newPosition = value.toInt(&ok); ok)
        {
          item.setPosition(newPosition);
          return true;
        }

        return false;

      case SubFeatureListRoles::TimeStamp:
      default:
        return false;
    }
  }

  int SubFeatureResultListModel::count() const
  {
    return static_cast<int>(m_items.size());
  }

  Popup* SubFeatureResultListModel::popup(int index) const
  {
    if (index < 0 && index > count() - 1)
    {
      return nullptr;
    }

    return m_items.at(index).popup();
  }

  void SubFeatureResultListModel::addSubFeature(Popup* popup, const QString& timestamp)
  {
    const int currentCount = count();
    beginInsertRows({}, currentCount, currentCount);
    m_items.emplace_back(popup, timestamp);
    endInsertRows();
  }

  QHash<int, QByteArray> SubFeatureResultListModel::roleNames() const
  {
    return m_roles;
  }

} // namespace Dsa
