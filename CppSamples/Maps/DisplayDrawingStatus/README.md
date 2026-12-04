# Display draw status

Get the draw status of your map view or scene view to know when all layers in the map or scene have finished drawing.

![](screenshot.png)

## Use case

You may want to display a loading indicator while layers are loading.

## How to use the sample
The loading indicator appears while the map draws.

## How it works

1. Create a `MapView` and connect to the `MapQuickView::drawStatusChanged` signal.
2. Use `drawStatus` on the to determine draw status.

## Relevant API

* [GeoView::drawStatus](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geoview.html#drawStatus)
* [Map](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-map.html)
* [MapQuickView::drawStatusChanged](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-mapquickview.html#drawStatusChanged)
* [MapView](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-mapview.html)

## Tags

draw, loading, map, render
