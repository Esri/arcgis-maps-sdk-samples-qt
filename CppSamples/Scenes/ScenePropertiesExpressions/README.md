# Scene properties expressions

Update the orientation of a graphic using expressions based on its attributes.

![](screenshot.png)

## Use case

Instead of reading the attribute and changing the rotation on the symbol for a single graphic (a manual CPU operation), you can bind the rotation to an expression that applies to the whole overlay (an automatic GPU operation). This usually results in a noticeable performance boost (smooth rotations).

## How to use the sample

Adjust the heading and pitch sliders to rotate the cone.

## How it works

1. Create a new graphics overlay.
2. Create a simple renderer and set its scene properties.
3. Set the heading expression to `[HEADING]`.
4. Apply the renderer to the graphics overlay.
5. Create a graphic and add it to the overlay.
6. To update the graphic's rotation, update the `HEADING` or `PITCH` property in the graphic's attributes.

## Relevant API

* [Graphic::attributes](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphic.html#attributes)
* [GraphicsOverlay](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphicsoverlay.html)
* [GraphicsOverlay::setSceneProperties](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphicsoverlay.html#setSceneProperties)
* [RendererSceneProperties::headingExpression](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-renderersceneproperties.html#headingExpression)
* [RendererSceneProperties::pitchExpression](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-renderersceneproperties.html#pitchExpression)
* [SimpleRenderer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-simplerenderer.html)
* [Renderer::sceneProperties](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-renderer.html#sceneProperties)

## Tags

3D, expression, graphics, heading, pitch, rotation, scene, symbology
