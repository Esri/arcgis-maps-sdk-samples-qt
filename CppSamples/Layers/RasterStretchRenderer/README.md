# Stretch renderer

Use a stretch renderer to enhance the visual contrast of raster data for analysis.

![](screenshot.png)

## Use case

An appropriate stretch renderer can enhance the contrast of raster imagery, allowing the user to control how their data is displayed for efficient imagery analysis.

## How to use the sample

Click 'Edit Renderer' to open the stretch renderer options. Choose one of the stretch parameter types:

* Standard deviation - a linear stretch defined by the standard deviation of the pixel values
* Min-max - a linear stretch based on minimum and maximum pixel values
* Percent clip - a linear stretch between the defined percent clip minimum and percent clip maximum pixel values

Then configure the parameters and click 'Render'.

## How it works

1. Create a `Raster` from a raster file.
2. Create a `RasterLayer` from the `Raster`.
3. Add the layer to the map.
4. Create a `StretchRenderer`, specifying the stretch parameters and other properties.
5. Set the `Renderer` on the `RasterLayer` with `rasterLayer::setRenderer(renderer)`.

## Relevant API

* [ColorRamp](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-colorramp.html)
* [MinMaxStretchParameters](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-minmaxstretchparameters.html)
* [PercentClipStretchParameters](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-percentclipstretchparameters.html)
* [Raster](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-raster.html)
* [RasterLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-rasterlayer.html)
* [StandardDeviationStretchParameters](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-standarddeviationstretchparameters.html)
* [StretchParameters](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-stretchparameters.html)
* [StretchRenderer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-stretchrenderer.html)

## Offline Data

Read more about how to set up the sample's offline data [here](http://links.esri.com/ArcGISRuntimeQtSamples#use-offline-data-in-the-samples).

Link | Local Location
---------|-------|
|[Shasta.tif raster](https://www.arcgis.com/home/item.html?id=c669445e6cb4490b8306f0c170a9cbb1)| `<userhome>`/ArcGIS/Runtime/Data/raster/Shasta.tif |

## About the data

This sample uses a raster imagery tile of an area of forested mountainous terrain and rivers.

## Additional information

See [Stretch function](http://desktop.arcgis.com/en/arcmap/latest/manage-data/raster-and-images/stretch-function.htm) in the *ArcMap* documentation for more information about the types of stretches that can be performed.

## Tags

analysis, deviation, histogram, imagery, interpretation, min-max, percent clip, pixel, raster, stretch, symbology, visualization
