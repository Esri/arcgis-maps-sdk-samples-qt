// [WriteFile Name=StatisticalQuery, Category=SearchAndQuery]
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

#ifndef STATISTICALQUERY_H
#define STATISTICALQUERY_H

// Qt headers
#include <QQuickItem>

namespace Esri::ArcGISRuntime
{
  class Map;
  class MapQuickView;
  class ServiceFeatureTable;
  class StatisticsQueryResult;
} // namespace Esri::ArcGISRuntime

class StatisticalQuery : public QQuickItem
{
  Q_OBJECT

public:
  explicit StatisticalQuery(QQuickItem* parent = nullptr);
  ~StatisticalQuery() override = default;

  void componentComplete() override;
  static void init();

  Q_INVOKABLE void queryStatistics(bool extentOnly, bool bigCitiesOnly);

signals:
  void showStatistics(const QString& results);

private:
  void onQueryStatisticsCompleted_(Esri::ArcGISRuntime::StatisticsQueryResult* rawResult);
  Esri::ArcGISRuntime::Map* m_map = nullptr;
  Esri::ArcGISRuntime::MapQuickView* m_mapView = nullptr;
  Esri::ArcGISRuntime::ServiceFeatureTable* m_featureTable = nullptr;
};

#endif // STATISTICALQUERY_H
