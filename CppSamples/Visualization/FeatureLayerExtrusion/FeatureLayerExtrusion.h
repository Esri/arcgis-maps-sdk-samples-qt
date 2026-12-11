// [WriteFile Name=FeatureLayerExtrusion, Category=Visualization]
// [Legal]
// Copyright 2017 Esri.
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

#ifndef FEATURELAYEREXTRUSION_H
#define FEATURELAYEREXTRUSION_H

// ArcGIS Maps SDK headers
#include "Camera.h"
#include "Point.h"

// Qt headers
#include <QQuickItem>

namespace Esri::ArcGISRuntime
{
  class FeatureLayer;
  class ServiceFeatureTable;
  class SceneQuickView;
  class OrbitLocationCameraController;
  class SimpleLineSymbol;
  class SimpleFillSymbol;
  class SimpleRenderer;
  enum class FeatureRenderingMode;
} // namespace Esri::ArcGISRuntime

class FeatureLayerExtrusion : public QQuickItem
{
  Q_OBJECT

public:
  explicit FeatureLayerExtrusion(QQuickItem* parent = nullptr);
  ~FeatureLayerExtrusion() override = default;

  void componentComplete() override;
  static void init();
  Q_INVOKABLE void popDensity();
  Q_INVOKABLE void totalPopulation();

private:
  Esri::ArcGISRuntime::SceneQuickView* m_sceneView = nullptr;
  Esri::ArcGISRuntime::FeatureLayer* m_featureLayer = nullptr;
  Esri::ArcGISRuntime::ServiceFeatureTable* m_featureTable = nullptr;
  Esri::ArcGISRuntime::SimpleLineSymbol* m_lineSymbol = nullptr;
  Esri::ArcGISRuntime::SimpleFillSymbol* m_fillSymbol = nullptr;
  Esri::ArcGISRuntime::SimpleRenderer* m_renderer = nullptr;
  bool m_showTotalPopulation = true;
};

#endif // FEATURELAYEREXTRUSION_H
