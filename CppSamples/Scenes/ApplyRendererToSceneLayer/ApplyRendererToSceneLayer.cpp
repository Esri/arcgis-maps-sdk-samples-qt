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

#ifdef PCH_BUILD
#include "pch.hpp"
#endif // PCH_BUILD

#include "ApplyRendererToSceneLayer.h"

#include "ArcGISSceneLayer.h"
#include "ArcGISTiledElevationSource.h"
#include "Basemap.h"
#include "Camera.h"
#include "ClassBreak.h"
#include "ClassBreakListModel.h"
#include "ClassBreaksRenderer.h"
#include "ElevationSourceListModel.h"
#include "Error.h"
#include "Layer.h"
#include "LayerListModel.h"
#include "LocalSceneQuickView.h"
#include "MapTypes.h"
#include "MaterialFillSymbolLayer.h"
#include "MultilayerMeshSymbol.h"
#include "Point.h"
#include "Scene.h"
#include "SceneViewTypes.h"
#include "SimpleRenderer.h"
#include "SpatialReference.h"
#include "Surface.h"
#include "SymbolLayerEdges3d.h"
#include "SymbolLayerListModel.h"
#include "SymbolTypes.h"
#include "UniqueValue.h"
#include "UniqueValueListModel.h"
#include "UniqueValueRenderer.h"
#include "Viewpoint.h"

#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>
#include <cmath>
#include <limits>

using namespace Esri::ArcGISRuntime;

namespace
{
  // The following helper methods parse the current renderer properties to display it in the QML legend

  // Add a label and symbol color pair to a list to display as a legend for custom renderers
  void appendMeshLegendEntry(QVariantList& entries, const QString& label, const Symbol* symbol)
  {
    const auto* mesh = qobject_cast<const MultilayerMeshSymbol*>(symbol);
    if (!mesh)
    {
      return;
    }

    const auto* layers = mesh->symbolLayers();
    for (int i = 0; i < layers->size(); ++i)
    {
      if (const auto* material = qobject_cast<const MaterialFillSymbolLayer*>(layers->at(i)))
      {
        entries.append(QVariantMap{{"label", label}, {"color", material->color()}});
        return;
      }
    }
  }

  // Parse the SimpleRenderer JSON to extract the VisualVariable properties to display in a legend
  QVariantMap colorRampLegend(const SimpleRenderer& renderer)
  {
    const auto variables = QJsonDocument::fromJson(renderer.toJson().toUtf8()).object().value("visualVariables").toArray();
    for (const auto& variableValue : variables)
    {
      const auto variable = variableValue.toObject();
      if (variable.value("type").toString() != "colorInfo")
      {
        continue;
      }

      const auto options = variable.value("legendOptions").toObject();
      if (!options.value("showLegend").toBool(true))
      {
        return {};
      }

      const auto stops = variable.value("stops").toArray();
      if (stops.size() < 2)
      {
        return {};
      }

      const double minimum = stops.first().toObject().value("value").toDouble();
      const double span = stops.last().toObject().value("value").toDouble() - minimum;
      if (!std::isfinite(span) || span <= 0)
      {
        return {};
      }

      QVariantList entries;
      for (const auto& stopValue : stops)
      {
        const auto stop = stopValue.toObject();
        const auto value = stop.value("value");
        const auto rgba = stop.value("color").toArray();
        if (!value.isDouble() || rgba.size() != 4)
        {
          return {};
        }

        const double position = (value.toDouble() - minimum) / span;
        if (!std::isfinite(position) || position < 0 || position > 1)
        {
          return {};
        }

        const QColor color(rgba.at(0).toInt(), rgba.at(1).toInt(), rgba.at(2).toInt(), rgba.at(3).toInt());
        if (!color.isValid())
        {
          return {};
        }

        entries.append(
          QVariantMap{{"label", stop.value("label").toString(QString::number(value.toDouble()))}, {"color", color}, {"position", position}});
      }

      return {{"title", options.value("title").toString(variable.value("field").toString())}, {"continuous", true}, {"entries", entries}};
    }
    return {};
  }
} // namespace

