// [WriteFile Name=ApplyRendererToSceneLayer, Category=Scenes]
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

#ifndef APPLYRENDERERTOSCENELAYER_H
#define APPLYRENDERERTOSCENELAYER_H

namespace Esri::ArcGISRuntime
{
  class ArcGISSceneLayer;
  class ClassBreaksRenderer;
  class LocalSceneQuickView;
  class MultilayerMeshSymbol;
  class Scene;
  class SimpleRenderer;
  class UniqueValueRenderer;
} // namespace Esri::ArcGISRuntime

#include <QColor>
#include <QObject>
#include <QVariantMap>

Q_MOC_INCLUDE("LocalSceneQuickView.h")

class ApplyRendererToSceneLayer : public QObject
{
  Q_OBJECT

  Q_PROPERTY(Esri::ArcGISRuntime::LocalSceneQuickView* localSceneView READ localSceneView WRITE setLocalSceneView NOTIFY localSceneViewChanged)
  Q_PROPERTY(RendererType rendererType READ rendererType WRITE setRendererType NOTIFY rendererTypeChanged)
  Q_PROPERTY(bool ready READ ready NOTIFY readyChanged)
  Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
  Q_PROPERTY(QVariantMap rendererLegend READ rendererLegend NOTIFY rendererLegendChanged)

public:
  enum RendererType
  {
    Null,
    Simple,
    ClassBreaks,
    UniqueValues
  };
  Q_ENUM(RendererType)

  explicit ApplyRendererToSceneLayer(QObject* parent = nullptr);
  ~ApplyRendererToSceneLayer() override;

  static void init();

  RendererType rendererType() const { return m_rendererType; }
  void setRendererType(RendererType rendererType);
  QVariantMap rendererLegend() const;

  bool ready() const
  {
    return m_ready;
  }

  QString errorMessage() const
  {
    return m_errorMessage;
  }

signals:
  void localSceneViewChanged();
  void rendererTypeChanged();
  void readyChanged();
  void errorMessageChanged();
  void rendererLegendChanged();

private:
  Esri::ArcGISRuntime::LocalSceneQuickView* localSceneView() const;
  void setLocalSceneView(Esri::ArcGISRuntime::LocalSceneQuickView* localSceneView);
  void initializeRenderers();
  void initializeSimpleRenderer();
  void initializeClassBreaksRenderer();
  void initializeUniqueValueRenderer();
  Esri::ArcGISRuntime::MultilayerMeshSymbol* createMeshSymbol(const QColor& color);
  void reportError(const QString& message);

  Esri::ArcGISRuntime::Scene* m_scene = nullptr;
  Esri::ArcGISRuntime::LocalSceneQuickView* m_localSceneView = nullptr;

  Esri::ArcGISRuntime::ArcGISSceneLayer* m_buildingSceneLayer = nullptr;
  Esri::ArcGISRuntime::SimpleRenderer* m_simpleRenderer = nullptr;
  Esri::ArcGISRuntime::ClassBreaksRenderer* m_classBreaksRenderer = nullptr;
  Esri::ArcGISRuntime::UniqueValueRenderer* m_uniqueValueRenderer = nullptr;
  RendererType m_rendererType = Simple;
  bool m_ready = false;
  QString m_errorMessage;
};

#endif // APPLYRENDERERTOSCENELAYER_H
