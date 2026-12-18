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

#ifndef CREATESCENEFROMJSON_H
#define CREATESCENEFROMJSON_H

#include <QObject>
#include <QPointer>

namespace Esri::ArcGISRuntime
{
  class Scene;
} // namespace Esri::ArcGISRuntime

class CreateSceneFromJson : public QObject
{
  Q_OBJECT

  Q_PROPERTY(QObject* sceneView READ sceneView WRITE setSceneView NOTIFY sceneViewChanged)
  Q_PROPERTY(bool localScene READ isLocalScene NOTIFY localSceneChanged)
  Q_PROPERTY(QString initialJson READ initialJson CONSTANT)
  Q_PROPERTY(QString sceneError READ sceneError NOTIFY sceneErrorChanged)
  Q_PROPERTY(bool loading READ isLoading NOTIFY loadingChanged)

public:
  explicit CreateSceneFromJson(QObject* parent = nullptr);
  ~CreateSceneFromJson() override;

  static void init();

  Q_INVOKABLE QString validateJson(const QString& json) const;
  Q_INVOKABLE QString readPreset(bool local);
  Q_INVOKABLE void createScene(const QString& json);

signals:
  void sceneViewChanged();
  void localSceneChanged();
  void sceneErrorChanged();
  void loadingChanged();

private:
  QObject* sceneView() const;
  void setSceneView(QObject* sceneView);
  void attachScene();
  bool isLocalScene() const;
  QString initialJson() const;
  QString sceneError() const;
  void setSceneError(const QString& error);
  bool isLoading() const;

  Esri::ArcGISRuntime::Scene* m_scene = nullptr;
  QPointer<QObject> m_sceneView;
  QString m_initialJson;
  QString m_sceneError;
  bool m_loading = false;
};

#endif // CREATESCENEFROMJSON_H
