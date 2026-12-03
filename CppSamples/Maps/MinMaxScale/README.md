# Min-Max scale

Restrict zooming between specific scale ranges.

![](screenshot.png)

## Use case

Data may only appear at a certain scale on a map, and may be visually lost if zooming too far in or out. Setting the minimum and maximum scales ensures the zoom extents are appropriately limited for the purposes of the map.

## How to use the sample

Zoom in and out of the map. The zoom extents of the map are limited between the given minimum and maximum scales.

## How it works

1. Create a `Map` object.
2. Set min and max scales of map with `setMaxScale()` and `setMinScale()`.
3. Set the map to a `MapView` object.

## Relevant API

- [Map](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-map.html)
- [Basemap](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-basemap.html)
- [MapView](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-mapview.html)
- [ViewPoint](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-viewpoint.html)

## Tags

area of interest, level of detail, maximum, minimum, scale, viewpoint
