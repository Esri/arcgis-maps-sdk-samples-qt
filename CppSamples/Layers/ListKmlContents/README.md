# List KML contents

List the contents of a KML file.

![](screenshot.png)

## Use case

KML files can contain a hierarchy of features, including network links to other KML content. A user may wish to traverse through the contents of KML nodes to know what data is contained within each node and, recursively, their children.

## How to use the sample

The contents of the KML file are shown in a list of buttons. Select a node to zoom to that node and see its child nodes, if it has any. Not all nodes can be zoomed to (e.g. screen overlays).

## How it works

1. Add the KML file to the scene as a layer.
2. Explore the root nodes of the `KmlDataset` recursively to create a view model.
  * Each node is enabled for display at this step. KML files may include nodes that are turned off by default.
3. When a node is selected, use the node's `KmlViewpoint` or `Extent` to determine a viewpoint and set the `SceneView` object's viewpoint to it.

## Relevant API

* [KmlContainer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmlcontainer.html)
* [KmlDataset](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmldataset.html)
* [KmlDocument](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmldocument.html)
* [KmlFolder](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmlfolder.html)
* [KmlGroundOverlay](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmlgroundoverlay.html)
* [KmlLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmllayer.html)
* [KmlNetworkLink](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmlnetworklink.html)
* [KmlNode](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmlnode.html)
* [KmlPhotoOverlay](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmlphotooverlay.html)
* [KmlPlacemark](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmlplacemark.html)
* [KmlScreenOverlay](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmlscreenoverlay.html)
* [KmlViewpoint](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-kmlviewpoint.html)

## Offline data

To set up the sample's offline data, see the [Use offline data in the samples](https://github.com/Esri/arcgis-runtime-samples-qt#use-offline-data-in-the-samples) section of the Qt Samples repository overview.

Link | Local Location
---------|-------|
|[Esri KML Sample Data](https://www.arcgis.com/home/item.html?id=b3ebedc3bed940fa985d824d55c44a2f)| `<userhome>`/ArcGIS/Runtime/Data/kml/esri_kml_sample_data.kmz |

## About the data

This is an example KML file meant to demonstrate how the ArcGIS Maps SDK for Native Apps supports several common features.

## Tags

Keyhole, KML, KMZ, layers, OGC

