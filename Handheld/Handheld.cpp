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

#include "Handheld.h"

// C++ API headers
#include "SceneQuickView.h"

// DSA headers
#include "DsaController.h"
#include "ToolResourceProvider.h"

#ifdef Q_OS_ANDROID
#include <QCoreApplication>
#include <QGuiApplication>
#include <QJniObject>
#include <QScreen>
#include <utility>
#include <vector>
#endif

using namespace Esri::ArcGISRuntime;

namespace
{
  enum Margin : size_t
  {
    Left,
    Top,
    Right,
    Bottom,
  };
} // namespace

namespace Dsa::Handheld {

Handheld::Handheld(QQuickItem* parent /* = nullptr */):
  QQuickItem(parent),
  m_controller(new DsaController(this))
{
}

Handheld::~Handheld() = default;

/*!
   \brief Apply scene to the SceneView.
 */
void Handheld::componentComplete()
{
  QQuickItem::componentComplete();

  // find QML SceneView component
  m_sceneView = findChild<SceneQuickView*>("sceneView");
  connect(m_sceneView, &SceneQuickView::errorOccurred, m_controller, &DsaController::onError);

  // connect to the DSA controller errors
  connect(m_controller, &DsaController::errorOccurred, this, [this]
          (const QString& message, const QString& additionalMessage)
  {
    emit errorOccurred(message, additionalMessage);
  });

  connect(ToolResourceProvider::instance(), &ToolResourceProvider::sceneChanged, this, [this]
  {
    adjustMargins();

    m_sceneView->setArcGISScene(ToolResourceProvider::instance()->scene());
  });

  m_controller->init(m_sceneView);

  // setup the connections from the view to the resource provider
  connect(m_sceneView, &SceneQuickView::spatialReferenceChanged,
          ToolResourceProvider::instance(), &ToolResourceProvider::spatialReferenceChanged);

  connect(m_sceneView, &SceneQuickView::mouseClicked,
          ToolResourceProvider::instance(), &ToolResourceProvider::onMouseClicked);

  connect(m_sceneView, &SceneQuickView::mousePressed,
          ToolResourceProvider::instance(), &ToolResourceProvider::onMousePressed);

  connect(m_sceneView, &SceneQuickView::mouseMoved,
          ToolResourceProvider::instance(), &ToolResourceProvider::onMouseMoved);

  connect(m_sceneView, &SceneQuickView::mouseReleased,
          ToolResourceProvider::instance(), &ToolResourceProvider::onMouseReleased);

  connect(m_sceneView, &SceneQuickView::mousePressedAndHeld,
          ToolResourceProvider::instance(), &ToolResourceProvider::onMousePressedAndHeld);

  connect(ToolResourceProvider::instance(), &ToolResourceProvider::setMouseCursorRequested, this, [this](const QCursor& mouseCursor)
  {
    m_sceneView->setCursor(mouseCursor);
  });
}

void Handheld::resetToDefaultScene()
{
  m_controller->resetToDefaultScene();
}

void Handheld::adjustMargins(Qt::ScreenOrientation)
{
#ifdef Q_OS_ANDROID
  std::vector<QJniObject> jniObjects{};
  jniObjects.reserve(4);
  jniObjects.emplace_back(QNativeInterface::QAndroidApplication::context());
  const static std::vector<std::pair<const char*, const char*>> methodsAndTypesChain{
    {"getWindow", "()Landroid/view/Window;"},
    {"getDecorView", "()Landroid/view/View;"},
    {"getRootWindowInsets", "()Landroid/view/WindowInsets;"},
  };
  for (const auto& [methodName, typeName] : methodsAndTypesChain)
  {
    const QJniObject& previous = jniObjects.back();
    if (!previous.isValid())
    {
      // terminate if an invalid jni object exists anywhere in the chain of
      // properties from the context to the root window insets
      return;
    }
    jniObjects.emplace_back(previous.callObjectMethod(methodName, typeName));
  }

  // verify the root insets object
  const QJniObject& rootInsets = jniObjects.back();
  if (!rootInsets.isValid())
  {
    return;
  }

  const QScreen* primaryScreen = QGuiApplication::primaryScreen();
  if (!primaryScreen)
  {
    return;
  }

  if (!m_adjustedMarginsChangedConnection)
  {
    m_adjustedMarginsChangedConnection =
      connect(primaryScreen, &QScreen::primaryOrientationChanged, this, &Handheld::adjustMargins);
  }

  // get device pixel ratio
  const qreal dpr = primaryScreen->devicePixelRatio();
  Q_ASSERT(dpr != 0);

  if (QNativeInterface::QAndroidApplication::sdkVersion() >= 30)
  {
    // Combine systemBars() [type 7] and displayCutout() [type 128]
    const jint systemBarsType = QJniObject::callStaticMethod<jint>("android/view/WindowInsets$Type", "systemBars", "()I");
    const jint cutoutType = QJniObject::callStaticMethod<jint>("android/view/WindowInsets$Type", "displayCutout", "()I");

    const QJniObject insets =
      rootInsets.callObjectMethod("getInsets", "(I)Landroid/graphics/Insets;", static_cast<size_t>(systemBarsType) | static_cast<size_t>(cutoutType));
    if (insets.isValid())
    {
      m_adjustedMargins.at(Margin::Left) = insets.getField<jint>("left") / dpr;
      m_adjustedMargins.at(Margin::Top) = insets.getField<jint>("top") / dpr;
      m_adjustedMargins.at(Margin::Right) = insets.getField<jint>("right") / dpr;
      m_adjustedMargins.at(Margin::Bottom) = insets.getField<jint>("bottom") / dpr;
    }
  }
  else
  {
    // Fallback for Android 9–10 (API 28–29)
    m_adjustedMargins.at(Margin::Left) = rootInsets.callMethod<jint>("getSystemWindowInsetLeft", "()I") / dpr;
    m_adjustedMargins.at(Margin::Top) = rootInsets.callMethod<jint>("getSystemWindowInsetTop", "()I") / dpr;
    m_adjustedMargins.at(Margin::Right) = rootInsets.callMethod<jint>("getSystemWindowInsetRight", "()I") / dpr;
    m_adjustedMargins.at(Margin::Bottom) = rootInsets.callMethod<jint>("getSystemWindowInsetBottom", "()I") / dpr;
  }
#endif
  emit marginsChanged();
}

qreal Handheld::marginLeft() const
{
  return m_adjustedMargins.at(Margin::Left);
}

qreal Handheld::marginTop() const
{
  return m_adjustedMargins.at(Margin::Top);
}

qreal Handheld::marginRight() const
{
  return m_adjustedMargins.at(Margin::Right);
}

qreal Handheld::marginBottom() const
{
  return m_adjustedMargins.at(Margin::Bottom);
}

} // namespace Dsa::Handheld

// Signal Documentation
/*!
  \fn void Handheld::errorOccurred(const QString& message, const QString& additionalMessage)
  \brief Signal emitted when an error occurs.

  An error \a message and \a additionalMessage are passed through as parameters, describing
  the error that occurred.
 */
