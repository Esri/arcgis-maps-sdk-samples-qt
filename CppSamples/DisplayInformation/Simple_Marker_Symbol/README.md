# Simple marker symbol

Show a simple marker symbol on a map.

![](screenshot.png)

## Use case

Customize the appearance of a point suitable for the data. For example, a point on the map styled with a circle could represent a drilled borehole location, whereas a cross could represent the location of an old coal mine shaft.

## How to use the sample

The sample loads with a predefined simple marker symbol, set as a red circle.

## How it works

1.  Create a `SimpleMarkerSymbol(SimpleMarkerSymbolStyle, color, size)`.
2.  Create a `Graphic` passing in a `Point` and the simple marker symbol as parameters.
3.  Add the graphic to the graphics overlay with `graphicsOverlay::graphics()::append(graphic)`.

## Relevant API

*   [Graphic](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphic.html)
*   [GraphicsOverlay](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphicsoverlay.html)
*   [Point](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-point.html)
*   [SimpleMarkerSymbol](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-simplemarkersymbol.html)

## Tags

symbol
