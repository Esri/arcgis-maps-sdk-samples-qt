# Show exploratory viewshed from camera in scene

Analyze the exploratory viewshed for a camera showing the visible and obstructed areas from an observer's vantage point.

![](screenshot.png)

## Use case

An exploratory viewshed analysis is a type of visual analysis you can perform at the current rendered resolution of a scene. The exploratory viewshed aims to answer the question 'What can I see from a given location?'. The output is an overlay with two different colors - one representing the visible areas (green) and the other representing the obstructed areas (red).

Note: This analysis is a form of "exploratory analysis", which means the results are calculated on the current scale of the data, and the results are generated very quickly but not persisted. If persisted analysis performed at the full resolution of the data is required, consider using a `ViewshedFunction` to perform a viewshed calculation instead.

## How to use the sample

The sample will start with an exploratory viewshed created from the initial camera location, so only the visible (green) portion of the exploratory viewshed will be visible. Move around the scene to see the obstructed (red) portions. Click the 'Update from Camera' button to update the exploratory viewshed to the current camera position.

## How it works

1. Get the current camera from the scene with `SceneView::currentViewpointCamera`.
2. Create an `ExploratoryLocationViewshed`, passing in the `Camera` and a min/max distance.
3. Update the viewshed from a camera.

## Relevant API

* [AnalysisOverlay](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-analysisoverlay.html)
* [ArcGISTiledElevationSource](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-arcgistiledelevationsource.html)
* [Camera](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-camera.html)
* [ExploratoryLocationViewshed](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-exploratorylocationviewshed.html)
* [IntegratedMeshLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-integratedmeshlayer.html)
* [Scene](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-scene.html)
* [SceneView](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-sceneview.html)

## About the data

The scene shows an integrated mesh layer of [Girona, Spain](https://tiles.arcgis.com/tiles/z2tnIkrLQ2BRzr6P/arcgis/rest/services/Girona_Spain/SceneServer) with the [World Elevation source image service](https://elevation3d.arcgis.com/arcgis/rest/services/WorldElevation3D/Terrain3D/ImageServer) both hosted on ArcGIS Online.

## Tags

3D, exploratory viewshed, integrated mesh, Scene, visibility analysis
