# Add vector tiled layer from custom style

Load ArcGIS vector tiled layers using custom styles.

![](screenshot.png)

## Use case

Vector tile basemaps can be created in ArcGIS Pro and published as offline packages or online services. You can create a custom style tailored to your needs and easily apply them to your map. `ArcGISVectorTiledLayer` has many advantages over traditional raster based basemaps (`ArcGISTiledLayer`), including smooth scaling between different screen DPIs, smaller package sizes, and the ability to rotate symbols and labels dynamically.

## How to use the sample

Pan and zoom to explore the vector tile basemap. Select a theme to see it applied to the vector tile basemap.

## How it works

1. Create a `PortalItem` for each vector tiled layer.
2. Create a `Map` and set the default `Viewpoint`.
3. Export the light and dark offline custom styles.  
    i. Create a `ExportVectorTilesTask` using the portal item.  
    ii. Get the path for where the cache is being stored locally.  
    iii. Return with the cache if the path already exists.  
    iv. Else, create a `ExportVectorTilesJob` by having the task call `ExportStyleResourceCache` with the path as a parameter.  
    v. Start the job.  
    vi. When the job completes, store the result as a `ExportVectorTilesResult`.  
    vii. Return the result's item resource cache.  
4. Update the `Basemap` and `Viewpoint` when a new style is selected.

## Relevant API

* [ExportVectorTilesJob](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-exportvectortilesjob.html)
* [ExportVectorTilesResult](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-exportvectortilesresult.html)
* [ExportVectorTilesTask](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-exportvectortilestask.html)
* [VectorTileCache](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-vectortilecache.html)
* [ArcGISVectorTiledLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-arcgisvectortiledlayer.html)

## Offline data

To set up the sample's offline data, see the [Use offline data in the samples](https://github.com/Esri/arcgis-runtime-samples-qt#use-offline-data-in-the-samples) section of the Qt Samples repository overview.

Link | Local Location
---------|-------|
|[DodgeCity vtpk File](https://www.arcgis.com/home/item.html?id=f4b742a57af344988b02227e2824ca5f)| `<userhome>`/ArcGIS/Runtime/Data/vtpk/dodge_city.vtpk |

## Tags

tiles, vector, vector basemap, vector tiled layer, vector tiles

