// [WriteFile Name=DownloadRasterTilesToLocalCache, Category=EditAndManageData]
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

#ifndef EXPORT_TILES
#define EXPORT_TILES

// Qt headers
#include <QQuickItem>
#include <QTemporaryDir>

namespace Esri::ArcGISRuntime
{
  class ExportTileCacheParameters;
  class ExportTileCacheTask;
  class Map;
  class MapQuickView;
  class TileCache;
} // namespace Esri::ArcGISRuntime

class DownloadRasterTilesToLocalCache : public QQuickItem
{
  Q_OBJECT

public:
  explicit DownloadRasterTilesToLocalCache(QQuickItem* parent = nullptr);
  ~DownloadRasterTilesToLocalCache() override;

  void componentComplete() override;
  static void init();
  Q_INVOKABLE void exportTileCacheFromCorners(double xCorner1, double yCorner1, double xCorner2, double yCorner2);
  Q_PROPERTY(int exportTilesProgress READ exportTilesProgress NOTIFY exportTilesProgressChanged)

signals:
  void updateStatus(QString status);
  void hideWindow(int time, bool success);
  void exportTilesProgressChanged();

private:
  void createExportTileCacheTask();
  void displayOutputTileCache(Esri::ArcGISRuntime::TileCache* tileCache);

  inline int exportTilesProgress()
  {
    return m_exportTilesProgress;
  }

  void onDefaultExportTileCacheParametersCompleted_(const Esri::ArcGISRuntime::ExportTileCacheParameters& parameters);

  Esri::ArcGISRuntime::ExportTileCacheTask* m_exportTileCacheTask = nullptr;
  Esri::ArcGISRuntime::Map* m_map = nullptr;
  Esri::ArcGISRuntime::MapQuickView* m_mapView = nullptr;
  QTemporaryDir m_tempPath;
  int m_exportTilesProgress = 0;
};

#endif // EXPORT_TILES
