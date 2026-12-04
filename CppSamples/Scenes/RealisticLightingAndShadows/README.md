# Realistic lighting and shadows
Show realistic lighting and shadows for the specific date and time of day.

![](screenshot.png)

## Use case
You can use realistic lighting to evaluate the shadow impact of buildings and utility infrastructure on the surrounding community. This could be useful for civil engineers and urban planners, or for events management assessing the impact of building shadows during an outdoor event.

## How to use the sample
Select one of the three available lighting options to display that lighting effect. Adjust the slider to show the lighting effect for a particular time of day. The 3D buildings will display shadows when "Sun light with shadows" is selected.

## How it works
1. Create an `ArcGISSceneLayer` and display it in a `SceneView`.
2. Create a `QDateTime` to define the date and time of day.
3. Set the sun time of the scene view to the specified date and time with `m_sceneView->setSunTime(QDateTime)`.
4. Set the `lightingMode` of the scene view to `NoLight`, `Light`, or `LightAndShadows` with `m_sceneView->setSunLighting(LightingMode)`.

## Relevant API

* [ArcGISSceneLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-arcgisscenelayer.html)
* [LightingMode](https://developers.arcgis.com/qt/cpp/api-reference/sceneviewtypes-h.html#LightingMode-enum)
* [Scene](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-scene.html)
* [SceneView](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-sceneview.html)

## Tags
3D, lighting, realism, realistic, rendering, shadows, sun, time
