# Open map (URL)

Display a web map.

![](screenshot.png)

## Use case

For displaying web maps stored on ArcGIS Online (e.g. terrestrial ecosystems, as demonstrated in this sample).

## How to use the sample

A web map can be selected from the list. On selection the web map displays in the map view.

## How it works

1. Create a URL comprised of the Organization's Portal URL and the webmap of interest.
2. Create a `Map` using the URL.
3. Set the map to the `MapView`.

## Relevant API

* [Map](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-map.html)
* [MapView](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-mapview.html)
* [Portal](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-portal.html)
* [PortalItem](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-portalitem.html)

## About the data

The web maps accessed by this sample show [Geology for United States](https://arcgis.com/home/item.html?id=92ad152b9da94dee89b9e387dfe21acd), [Terrestrial Ecosystems of the World](https://arcgis.com/home/item.html?id=5be0bc3ee36c4e058f7b3cebc21c74e6) and [Recent Hurricanes, Cyclones and Typhoons](https://arcgis.com/home/item.html?id=064f2e898b094a17b84e4a4cd5e5f549).

## Tags

portal item, web map
