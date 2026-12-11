/*******************************************************************************
 *  Copyright 2012-2018 Esri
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

// PCH header
#include "pch.hpp"

#include "IdentifyController.h"

// C++ API
#include "AttributeListModel.h"
#include "CalloutData.h"
#include "DynamicEntity.h"
#include "DynamicEntityObservation.h"
#include "FieldsPopupElement.h"
#include "GeoElement.h"
#include "GeoView.h"
#include "Popup.h"
#include "PopupDefinition.h"
#include "PopupElement.h"
#include "PopupExpression.h"
#include "PopupField.h"
#include "PopupFieldFormat.h"
#include "PopupFieldListModel.h"
#include "PopupTypes.h"
#include "Renderer.h"
#include "Symbol.h"
// DSA
#include "GeoElementUtils.h"
#include "LayerResultListModel.h"
#include "MessageFeed.h"
#include "MessageFeedConstants.h"
#include "MessageFeedListModel.h"
#include "MessageFeedsController.h"
#include "MessagesOverlay.h"
#include "ToolManager.h"
#include "ToolResourceProvider.h"
// Qt
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

using namespace Esri::ArcGISRuntime;

// TODO: placeholder method for getting a label in the results view
static QString getTitleForGeoElement(GeoElement* ge)
{
  if (!ge || ge->attributes() == nullptr || ge->attributes()->isEmpty())
  {
    return {};
  }

  static const QStringList preferredAttrNames{"name", "uniquedesignation", "type", "objectid", "fid", "id", "_id", "band_0"};
  for (const QString& s : preferredAttrNames)
  {
    if (ge->attributes()->containsAttribute(s))
    {
      // for rasters, indicate a pixel value from the first band
      if (s == "band_0")
      {
        return QString{"PixelValue = %1"}.arg(ge->attributes()->attributeValue(s).toString());
      }

      // otherwise just return the value itself
      return ge->attributes()->attributeValue(s).toString();
    }
  }

  return {};
}

namespace Dsa {

IdentifyController::IdentifyController(QObject* parent /* = nullptr */) :
  AbstractTool(parent),
  m_results(new LayerResultListModel(this))
{
  ToolManager::instance().addTool(this);

  connect(this, &IdentifyController::popupChanged, this, [this]
  {
    Popup* popup = this->popup();
    GeoView* gv = ToolResourceProvider::instance()->geoView();
    if (!popup || !gv)
    {
      return;
    }

    GeoElement* ge = popup->geoElement();
    CalloutData* cd = gv->calloutData();
    if (!ge || !cd)
    {
      return;
    }

    // TODO: determine a better approach for clearing the image for RasterRenderer and DictionaryRenderer
    cd->setGeoElement(ge);
    cd->setTitle(popup->title());
    cd->setDetail(getTitleForGeoElement(ge));
    if (m_swatches.contains(ge))
    {
      cd->setImage(m_swatches.value(ge));
    }
  });
}

IdentifyController::~IdentifyController() = default;

QString IdentifyController::toolName() const
{
  return QStringLiteral("identify");
}

/*!
 * \brief Creates popups for the GeoElements and takes ownership of any non-DynamicEntities.
 */
void IdentifyController::showPopups(const QHash<QString, QList<GeoElement*>>& geoElementsByTitle)
{
  clearPopups();

  if (geoElementsByTitle.isEmpty())
  {
    emit popupChanged();
    return;
  }

  for (const auto& [title, geoElements] : geoElementsByTitle.asKeyValueRange())
  {
    for (auto* geoElement : geoElements)
    {
      addGeoElementPopup(geoElement, title);
    }
  }

  // sort the popup order to match the result list
  int position = 0;
  for (int i = 0; i < m_results->count(); ++i)
  {
    auto* features = static_cast<FeatureResultListModel*>(m_results->features(i));
    for (int j = 0; j < features->count(); ++j)
    {
      const QModelIndex idx = features->index(j);
      m_popups.push_back(features->popup(j));
      features->setData(idx, position++, FeatureResultListModel::Position);

      if (QVariant canHaveSubFeatureResultsV = features->data(idx, FeatureResultListModel::CanHaveSubFeatureResults);
          canHaveSubFeatureResultsV.canConvert<bool>())
      {
        if (!canHaveSubFeatureResultsV.value<bool>())
        {
          continue;
        }

        auto* subFeatures = static_cast<SubFeatureResultListModel*>(features->subFeatures(j));
        for (int k = 0; k < subFeatures->count(); ++k)
        {
          m_popups.push_back(subFeatures->popup(k));
          subFeatures->setData(subFeatures->index(k), position++, SubFeatureResultListModel::Position);
        }
      }
    }
  }

  emit resultsChanged();

  // verify at least one popup was added and set the pointer to the start
  if (!m_popups.empty())
    m_currentPopupIndex = 0;

  emit popupChanged();
}

void IdentifyController::nextPopup()
{
  ++m_currentPopupIndex;

  if (m_currentPopupIndex > numberOfResults() - 1)
  {
    m_currentPopupIndex = 0;
  }

  emit popupChanged();
}