ApplyRendererToSceneLayer::ApplyRendererToSceneLayer(QObject* parent /* = nullptr */) :
  QObject(parent),
  m_scene(new Scene(SceneViewingMode::Local, this))
{
  // Add Dark Gray Canvas 3D Basemap to the Scene
  auto* basemap = new Basemap(QUrl("https://www.arcgis.com/home/item.html?id=a8b7322a5fe94002bb0f5e0eeb0c5c18"), this);

  // Once the basemap has finished loading, we search its base layers for the Buildings layer
  // The basemap automatically loads when set on the Scene
  QObject::connect(basemap, &Basemap::doneLoading, this, [basemap, this](const Error& loadError)
  {
    if (!loadError.isEmpty())
    {
      reportError("Unable to load the 3D basemap. Check your network connection and service access.");
      return;
    }

    for (auto* baseLayer : *basemap->baseLayers())
    {
      if (baseLayer->layerType() == LayerType::ArcGISSceneLayer && baseLayer->name() == "Buildings")
      {
        m_buildingSceneLayer = static_cast<ArcGISSceneLayer*>(baseLayer);
      }
      else if (baseLayer->name() == "Places and Labels")
      {
        // To better showcase the rendering effects in this sample, we hide the Places and Labels base layer
        baseLayer->setVisible(false);
      }
    }

    if (!m_buildingSceneLayer)
    {
      reportError("The basemap does not contain an ArcGISSceneLayer named Buildings.");
      return;
    }

    // Create the renderers and apply the SimpleRenderer to the Buildings layer
    // The layer does not need to be loaded in order to set a renderer on it
    initializeRenderers();
  }, Qt::SingleShotConnection);

  m_scene->setBasemap(basemap);

  // create a new elevation source from Terrain3D rest service
  ArcGISTiledElevationSource* elevationSource =
    new ArcGISTiledElevationSource(QUrl("https://elevation3d.arcgis.com/arcgis/rest/services/WorldElevation3D/Terrain3D/ImageServer"), this);

  // add the elevation source to the scene to display elevation
  m_scene->baseSurface()->elevationSources()->append(elevationSource);

  // Set the initial viewpoint to New York City, USA to showcase the renderers on a diversity of buildings
  const Point startingLocation(-8236678, 4973614, 700, SpatialReference::webMercator());
  const Camera camera(startingLocation, 20, 75, 0);
  m_scene->setInitialViewpoint(Viewpoint(camera.location(), camera));
}

ApplyRendererToSceneLayer::~ApplyRendererToSceneLayer() = default;

void ApplyRendererToSceneLayer::init()
{
  qmlRegisterType<LocalSceneQuickView>("Esri.Samples", 1, 0, "LocalSceneView");
  qmlRegisterType<ApplyRendererToSceneLayer>("Esri.Samples", 1, 0, "ApplyRendererToSceneLayerSample");
}

MultilayerMeshSymbol* ApplyRendererToSceneLayer::createMeshSymbol(const QColor& color)
{
  auto* material = new MaterialFillSymbolLayer(color, this);

  // The buildings layer does not have its own textures, but for sample purposes we set the
  // color mix mode from its default of "multiply" to "replace" so hypothetically the classification
  // colors would not be blended with any base texture colors
  material->setColorMixMode(ColorMixMode::Replace);

  // As a stylistic choice, we give the symbol a thin black edge so the buildings are more defined
  material->setEdges(new SymbolLayerEdges3d(Qt::black, 0.25, this));

  return new MultilayerMeshSymbol(material, this);
}

void ApplyRendererToSceneLayer::initializeRenderers()
{
  initializeSimpleRenderer();
  if (!m_simpleRenderer)
  {
    reportError("Unable to create the Simple renderer with a building height color ramp.");
    return;
  }

  initializeClassBreaksRenderer();
  initializeUniqueValueRenderer();

  m_buildingSceneLayer->setRenderer(m_simpleRenderer);
  emit rendererLegendChanged();
  m_ready = true;
  emit readyChanged();
}

void ApplyRendererToSceneLayer::initializeSimpleRenderer()
{
  // Web Scene JSON lets the SDK apply a continuous color variable to the base mesh symbol.
  m_simpleRenderer = qobject_cast<SimpleRenderer*>(Renderer::fromJson(QStringLiteral(R"json(
    {
      "type": "simple",
      "symbol": {
        "type": "MeshSymbol3D",
        "symbolLayers": [{
          "type": "Fill",
          "material": { "color": [192, 192, 192, 255], "colorMixMode": "replace" },
          "edges": { "type": "solid", "color": [0, 0, 0, 255], "size": 0.25 }
        }]
      },
      "visualVariables": [{
        "type": "colorInfo",
        "field": "height",
        "legendOptions": { "title": "Building height (m)" },
        "stops": [
          { "value": 0, "color": [255, 221, 0, 255] },
          { "value": 250, "color": [204, 85, 0, 255] },
          { "value": 500, "color": [255, 0, 0, 255] }
        ]
      }]
    }
  )json"),
                                                                      this));
}

