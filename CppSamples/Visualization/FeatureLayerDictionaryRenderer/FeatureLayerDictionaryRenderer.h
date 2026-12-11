// [WriteFile Name=FeatureLayerDictionaryRenderer, Category=Visualization]
// [Legal]
// Copyright 2016 Esri.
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

#ifndef FEATURELAYERDICTIONARYRENDERER_H
#define FEATURELAYERDICTIONARYRENDERER_H

// Qt headers
#include <QQuickItem>

namespace Esri::ArcGISRuntime
{
  class Geodatabase;
  class MapQuickView;
} // namespace Esri::ArcGISRuntime

class FeatureLayerDictionaryRenderer : public QQuickItem
{
  Q_OBJECT

public:
  explicit FeatureLayerDictionaryRenderer(QQuickItem* parent = nullptr);
  ~FeatureLayerDictionaryRenderer() override;

  void componentComplete() override;
  static void init();

signals:
  void allLayersLoaded();

private:
  QString m_dataPath;
  int m_loadedLayerCount = 0;
  Esri::ArcGISRuntime::MapQuickView* m_mapView = nullptr;
  Esri::ArcGISRuntime::Geodatabase* m_geodatabase = nullptr;
};

#endif // FEATURELAYERDICTIONARYRENDERER_H
