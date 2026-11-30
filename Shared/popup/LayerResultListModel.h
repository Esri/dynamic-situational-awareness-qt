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

#ifndef LAYERRESULTLISTMODEL_H
#define LAYERRESULTLISTMODEL_H

// Qt
#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QModelIndex>
#include <QString>
#include <QVariant>
// Std
#include <vector>

namespace Dsa
{
  class LayerResult;

  class LayerResultListModel : public QAbstractListModel
  {
    Q_OBJECT

    Q_PROPERTY(int count READ count NOTIFY dataChanged);

  public:
    enum LayerResultListRoles
    {
      LayerName = Qt::UserRole + 1,
      FeatureResultCount = Qt::UserRole + 2
    };

    explicit LayerResultListModel(QObject* parent = nullptr);
    ~LayerResultListModel();

    int rowCount(const QModelIndex& parent = {}) const override;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    int count() const;

    void addFeatureResultForLayer(const QString& layerName, const QString& featureTitle);
    void addSubFeatureResultForFeature(const QString& layerName, const QString& featureTitle, const QString& subFeatureTimeStamp);

    Q_INVOKABLE QAbstractListModel* features(int index);

  signals:
    void dataChanged();

  protected:
    QHash<int, QByteArray> roleNames() const override;

  private:
    std::vector<LayerResult*> m_items;
    QHash<int, QByteArray> m_roles;
  };
} // namespace Dsa

#endif // LAYERRESULTLISTMODEL_H
