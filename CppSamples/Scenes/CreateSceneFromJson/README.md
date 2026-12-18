# Create Scene From JSON

Create a 3D scene from JSON and edit its definition at runtime to see changes to the camera, basemap, or layers.

![](screenshot.png)

## How to use the sample

Select the arrow on the right edge of the scene to open the JSON editor. The editor starts with `GlobalTestScene.json`. Use **Load Global JSON** or **Load Local JSON** to replace the editor contents with the corresponding example. The displayed scene stays unchanged until you select **Create Scene From JSON**.

Try changing `initialState.viewpoint.camera.heading` to `90` before applying a scene. Use **Dark mode** to switch the editor theme, or collapse the editor to return to the full-width scene without losing your edits.

The editor reports JSON syntax errors with a line and column. If the SDK cannot create or load a replacement scene, the current scene stays visible.

## How it works

1. Read the global and local scene definitions from bundled Qt resources.
2. Parse the editor text with `QJsonDocument::fromJson` to check the syntax and require a top-level object.
3. Pass the JSON to `Scene::fromJson` and call `load` on the resulting `Scene`.
4. On successful load, choose `SceneView` or `LocalSceneView` based on `Scene::viewingMode`. A QML `Loader` creates the matching view when the mode changes and reuses it otherwise. Call `setArcGISScene` on that view.

## Relevant API

 - LocalSceneView
 - Scene
 - SceneView

## Additional information

The syntax check does not validate the full [Web Scene specification](https://developers.arcgis.com/web-scene-specification/objects/webscene/). The bundled scenes use online services. Individual layers may require credentials and can fail independently of the scene.

## Tags

3D, JSON, scene, web scene
