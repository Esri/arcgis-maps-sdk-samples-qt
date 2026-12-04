# Display map

Display a map with an imagery basemap.

![](screenshot.png)

## Use case

The map is the fundamental building block of any GIS application and is used to specify how geographic data is organized and communicated to your users.

## How to use the sample

Run the sample to view the map. Pan and zoom to navigate the map.

## How it works

1. Create a `Map` with a basemap using the `BasemapStyle::ArcGISImagery` BasemapStyle.
2. Create a `MapView` object to display the map.
3. Set the map to the map view.

## Relevant API

* [BasemapStyle](https://developers.arcgis.com/qt/cpp/api-reference/maptypes-h.html#BasemapStyle-enum)
* [Map](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-map.html)
* [MapView](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-mapview.html)

## Tags

basemap, map
