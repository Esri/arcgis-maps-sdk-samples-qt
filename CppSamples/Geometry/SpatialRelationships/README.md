# Spatial relationships

Determine spatial relationships between two geometries.

![](screenshot.png)

## Use case

In case of a natural disaster, emergency services can represent the affected areas using polygons. By determining the spatial relationships between these and any other existing features such as populated areas, infrastructure, or natural resources, it is possible to quickly determine which of the existing features might be affected or is in further danger, helping to assess risk and define further action.

## How to use the sample

Select one of the three graphics. The tree view will list the relationships the selected graphic has to the other graphic geometries.

## How it works

1.  Get the geometry from two different graphics. In this example the geometry of the selected graphic is compared to the geometry of each unselected graphic.
2.  Use the methods in `GeometryEngine` to check the relationship between the geometries, e.g. `contains`, `disjoint`, `intersects`, etc. If the method returns `true`, the relationship exists.

## Relevant API

*   [Geometry](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometry.html)
*   [GeometryEngine](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometryengine.html)
*   [GeometryEngine::contains](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometryengine.html#contains)
*   [GeometryEngine::crosses](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometryengine.html#crosses)
*   [GeometryEngine::disjoint](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometryengine.html#disjoint)
*   [GeometryEngine::intersects](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometryengine.html#intersects)
*   [GeometryEngine::overlaps](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometryengine.html#overlaps)
*   [GeometryEngine::touches](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometryengine.html#touches)
*   [GeometryEngine::within](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometryengine.html#within)
*   [GeometryType](https://developers.arcgis.com/qt/cpp/api-reference/geometrytypes-h.html#GeometryType-enum)
*   [Graphic](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphic.html)
*   [Point](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-point.html)
*   [Polygon](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-polygon.html)
*   [Polyline](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-polyline.html)

## Tags

geometries, relationship, spatial analysis
