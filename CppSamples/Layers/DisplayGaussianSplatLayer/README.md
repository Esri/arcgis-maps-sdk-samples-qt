# Display Gaussian splat layer

Display Gaussian splat layers and adjust the splat budget to balance visual detail and rendering performance.

![Phoenix displayed as a Gaussian splat layer with layer selection and splat budget controls](screenshot.png)

## Use case

Gaussian splatting represents captured environments as photorealistic 3D scenes. When inspecting a city or stadium, you can adjust the rendering budget to balance visual detail with performance on your device.

## How to use the sample

The sample opens at Phoenix. Select Phoenix, Denver Broncos, or Milano City from the layer list. The scene moves to the selected layer's predefined camera position. Select a splat budget factor of 0.25 or 1.0 from the segmented control to compare rendering detail. Selecting another layer retains the current factor. Pan, zoom, and rotate to explore the scene.

## How it works

1. Create a local `Scene` and assign it to a `LocalSceneQuickView`.
2. Create a `GaussianSplatLayer` for each tileset URL and a corresponding `Camera` using a `Point` in Web Mercator.
3. Add all layers to the scene's operational layers and apply the initial layer's camera using `setViewpointCameraAndWait`.
4. Call the static `GaussianSplatLayer::setSplatBudgetFactor` method when a factor is selected.
5. When the selected layer changes, apply its camera without changing the operational layers or budget factor selection. All layers remain attached to the scene.

## Relevant API

* Camera
* GaussianSplatLayer
* LocalSceneView
* Scene

## About the data

The sample uses three hosted Gaussian splat tilesets:

* [Phoenix](https://tiles.arcgis.com/tiles/uujCiiEZAflDbdxE/arcgis/rest/services/Phoenix_IGI_Fugro_3DGaussianSplat_3500ft/3DTilesServer/tileset.json)
* [Denver Broncos](https://tiles.arcgis.com/tiles/6677msI40mnLuuLr/arcgis/rest/services/BroncosDrone2cm/3DTilesServer/tileset.json)
* [Milano City](https://tiles.arcgis.com/tiles/cFEFS0EWrhfDeVw9/arcgis/rest/services/Milano_Gaussian_Large/3DTilesServer/tileset.json)

## Additional information

The splat budget factor is a static setting that affects all Gaussian splat layers in the application, not just the selected layer. The factor controls the rendering budget rather than the physical size of individual splats.

Visible changes between budget factors depend on the dataset, camera position, viewport size, and device. Different factor selections can produce the same detail.

Using the imagery basemap requires an access token. Set the access token in `main.cpp` before running the standalone sample.

## Tags

3D, 3D Tiles, Gaussian splatting, photorealistic, rendering, splat budget, visualization
