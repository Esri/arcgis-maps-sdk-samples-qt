// [WriteFile Name=DisplayGaussianSplatLayer, Category=Layers]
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

#include "DisplayGaussianSplatLayer.h"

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

DisplayGaussianSplatLayer::DisplayGaussianSplatLayer(QObject* parent) :
  QObject(parent),
  m_scene(new Scene(SceneViewingMode::Local, BasemapStyle::ArcGISImageryStandard, this))
{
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

  m_cameras = {Camera(Point(-12476070.406372242, 3960820.431805246, 411.539623696, SpatialReference::webMercator()), 165.255297557,
                      83.742692580, 0.0),
               Camera(Point(-11690589.2199441, 4828630.05395107, 1670.49234562285, SpatialReference::webMercator()), 308.415234375, 63.2210937500003,
                      -1.78132088683179e-14),
               Camera(Point(1021796.653, 5695927.889, 176.4110, SpatialReference::webMercator()), 315.0, 75.0, 0.0)};

  for (GaussianSplatLayer* layer : m_layers)
  {
    m_scene->operationalLayers()->append(layer);
  }
}

DisplayGaussianSplatLayer::~DisplayGaussianSplatLayer()
{
}

void DisplayGaussianSplatLayer::init()
{
  qmlRegisterType<LocalSceneQuickView>("Esri.Samples", 1, 0, "LocalSceneView");
  qmlRegisterType<DisplayGaussianSplatLayer>("Esri.Samples", 1, 0, "DisplayGaussianSplatLayerSample");
}

LocalSceneQuickView* DisplayGaussianSplatLayer::sceneView() const
{
  return m_sceneView;
}

void DisplayGaussianSplatLayer::setSceneView(LocalSceneQuickView* sceneView)
{
  if (!sceneView || sceneView == m_sceneView)
  {
    return;
  }

  m_sceneView = sceneView;

  connect(m_sceneView, &LocalSceneQuickView::drawStatusChanged, this, &DisplayGaussianSplatLayer::updateDrawStatus);

  m_sceneView->setArcGISScene(m_scene);
  m_sceneView->setViewpointCameraAndWait(m_cameras.at(m_selectedLayerIndex));
  emit sceneViewChanged();
}

QStringList DisplayGaussianSplatLayer::layerNames() const
{
  return {QStringLiteral("Phoenix"), QStringLiteral("Denver Broncos"), QStringLiteral("Milano City")};
}

int DisplayGaussianSplatLayer::selectedLayerIndex() const
{
  return m_selectedLayerIndex;
}

void DisplayGaussianSplatLayer::setSelectedLayerIndex(int index)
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

double DisplayGaussianSplatLayer::splatBudgetFactor() const
{
  return m_splatBudgetFactor;
}

void DisplayGaussianSplatLayer::setSplatBudgetFactor(double factor)
{
  GaussianSplatLayer::setSplatBudgetFactor(factor);
  m_splatBudgetFactor = factor;

  emit splatBudgetFactorChanged();
}

QString DisplayGaussianSplatLayer::drawStatus() const
{
  return m_drawStatus;
}

void DisplayGaussianSplatLayer::updateDrawStatus(DrawStatus status)
{
  const QString drawStatus = status == DrawStatus::InProgress ? QStringLiteral("InProgress") : QStringLiteral("Completed");
  if (m_drawStatus == drawStatus)
  {
    return;
  }

  m_drawStatus = drawStatus;

  emit drawStatusChanged();
}
