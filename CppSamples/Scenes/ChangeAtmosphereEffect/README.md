# Change atmosphere effect

Changes the appearance of the atmosphere in a scene.

![](screenshot.png)

## Use case

Atmosphere effects can be used to adjust the appearance of the sky and horizon in a scene.

## How to use the sample

Select one of the three available atmosphere effects. The sky will change to display the selected atmosphere effect.

## How it works

1. Create a `Scene` and display it in a `SceneQuickView`.
2. Change the atmosphere effect with `SceneQuickView::setAtmosphereEffect`.

## Relevant API

* [AtmosphereEffect](https://developers.arcgis.com/qt/cpp/api-reference/sceneviewtypes-h.html#AtmosphereEffect-enum)
* [Scene](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-scene.html)
* [SceneView](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-sceneview.html)

## Additional information

There are three atmosphere effect options:

- **None** - No atmosphere effect. The sky is rendered black with a starfield consisting of randomly placed white dots.
- **Realistic** - Atmosphere effect applied to both the sky and the surface as viewed from above.
- **Horizon only** - Atmosphere effect applied to the sky (horizon) only. This is the default.

## Tags

atmosphere, horizon, sky
