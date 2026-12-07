// [WriteFile Name=ApplyUniqueValuesWithAlternateSymbols, Category=Visualization]
// [Legal]
// Copyright 2022 Esri.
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

#ifndef APPLYUNIQUEVALUESWITHALTERNATESYMBOLS_H
#define APPLYUNIQUEVALUESWITHALTERNATESYMBOLS_H

// Qt headers
#include <QObject>

namespace Esri::ArcGISRuntime
{
  class FeatureLayer;
  class Map;
  class MapQuickView;
  class Renderer;
  class ServiceFeatureTable;
  class Symbol;
  class UniqueValueRenderer;
} // namespace Esri::ArcGISRuntime

Q_MOC_INCLUDE("MapQuickView.h")

class ApplyUniqueValuesWithAlternateSymbols : public QObject
{
  Q_OBJECT

  Q_PROPERTY(Esri::ArcGISRuntime::MapQuickView* mapView READ mapView WRITE setMapView NOTIFY mapViewChanged)
  Q_PROPERTY(double currentScale READ currentScale NOTIFY currentScaleChanged)

public:
  explicit ApplyUniqueValuesWithAlternateSymbols(QObject* parent = nullptr);
  ~ApplyUniqueValuesWithAlternateSymbols();

  static void init();
  Q_INVOKABLE void resetViewpoint();

signals:
  void mapViewChanged();
  void currentScaleChanged();

private:
  Esri::ArcGISRuntime::MapQuickView* mapView() const;
  void setMapView(Esri::ArcGISRuntime::MapQuickView* mapView);
  void createUniqueValueRenderer();
  QList<Esri::ArcGISRuntime::Symbol*> createAlternateSymbols();
  void queryCurrentScale();
  double currentScale() const;

  Esri::ArcGISRuntime::Map* m_map = nullptr;
  Esri::ArcGISRuntime::MapQuickView* m_mapView = nullptr;
  Esri::ArcGISRuntime::FeatureLayer* m_featureLayer = nullptr;
  Esri::ArcGISRuntime::UniqueValueRenderer* m_uniqueValueRenderer = nullptr;
  double m_currentScale;
};

#endif // APPLYUNIQUEVALUESWITHALTERNATESYMBOLS_H