void IdentifyController::prevPopup()
{
  --m_currentPopupIndex;

  if (m_currentPopupIndex < 0)
  {
    m_currentPopupIndex = numberOfResults() - 1;
  }

  emit popupChanged();
}

void IdentifyController::clearPopups()
{
  for (Popup* popup : m_popups)
    popup->deleteLater();

  m_popups.clear();
  m_swatches.clear();

  m_currentPopupIndex = -1;

  m_results->clear();

  emit resultsChanged();
  emit popupChanged();
}

void IdentifyController::showPopup(int position)
{
  if (m_currentPopupIndex == position || position < 0 || position > numberOfResults() - 1)
    return;

  m_currentPopupIndex = position;
  emit popupChanged();
}

static QString getPopupDefinitionUrlForMessageType(const QString& messageType)
{
  const std::unordered_map<QString, QString>& urls = MessageFeeds::Popups::SCHEMA_URLS;
  if (urls.find(messageType) != urls.end())
  {
    return urls.at(messageType);
  }

  return QString{};
}

bool isObjectIdFieldName(QStringView fieldName)
{
  static constexpr std::array<std::string_view, 3> oidFieldNames{
    "OBJECTID",
    "FID",
    "OID",
  };
  static constexpr auto cbegin = std::cbegin(oidFieldNames);
  static constexpr auto cend = std::cend(oidFieldNames);

  return std::any_of(cbegin, cend, [fieldName](auto oidFieldName) { return fieldName.compare(oidFieldName, Qt::CaseInsensitive) == 0; });
}

template<typename T>
void IdentifyController::getSwatch(GeoElement* geoElement, MessageFeed* messageFeed)
{
  messageFeed->messagesOverlay()
    ->renderer()
    ->symbol(static_cast<T*>(geoElement))
    ->createSwatchAsync(40, 40, 1.0)
    .then(this, [this, geoElement](const QImage& image)
  {
    m_swatches.emplace(geoElement, image);
  });
}

bool IdentifyController::addGeoElementPopup(GeoElement* geoElement, const QString& popupTitle)
{
  if (!geoElement)
    return false;

  if (!geoElement->attributes() || geoElement->attributes()->isEmpty())
    return false;

  // check for dynamic entities
  bool isDynamic = false;
  bool isObservation = false;
  QString groupName{};
  QString resultTitle{};
  QString resultTimestamp{};
  if (const auto* de = dynamic_cast<DynamicEntity*>(geoElement); de)
  {
    isDynamic = true;
    resultTitle = getTitleForGeoElement(geoElement);
  }
  else if (const auto* deo = dynamic_cast<DynamicEntityObservation*>(geoElement); deo)
  {
    isDynamic = true;
    isObservation = true;
    groupName = QString{"observations"};
    resultTitle = getTitleForGeoElement(deo->dynamicEntity());
    resultTimestamp = deo->attributes()->attributeValue(MessageFeeds::Fields::Common::SYS_TIMESTAMP).toString();
  }

  // This check is a dependency on the known schemas for messages/DEs being only of types:
  // GeoMessage (has the attribute _type) or Cursor on Target (anything DE without that attribute must be CoT)
  if (isDynamic)
  {
    Popup* newPopup = nullptr;
    QString popupDefinitionUrl = getPopupDefinitionUrlForMessageType(MessageFeeds::Types::CURSOR_ON_TARGET);
    if (const QVariant geoElementTypeV = geoElement->attributes()->attributeValue(MessageFeeds::Fields::GeoMessage::TYPE); geoElementTypeV.isValid())
    {
      if (const QString url = getPopupDefinitionUrlForMessageType(geoElementTypeV.toString()); !url.isEmpty())
        popupDefinitionUrl = url;
    }

    if (PopupDefinition* popupDefinition = getPopupDefinitionForUrl(popupDefinitionUrl, groupName); popupDefinition)
      newPopup = new Popup(geoElement, popupDefinition, this);
    else
      newPopup = new Popup(geoElement, this);

    if (!isObservation)
    {
      newPopup->popupDefinition()->setTitle(QString{"%1<br><i><font size=\"4\" color=\"#68C1F9\">live track info</font></i>"}.arg(popupTitle));
      m_results->addFeatureResultForLayer(newPopup, popupTitle, getTitleForGeoElement(geoElement), true);
    }
    else
    {
      newPopup->popupDefinition()->setTitle(popupTitle);
      m_results->addSubFeatureResultForFeature(newPopup, popupTitle, resultTitle, resultTimestamp);
    }

    if (auto* mfc = ToolManager::instance().tool<MessageFeedsController>(); mfc)
    {
      auto* messageFeeds = static_cast<MessageFeedListModel*>(mfc->messageFeeds());
      for (int i = 0; i < messageFeeds->count(); ++i)
      {
        MessageFeed* mf = messageFeeds->at(i);
        if (mf->messagesOverlay()->name() != popupTitle)
        {
          continue;
        }

        if (isObservation)
        {
          getSwatch<DynamicEntityObservation>(geoElement, mf);
        }
        else
        {
          getSwatch<DynamicEntity>(geoElement, mf);
        }
      }
    }

    return true;
  }

  // default popup title to the layer name
  auto* newPopup = new Popup(geoElement, this);
  newPopup->popupDefinition()->setTitle(popupTitle);
  GeoElementUtils::toQObject(geoElement)->setParent(newPopup);

  const QList<PopupElement*> popupElements = newPopup->popupDefinition()->elements();
  for (const PopupElement* popupElement : popupElements)
  {
    if (popupElement->popupElementType() != PopupElementType::FieldsPopupElement)
      continue;

    const auto* fieldsPE = static_cast<const FieldsPopupElement*>(popupElement);
    const PopupFieldListModel* fields = fieldsPE->fields();
    for (PopupField* field : *fields)
    {
      // check any fields that are not editable for common ObjectID field names
      if (!field->isEditable() && isObjectIdFieldName(field->fieldName()))
        continue;

      // set parent to Popup
      auto* popupFF = new PopupFieldFormat(static_cast<QObject*>(newPopup));
      popupFF->setDecimalPlaces(2);
      popupFF->setUseThousandsSeparator(true);
      field->setFormat(popupFF);
    }
  }

  m_results->addFeatureResultForLayer(newPopup, popupTitle, getTitleForGeoElement(geoElement));

  return true;
}

