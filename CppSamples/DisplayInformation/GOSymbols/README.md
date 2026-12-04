# Add graphics with symbols

Use a symbol style to display a graphic on a graphics overlay.

![](screenshot.png)

## Use case

Allows you to customize a graphic by assigning a unique symbol. For example, you may wish to display individual graphics for different landmarks across a region, and to style each one with a unique symbol.

## How to use the sample

Pan and zoom around the map. Observe the graphics on the map.

## How it works

1. Create a `GraphicsOverlay` and add it to the `MapView`.
2. Create a `Symbol` such as `SimpleMarkerSymbol`, `SimpleLineSymbol` or `SimpleFillSymbol`.
3. Create a `Graphic`, specifying a `Geometry` and a `Symbol`.
4. Add the `Graphic` to the `GraphicsOverlay`.

## Relevant API

* [Geometry](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometry.html)
* [Graphic](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphic.html)
* [GraphicsOverlay](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphicsoverlay.html)
* [SimpleFillSymbol](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-simplefillsymbol.html)
* [SimpleLineSymbol](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-simplelinesymbol.html)
* [SimpleMarkerSymbol](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-simplemarkersymbol.html)

## Additional information

To set a symbol style across a number of graphics (e.g. showing trees as graphics sharing a symbol in a park), see the "Add graphics with renderer" sample.

## Tags

display, fill, graphics, line, marker, overlay, point, symbol
