# Apply renderer to scene layer

Change the appearance of a 3D object scene layer with different renderers.

![](screenshot.png)

## Use case

The appearance of scene layer features can be changed depending on their individual attributes such as height, type, name, construction date, and so on. 
Applying renderers can reveal patterns in the data, highlight points of interest, or simply conform a scene layer to a specific stylistic theme.

## How to use the sample

Apply various renderer types to the Buildings base layer of the Navigation 3D basemap and observe their differences

* **Null:** the default 3D basemap building appearance
* **Simple:** building fills vary continuously with the `height` attribute. The legend shows the active color stops.
* **Class breaks:** buildings are classified with different colors depending on their numeric height attribute.
* **Unique values:** specific values of the "building" attribute are shown with distinct colors, while all others are light gray.

## How it works

1. Load the Navigation 3D basemap and find its `ArcGISSceneLayer` named `Buildings` in `Basemap::baseLayers()`.
2. Use mesh symbols with replace color mixing and dark edges. For the class breaks and unique values cases, create `MultilayerMeshSymbol` instances using `MaterialFillSymbolLayer` and `SymbolLayerEdges3d`.
3. Create the following renderers:
   * Create a `SimpleRenderer` with `Renderer::fromJson()` using Web Scene JSON. Its `colorInfo` visual variable maps `height` to a continuous color ramp.
   * Create a `ClassBreakRenderer` using the `height` attribute and a list of `ClassBreak` objects distributed across the height range.
   * Create a `UniqueValueRenderer` using the `building` attribute, a list of `UniqueValue` objects to classify specific values with distinct symbols, and a default symbol for all other values.
4. Apply the selected renderer with `ArcGISSceneLayer::setRenderer()`.
5. Build the legend from the assigned renderer. Read the continuous stops from `Renderer::toJson()` and use mesh material colors and renderer labels for discrete entries.
6. Set the layer renderer to `nullptr` to display its default appearance without a custom legend.

## Relevant API

* ArcGISSceneLayer
* ClassBreak
* ClassBreaksRenderer
* MaterialFillSymbolLayer
* MultilayerMeshSymbol
* Renderer
* SimpleRenderer
* SymbolLayerEdges3d
* UniqueValue
* UniqueValueRenderer

## Additional information

The sample uses the [Navigation](https://www.arcgis.com/home/item.html?id=00a5f468dda941d7bf0b51c144aae3f0) 3D basemap which contains a Buildings base layer that defines objects for almost all structures across the world.

## Tags

3D, class breaks, mesh, renderer, scene layer, symbology, unique values, visualization
