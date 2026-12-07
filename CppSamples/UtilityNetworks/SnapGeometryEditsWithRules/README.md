# Snap geometry edits with utility network rules

Use the Geometry Editor to edit geometries using utility network connectivity rules.

![](screenshot.png)

## Use case

A field worker can create new features in a utility network by editing and snapping the vertices of a geometry to existing features on a map. In a gas utility network, gas pipeline features can be represented with the polyline geometry type. Utility networks use geometric coincident-based connectivity to provide pathways for resources. Rule-based snapping uses utility network connectivity rules when editing features based on their asset type and asset group to help maintain network connectivity.

## How to use the sample

To edit a geometry, tap a point geometry to be edited in the map to select it. Then edit the geometry by clicking the button to start the geometry editor.

Snap sources can be enabled and disabled. Snapping will not occur when `SnapRuleBehavior.RulesPreventSnapping` even when the source is enabled.

To interactively snap a vertex to a feature or graphic, ensure that snapping is enabled for the relevant snap source, then move the mouse pointer or drag a vertex close to an existing feature or graphic. If the existing feature or graphic has valid utility network connectivity rules for the asset type that is being created or edited, the edit position will be adjusted to coincide with (or snap to) edges and vertices of its geometry. Click or release the touch pointer to place the vertex at the snapped location.

To discard changes and stop the geometry editor, press the discard button.

To save your edits, press the save button.

## How it works

1. Create a map with `LoadSettings.FeatureTilingMode` set to `EnabledWithFullResolutionWhenSupported`.
2. Create a `Geodatabase` using the mobile geodatabase file location.
3. Display `Geodatabase.FeatureTables` on the map using subtype feature layers.
4. Create a `GeometryEditor` and connect it to the map view.
5. When editing a feature:

    a. Call `SnapRules.CreateAsync(UtilityNetwork, UtilityAssetType)` to get the snap rules associated with a given `UtilityAssetType`.

    b. Use `SyncSourceSettings(SnapRules, SnapSourceEnablingBehavior.SetFromRules)` to populate the `SnapSettings.SourceSettings` with `SnapSourceSettings` enabling the sources with rules.

6. Start the geometry editor with an existing geometry or `GeometryType.Point`.

## Relevant API

* [FeatureLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-featurelayer.html)
* [Geometry](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometry.html)
* [GeometryEditor](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometryeditor.html)
* [GeometryEditorStyle](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-geometryeditorstyle.html)
* [GraphicsOverlay](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-graphicsoverlay.html)
* [MapView](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-mapview.html)
* [SnapRuleBehavior](https://developers.arcgis.com/qt/cpp/api-reference/geometryeditortypes-h.html#SnapRuleBehavior-enum)
* [SnapRules](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-snaprules.html)
* [SnapSettings](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-snapsettings.html)
* [SnapSource](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-snapsource.html)
* [SnapSourceEnablingBehavior](https://developers.arcgis.com/qt/cpp/api-reference/geometryeditortypes-h.html#SnapSourceEnablingBehavior-enum)
* [SnapSourceSettings](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-snapsourcesettings.html)
* [UtilityNetwork](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitynetwork.html)

## Offline data

Read more about how to set up the sample's offline data [here](http://links.esri.com/ArcGISRuntimeQtSamples#use-offline-data-in-the-samples).

Link | Local Location
---------|-------|
|[Naperville gas network](https://www.arcgis.com/home/item.html?id=0fd3a39660d54c12b05d5f81f207dffd)| `<userhome>`/ArcGIS/Runtime/Data/raster/NapervilleGasUtilities.geodatabase |

## About the data

The [Naperville gas network](https://www.arcgis.com/home/item.html?id=0fd3a39660d54c12b05d5f81f207dffd) mobile geodatabase contains a utility network with a set of connectivity rules that can be used to perform geometry edits with rules based snapping.

## Tags

edit, feature, geometry editor, graphics, layers, map, snapping, utility network
