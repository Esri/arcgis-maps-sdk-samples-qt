// [WriteFile Name=CreateSceneFromJson, Category=Scenes]
// [Legal]
// Copyright 2026 Esri.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
// http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
// [Legal]

#ifdef PCH_BUILD
#include "pch.hpp"
#endif // PCH_BUILD

#include "CreateSceneFromJson.h"

#include "Error.h"
#include "LocalSceneQuickView.h"
#include "Scene.h"
#include "SceneQuickView.h"
#include "SceneViewTypes.h"

#include <QFile>
#include <QJsonDocument>

#include <utility>

using namespace Esri::ArcGISRuntime;

CreateSceneFromJson::CreateSceneFromJson(QObject* parent /* = nullptr */) :
  QObject(parent)
{
  m_initialJson = readPreset(false);
}

CreateSceneFromJson::~CreateSceneFromJson() = default;

void CreateSceneFromJson::init()
{
  // Register classes for QML
  qmlRegisterType<SceneQuickView>("Esri.Samples", 1, 0, "SceneView");
  qmlRegisterType<LocalSceneQuickView>("Esri.Samples", 1, 0, "LocalSceneView");
  qmlRegisterType<CreateSceneFromJson>("Esri.Samples", 1, 0, "CreateSceneFromJsonSample");
}

QObject* CreateSceneFromJson::sceneView() const
{
  return m_sceneView;
}

void CreateSceneFromJson::setSceneView(QObject* sceneView)
{
  if (sceneView == m_sceneView)
    return;

  m_sceneView = sceneView;
  attachScene();
  emit sceneViewChanged();
}

void CreateSceneFromJson::attachScene()
{
  if (!m_scene || !m_sceneView)
    return;

  if (isLocalScene())
  {
    if (auto* view = qobject_cast<LocalSceneQuickView*>(m_sceneView.data()))
      view->setArcGISScene(m_scene);
  }
  else if (auto* view = qobject_cast<SceneQuickView*>(m_sceneView.data()))
  {
    view->setArcGISScene(m_scene);
  }
}

bool CreateSceneFromJson::isLocalScene() const
{
  return m_scene && m_scene->viewingMode() == SceneViewingMode::Local;
}

QString CreateSceneFromJson::readPreset(bool local)
{
  const QString name = local ? QStringLiteral("LocalTestScene.json") : QStringLiteral("GlobalTestScene.json");
  QFile file(QStringLiteral(":/Samples/Scenes/CreateSceneFromJson/") + name);
  if (file.open(QIODevice::ReadOnly))
  {
    const QByteArray contents = file.readAll();
    if (file.error() == QFileDevice::NoError && !contents.isEmpty())
    {
      setSceneError({});
      return QString::fromUtf8(contents);
    }
  }

  setSceneError(tr("Could not read %1: %2").arg(name, file.error() == QFileDevice::NoError
                                                       ? tr("The file is empty.") : file.errorString()));
  return {};
}

QString CreateSceneFromJson::initialJson() const
{
  return m_initialJson;
}

QString CreateSceneFromJson::sceneError() const
{
  return m_sceneError;
}

void CreateSceneFromJson::setSceneError(const QString& error)
{
  if (m_sceneError == error)
    return;

  m_sceneError = error;
  emit sceneErrorChanged();
}

bool CreateSceneFromJson::isLoading() const
{
  return m_loading;
}

QString CreateSceneFromJson::validateJson(const QString& json) const
{
  if (json.trimmed().isEmpty())
    return tr("Enter a JSON object.");

  const QByteArray utf8 = json.toUtf8();
  QJsonParseError error;
  const QJsonDocument document = QJsonDocument::fromJson(utf8, &error);
  if (error.error != QJsonParseError::NoError)
  {
    // The parser reports a UTF-8 byte offset, not a character position.
    const QString prefix = QString::fromUtf8(utf8.first(qBound(qsizetype{0}, error.offset, utf8.size())));
    const qsizetype line = prefix.count(QLatin1Char('\n')) + 1;
    const qsizetype column = prefix.size() - prefix.lastIndexOf(QLatin1Char('\n'));
    return tr("Line %1, column %2: %3").arg(line).arg(column).arg(error.errorString());
  }
  if (!document.isObject())
    return tr("Scene JSON must be a JSON object.");

  return {};
}

void CreateSceneFromJson::createScene(const QString& json)
{
  if (m_loading)
    return;

  const QString validationError = validateJson(json);
  if (!validationError.isEmpty())
  {
    setSceneError(validationError);
    return;
  }

  Scene* candidate = Scene::fromJson(json, this);
  if (!candidate)
  {
    setSceneError(tr("ArcGIS could not create a scene from this JSON."));
    return;
  }

  setSceneError({});
  m_loading = true;
  emit loadingChanged();

  // Keep the previous scene in the view until the new scene loads successfully.
  connect(candidate, &Scene::doneLoading, this, [this, candidate](const Error& error)
  {
    if (!error.isEmpty())
    {
      setSceneError(tr("Could not load the scene: %1").arg(error.message()));
      candidate->deleteLater();
    }
    else
    {
      const bool wasLocal = isLocalScene();
      Scene* previous = std::exchange(m_scene, candidate);
      if (wasLocal != isLocalScene())
        emit localSceneChanged(); // The Loader supplies the matching view.
      else
        attachScene();
      if (previous)
        previous->deleteLater();
    }

    m_loading = false;
    emit loadingChanged();
  }, Qt::SingleShotConnection);
  candidate->load();
}
