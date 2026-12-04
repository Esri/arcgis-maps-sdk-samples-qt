# Configure electronic navigational charts

Display and configure electronic navigational charts per ENC specification.

![](screenshot.png)

## Use case

The [ENC specification](https://docs.iho.int/iho_pubs/standard/S-57Ed3.1/20ApB1.pdf) describes how hydrographic data should be displayed digitally.

An ENC exchange set is a catalog of data files which can be loaded as cells. The cells contain information on how symbols should be displayed in relation to one another, so as to represent information such as depth and obstacles accurately.

## How to use the sample

When opened, the sample displays an electronic navigational chart. Tap on the map to select Enc features and view the feature's acronyms and descriptions shown in a callout. Tap "Display Settings" and use the options to adjust some of the Enc mariner display settings, such as the colors and symbology.

## How it works

1. To display Enc content:
    1. Create an `EncExchangeSet` using a path to the local ENC exchange set files and load it.
    2. For each dataset returned by `EncExchangeSet::datasets()`, create an `EncCell`, then create an `EncLayer` from that cell.
    3. Append each layer to the map with `map->operationalLayers()->append(encLayer)` and display it in a `MapQuickView`.
2. To select Enc features:
    1. Handle the `MapQuickView::mouseClicked` signal and call your slot (e.g. `onGeoViewTapped`) to get the screen position.
    2. Call `identifyLayersAsync()` on the map view with the screen point.
    3. From each resulting `IdentifyLayerResult`, get the `EncLayer` via `layerContent()` and ENC features via `geoElements()`.
    4. Use `EncLayer::selectFeature()` to select the ENC feature(s).
3. To set Enc display settings:
    1. Get the `EncDisplaySettings` instance via `EncEnvironmentSettings::displaySettings()`.
    2. Access `marinerSettings()`, `textGroupVisibilitySettings()`, and `viewingGroupSettings()` to set their properties (e.g. color scheme, symbolization).
    3. Reset settings using `resetToDefaults()` on each settings object.

## Relevant API

* [EncCell](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-enccell.html)
* [EncDataset](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-encdataset.html)
* [EncDisplaySettings](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-encdisplaysettings.html)
* [EncEnvironmentSettings](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-encenvironmentsettings.html)
* [EncExchangeSet](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-encexchangeset.html)
* [EncLayer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-enclayer.html)
* [EncMarinerSettings](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-encmarinersettings.html)
* [EncTextGroupVisibilitySettings](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-enctextgroupvisibilitysettings.html)
* [EncViewingGroupSettings](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-encviewinggroupsettings.html)
* [IdentifyLayerResult](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-identifylayerresult.html)

## Offline data

This sample downloads the [ENC Exchange Set without updates](https://www.arcgis.com/home/item.html?id=9d2987a825c646468b3ce7512fb76e2d) item from *ArcGIS Online* automatically.

The latest Hydrography Data can be downloaded from the [*Esri Developer* downloads](https://developers.arcgis.com/downloads/). The `S57DataDictionary.xml` file is contained there.

Link | Local Location
---------|-------|
|[Exchange Set](https://www.arcgis.com/home/item.html?id=9d2987a825c646468b3ce7512fb76e2d)| `<userhome>`/ArcGIS/Runtime/Data/ENC/ExchangeSetwithoutUpdates |
|[Hydrography](https://www.arcgis.com/home/item.html?id=af74ccbb69c846ef97085e4bebd3e76a)| `<userhome>`/ArcGIS/Runtime/Data/ENC/hydrography |

## Tags

ENC, hydrography, identify, IHO, layers, maritime, nautical chart, S-52, S-57, select, settings, symbology
