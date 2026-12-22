// [WriteFile Name=AddGaussianSplatLayer, Category=Layers]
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

#endif

#include "AddGaussianSplatLayer.h"

#include "ArcGISTiledElevationSource.h"
#include "ElevationSourceListModel.h"
#include "GaussianSplatLayer.h"
#include "LayerListModel.h"
#include "LocalSceneQuickView.h"
#include "MapTypes.h"
#include "Point.h"
#include "Scene.h"
#include "SceneViewTypes.h"
#include "SpatialReference.h"
#include "Surface.h"

#include <QQmlEngine>
#include <QUrl>

using namespace Esri::ArcGISRuntime;

AddGaussianSplatLayer::AddGaussianSplatLayer(QObject* parent) :
  QObject(parent),
  m_scene(new Scene(SceneViewingMode::Local, BasemapStyle::ArcGISImageryStandard, this))
{
  GaussianSplatLayer::setSplatBudgetFactor(m_splatBudgetFactor);
  ArcGISTiledElevationSource* elevationSource =
    new ArcGISTiledElevationSource(QUrl("https://elevation3d.arcgis.com/arcgis/rest/services/WorldElevation3D/Terrain3D/ImageServer"), this);
  m_scene->baseSurface()->elevationSources()->append(elevationSource);

  m_layers = {new GaussianSplatLayer(QUrl("https://tiles.arcgis.com/tiles/uujCiiEZAflDbdxE/arcgis/rest/services/"
                                          "Phoenix_IGI_Fugro_3DGaussianSplat_3500ft/3DTilesServer/tileset.json"),
                                     this),
              new GaussianSplatLayer(QUrl("https://tiles.arcgis.com/tiles/uujCiiEZAflDbdxE/arcgis/rest/services/"
                                          "Denver_Mile_High_Stadium_Drone_3D_Gaussian_Splat/3DTilesServer/tileset.json"),
                                     this),
              new GaussianSplatLayer(QUrl("https://tiles.arcgis.com/tiles/cFEFS0EWrhfDeVw9/arcgis/rest/services/"
                                          "Milano_Gaussian_Large/3DTilesServer/tileset.json"),
                                     this)};

  m_cameras = {Camera(Point(-12476070.41, 3960820.43, 411.54, SpatialReference::webMercator()), 165.255, 83.743, 0.0),
               Camera(Point(-11690589.22, 4828630.05, 1670.49, SpatialReference::webMercator()), 308.415, 63.221, 0.0),
               Camera(Point(1021796.65, 5695927.89, 176.41, SpatialReference::webMercator()), 315.0, 75.0, 0.0)};

  for (GaussianSplatLayer* layer : m_layers)
  {
    m_scene->operationalLayers()->append(layer);
  }
}

AddGaussianSplatLayer::~AddGaussianSplatLayer() = default;

void AddGaussianSplatLayer::init()
{
  qmlRegisterType<LocalSceneQuickView>("Esri.Samples", 1, 0, "LocalSceneView");
  qmlRegisterType<AddGaussianSplatLayer>("Esri.Samples", 1, 0, "AddGaussianSplatLayerSample");
}

LocalSceneQuickView* AddGaussianSplatLayer::sceneView() const
{
  return m_sceneView;
}

void AddGaussianSplatLayer::setSceneView(LocalSceneQuickView* sceneView)
{
  if (!sceneView || sceneView == m_sceneView)
  {
    return;
  }

  m_sceneView = sceneView;

  connect(m_sceneView, &LocalSceneQuickView::drawStatusChanged, this, &AddGaussianSplatLayer::updateDrawStatus);

  m_sceneView->setArcGISScene(m_scene);
  m_sceneView->setViewpointCameraAndWait(m_cameras.at(m_selectedLayerIndex));
  emit sceneViewChanged();
}

QStringList AddGaussianSplatLayer::layerNames() const
{
  return {QStringLiteral("Phoenix"), QStringLiteral("Denver Broncos"), QStringLiteral("Milano City")};
}

int AddGaussianSplatLayer::selectedLayerIndex() const
{
  return m_selectedLayerIndex;
}

void AddGaussianSplatLayer::setSelectedLayerIndex(int index)
{
  if (index < 0 || index >= m_layers.size() || index == m_selectedLayerIndex)
  {
    return;
  }

  m_selectedLayerIndex = index;

  if (m_sceneView)
  {
    m_sceneView->setViewpointCameraAndWait(m_cameras.at(index));
  }

  emit selectedLayerIndexChanged();
}

double AddGaussianSplatLayer::splatBudgetFactor() const
{
  return m_splatBudgetFactor;
}

void AddGaussianSplatLayer::setSplatBudgetFactor(double factor)
{
  GaussianSplatLayer::setSplatBudgetFactor(factor);
  m_splatBudgetFactor = factor;

  emit splatBudgetFactorChanged();
}

QString AddGaussianSplatLayer::drawStatus() const
{
  return m_drawStatus;
}

void AddGaussianSplatLayer::updateDrawStatus(DrawStatus status)
{
  const QString drawStatus = status == DrawStatus::InProgress ? QStringLiteral("InProgress") : QStringLiteral("Completed");
  if (m_drawStatus == drawStatus)
  {
    return;
  }

  m_drawStatus = drawStatus;

  emit drawStatusChanged();
}
