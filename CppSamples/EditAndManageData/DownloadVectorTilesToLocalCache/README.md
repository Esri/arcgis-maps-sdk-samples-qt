# Download vector tiles to local cache

Download vector tiles from an online vector tile service to a local cache.

![](screenshot.png)

## Use case

Field workers with limited network connectivity can use exported vector tiles as a basemap for use while offline.

## How to use the sample

When the vector tiled layer loads, zoom in to the extent you want to export. The red box shows the extent that will be exported. Click the "Export area" button to start the job. When finished, a dialog will show the exported result as a new basemap.

## How it works

1. Create an `ArcGISVectorTiledLayer` from the map's base layers.
2. Create an `ExportVectorTilesTask` using the vector tiled layer's URL.
3. Create default `ExportVectorTilesParameters` from the task, specifying extent and maximum scale.
4. Create a `ExportVectorTilesJob` from the task using the parameters, and specifying a vector tile cache path and an item resource path. The resource path is required if you want to export the tiles with the style.
5. Start the job, and once it completes successfully, get the resulting `ExportVectorTilesResult`.
6. Get the `VectorTileCache` and `ItemResourceCache` from the result to create an `ArcGISVectorTiledLayer` that can be displayed to the map view.

## Relevant API

* [ArcGISVectorTiledLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-arcgisvectortiledlayer.html)
* [ExportVectorTilesJob](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-exportvectortilesjob.html)
* [ExportVectorTilesParameters](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-exportvectortilesparameters.html)
* [ExportVectorTilesResult](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-exportvectortilesresult.html)
* [ExportVectorTilesTask](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-exportvectortilestask.html)
* [ItemResourceCache](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-itemresourcecache.html)
* [VectorTileCache](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-vectortilecache.html)

## Additional information

**NOTE:** Downloading tiles for offline use requires authentication with the web map's server. To use this sample, you will require an [ArcGIS Online](https://www.arcgis.com/) account.

Vector tiles have high drawing performance and smaller file size compared to regular tiled layers due to consisting solely of points, lines, and polygons. Visit [Layer types](https://developers.arcgis.com/qt/layers/layer-types/) on the ArcGIS Online Developer's portal to learn more.

## Tags

cache, download, offline, vector, vector tiled layer