QString IdentifyController::resultPositionLabel() const
{
  if (m_currentPopupIndex < 0)
  {
    return {};
  }

  return QString{"%1 of %2"}.arg(m_currentPopupIndex + 1).arg(m_popups.size());
}

int IdentifyController::numberOfResults() const
{
  return static_cast<int>(m_popups.size());
}

LayerResultListModel* IdentifyController::results() const
{
  return m_results;
}

PopupDefinition* IdentifyController::getPopupDefinitionForUrl(const QString& url, const QString& group)
{
  if (m_popupDefinitions.find(url) == m_popupDefinitions.cend() ||
      m_popupDefinitions[url].find(group) == m_popupDefinitions[url].cend())
  {
    QFile fileGeoMessage{url};
    if (!fileGeoMessage.open(QFile::ReadOnly))
      return nullptr;

    QJsonParseError error;
    const QJsonDocument doc = QJsonDocument::fromJson(fileGeoMessage.readAll(), &error);
    if (doc.isNull() ||
        doc.isEmpty() ||
        !doc.isObject() ||
        error.error != QJsonParseError::NoError)
      return nullptr;
    fileGeoMessage.close();

    const QJsonObject obj = doc.object();
    const QJsonObject popupInfo = obj["popupInfo"].toObject();
    QList<PopupElement*> popupElements{};
    for (const QJsonValue& v : popupInfo["popupElements"].toArray())
    {
      QJsonObject o{v.toObject()};
      PopupElement* pe = PopupElement::fromJson(QJsonDocument{o}.toJson(QJsonDocument::Compact));
      if (pe)
        popupElements.append(pe);
    }
    QList<PopupExpression*> expressionInfos{};
    for (const QJsonValue& v : popupInfo["expressionInfos"].toArray())
    {
      QJsonObject o{v.toObject()};
      auto* pe = new PopupExpression(this);
      pe->setName(o["name"].toString());
      pe->setTitle(o["title"].toString());
      pe->setExpression(o["expression"].toString());

      const QString rt = o["returnType"].toString().toLower();
      pe->setReturnType(PopupExpressionReturnType::String);
      if (rt.compare(QStringLiteral("number")) == 0)
        pe->setReturnType(PopupExpressionReturnType::Number);
      else if (rt.compare(QStringLiteral("dictionary")) == 0)
        pe->setReturnType(PopupExpressionReturnType::Dictionary);

      expressionInfos.append(pe);
    }
    QList<PopupField*> fieldInfos{};
    for (const QJsonValue& v : popupInfo["fieldInfos"].toArray())
    {
      QJsonObject o{v.toObject()};
      auto* pf = new PopupField(this);
      pf->setFieldName(o["fieldName"].toString());
      pf->setEditable(o["isEditable"].toBool());
      pf->setLabel(o["label"].toString());
      pf->setVisible(o["visible"].toBool());
      if (o.contains("format"))
      {
        QJsonObject f{o["format"].toObject()};
        auto* pff = new PopupFieldFormat(this);
        pff->setUseThousandsSeparator(f["digitSeparator"].toBool());
        pff->setDecimalPlaces(f["places"].toInt());
        pf->setFormat(pff);
      }
      fieldInfos.append(pf);
    }
    auto* pd = new PopupDefinition(this);
    pd->setElements(popupElements);
    pd->setDescription(popupInfo["description"].toString());
    pd->setExpressions(expressionInfos);
    pd->setFields(fieldInfos);
    pd->setTitle(popupInfo["title"].toString());
    m_popupDefinitions[url][group] = pd;
  }

  return m_popupDefinitions[url][group];
}

Popup* IdentifyController::popup() const
{
  if (m_currentPopupIndex < 0 || m_currentPopupIndex >= static_cast<int>(m_popups.size()))
    return nullptr;

  return m_popups.at(m_currentPopupIndex);
}

} // Dsa
