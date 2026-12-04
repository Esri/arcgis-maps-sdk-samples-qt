# Render multilayer symbols

Show different kinds of multilayer symbols on a map similar to some pre-defined 2D simple symbol styles.

![](screenshot.png)

## Use case

Allows you to customize a graphic with a multilayer symbol. For example, you may want more customizable symbols than the one that is provided with the API to display a unique representation of a landmark.

## How to use the sample

The sample loads multilayer symbols for points, polylines, and polygons.

## How it works

1. Create multilayer symbols for each predefined 2D simple symbol style.
    * For multilayer point symbols, use the `MultilayerPointSymbol` constructor.
    * For multilayer polyline symbols, use the `MultilayerPolylineSymbol` constructor.
    * For multilayer polygon symbols, use the `MultilayerPolygonSymbol` constructor.
2. Create graphics by passing in a geometry and the associated symbol.
3. Add graphics to the graphics overlay with `graphicsOverlay->graphics()->append(graphic)`

## Relevant API

* [Graphic](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphic.html)
* [GraphicsOverlay](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphicsoverlay.html)
* [MultilayerPointSymbol](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-multilayerpointsymbol.html)
* [MultiLayerPolygonSymbol](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-multilayerpolygonsymbol.html)
* [MultiLayerPolylineSymbol](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-multilayerpolylinesymbol.html)
* [PictureMarkerSymbolLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-picturemarkersymbollayer.html)
* [SolidFillSymbolLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-solidfillsymbollayer.html)
* [SolidStrokeSymbolLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-solidstrokesymbollayer.html)
* [VectorMarkerSymbolLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-vectormarkersymbollayer.html)

## About the data

The [campsite picture marker symbol](https://static.arcgis.com/images/Symbols/OutdoorRecreation/Camping.png) is constructed from a URL.

## Tags

graphic, marker, multilayer, picture, symbol