void ApplyRendererToSceneLayer::initializeClassBreaksRenderer()
{
  // ClassBreak ranges are lower-exclusive and upper-inclusive.
  const QList<ClassBreak*> classBreaks{
    new ClassBreak("0 to 100 m", "Low buildings", 0.0, 100.0, createMeshSymbol(Qt::blue), this),
    new ClassBreak("Over 100 to 300 m", "Medium buildings", 100.0, 300.0, createMeshSymbol(Qt::yellow), this),
    new ClassBreak("Over 300 m", "Tall buildings", 300.0, std::numeric_limits<double>::max(), createMeshSymbol(Qt::red), this)};

  m_classBreaksRenderer = new ClassBreaksRenderer("height", classBreaks, this);

  // Missing or negative heights remain visible but are not assigned a height category.
  m_classBreaksRenderer->setDefaultSymbol(createMeshSymbol(Qt::lightGray));
  m_classBreaksRenderer->setDefaultLabel("Unknown height");
}

void ApplyRendererToSceneLayer::initializeUniqueValueRenderer()
{
  // Match the service's exact attribute name and value. The default symbol covers every
  // other building type, including null, without listing each possible value.
  // Though not demonstrated here, one UniqueValue can be used for multiple attributes
  const QList<UniqueValue*> buildingTypes{
    new UniqueValue("Office", "Office buildings", QVariantList{QStringLiteral("office")}, createMeshSymbol(Qt::blue), this),
    new UniqueValue("Apartments", "Apartment buildings", QVariantList{QStringLiteral("apartments")}, createMeshSymbol(Qt::yellow), this),
    new UniqueValue("Hotels", "Hotels", QVariantList{QStringLiteral("hotel")}, createMeshSymbol(Qt::red), this),
    new UniqueValue("Residential", "Residential buildings", QVariantList{QStringLiteral("residential")}, createMeshSymbol(Qt::green), this)};

  m_uniqueValueRenderer = new UniqueValueRenderer("Other buildings", createMeshSymbol(Qt::lightGray), QStringList{"building"}, buildingTypes, this);
}

void ApplyRendererToSceneLayer::setRendererType(RendererType rendererType)
{
  if (!m_ready)
  {
    qWarning() << "Cannot change the renderer before the Renderers have been defined.";
    return;
  }

  if (m_rendererType == rendererType)
  {
    return;
  }

  // Reuse renderers when switching; the scene layer redraws without being recreated.
  switch (rendererType)
  {
    case Null:
      m_buildingSceneLayer->setRenderer(nullptr);
      break;
    case Simple:
      m_buildingSceneLayer->setRenderer(m_simpleRenderer);
      break;
    case ClassBreaks:
      m_buildingSceneLayer->setRenderer(m_classBreaksRenderer);
      break;
    case UniqueValues:
      m_buildingSceneLayer->setRenderer(m_uniqueValueRenderer);
      break;
    default:
      qWarning() << "Unknown scene layer renderer type:" << rendererType;
      return;
  }

  m_rendererType = rendererType;

  emit rendererTypeChanged();
  emit rendererLegendChanged();
}

// When rendererLegendChanged is emitted, construct a new legend from the buildings layer's current renderer
QVariantMap ApplyRendererToSceneLayer::rendererLegend() const
{
  const auto* renderer = m_buildingSceneLayer ? m_buildingSceneLayer->renderer() : nullptr;
  if (m_rendererType == Null || !renderer)
  {
    return {};
  }

  if (const auto* simple = qobject_cast<const SimpleRenderer*>(renderer))
  {
    return colorRampLegend(*simple);
  }

  QVariantList entries;
  if (const auto* breaks = qobject_cast<const ClassBreaksRenderer*>(renderer))
  {
    const auto* classBreaks = breaks->classBreaks();
    for (int i = 0; i < classBreaks->size(); ++i)
    {
      const auto* item = classBreaks->at(i);
      appendMeshLegendEntry(entries, item->label(), item->symbol());
    }
    appendMeshLegendEntry(entries, breaks->defaultLabel(), breaks->defaultSymbol());
  }
  else if (const auto* unique = qobject_cast<const UniqueValueRenderer*>(renderer))
  {
    const auto* values = unique->uniqueValues();
    for (int i = 0; i < values->size(); ++i)
    {
      const auto* item = values->at(i);
      appendMeshLegendEntry(entries, item->label(), item->symbol());
    }
    appendMeshLegendEntry(entries, unique->defaultLabel(), unique->defaultSymbol());
  }

  return {{"continuous", false}, {"entries", entries}};
}

LocalSceneQuickView* ApplyRendererToSceneLayer::localSceneView() const
{
  return m_localSceneView;
}

// Set the view (created in QML)
void ApplyRendererToSceneLayer::setLocalSceneView(LocalSceneQuickView* localSceneView)
{
  if (!localSceneView || localSceneView == m_localSceneView)
  {
    return;
  }

  m_localSceneView = localSceneView;
  m_localSceneView->setArcGISScene(m_scene);

  emit localSceneViewChanged();
}

void ApplyRendererToSceneLayer::reportError(const QString& message)
{
  if (!message.isEmpty())
  {
    qWarning().noquote() << message;
  }
  m_errorMessage = message;
  emit errorMessageChanged();
}
