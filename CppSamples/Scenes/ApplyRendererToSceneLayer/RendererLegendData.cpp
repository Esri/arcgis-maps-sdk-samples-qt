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

// DISCLAIMER: This class was created specifically for the
// "Apply Renderers to Scene Layer" sample and is not intended
// for general use.

#ifdef PCH_BUILD
#include "pch.hpp"
#endif // PCH_BUILD

#include "RendererLegendData.h"

#include "ClassBreak.h"
#include "ClassBreakListModel.h"
#include "ClassBreaksRenderer.h"
#include "MaterialFillSymbolLayer.h"
#include "MultilayerMeshSymbol.h"
#include "SimpleRenderer.h"
#include "SymbolLayerListModel.h"
#include "UniqueValue.h"
#include "UniqueValueListModel.h"
#include "UniqueValueRenderer.h"

#include <QColor>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <cmath>

using namespace Esri::ArcGISRuntime;

namespace
{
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

QVariantMap ApplyRendererToSceneLayerLegend::dataForRenderer(const Renderer* renderer)
{
  if (!renderer)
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
