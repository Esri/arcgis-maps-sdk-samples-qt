# ArcGIS map image layer (URL)

Display a layer from an ArcGIS map image layer service.

![](screenshot.png)

## Use case

Map image layers are also referred to as dynamic map services. These services generate images dynamically on the server and send the resulting image to the requesting client. This is useful when rendering complex cartography or large amounts of data in a connected environment, as the client simply displays the image that the server returns. This can result in more accurate and faster-performing layers.

## How to use the sample

Run the sample and view the map image layer. As you navigate the map, the layer issues image requests for the new map extent. The resulting images are rendered on the screen.

## How it works

1. Create an instance of `ArcGISMap`.
2. Create an `ArcGISMapImageLayer` with the URL to a map image service.
3. Create a `Basemap` with the map image layer.
4. Add the basemap to the `Map`.

## Relevant API

* [ArcGISMapImageLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-arcgismapimagelayer.html)

## Tags

display, image, layer, map
