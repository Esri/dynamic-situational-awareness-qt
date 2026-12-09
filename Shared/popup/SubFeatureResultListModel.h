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

#ifndef SUBFEATURELISTMODEL_H
#define SUBFEATURELISTMODEL_H

// DSA
#include "SubFeatureResult.h"
// Qt
#include <QAbstractListModel>
#include <QByteArray>
#include <QModelIndex>
#include <QString>
#include <QVariant>
// Std
#include <vector>

namespace Esri::ArcGISRuntime
{
  class Popup;
}

namespace Dsa
{

  class SubFeatureResultListModel : public QAbstractListModel
  {
    Q_OBJECT

  public:
    enum SubFeatureListRoles
    {
      TimeStamp = Qt::UserRole + 1,
      Position = Qt::UserRole + 2,
    };

    explicit SubFeatureResultListModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = {}) const override;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role) override;

    int count() const;
    Esri::ArcGISRuntime::Popup* popup(int index) const;

    void addSubFeature(Esri::ArcGISRuntime::Popup* popup, const QString& timestamp);

  protected:
    QHash<int, QByteArray> roleNames() const override;

  private:
    std::vector<SubFeatureResult> m_items;
    QHash<int, QByteArray> m_roles;
  };

} // namespace Dsa

#endif // SUBFEATURELISTMODEL_H
