# Show popup

Show predefined popups from a web map.

![](screenshot.png)

## Use case

Many web maps contain predefined popups which are used to display the attributes associated with each feature layer in the map, such as hiking trails, land values, or unemployment rates. You can display text, attachments, images, charts, and web links. Rather than creating new popups to display information, you can easily access and display the predefined popups.

## How to use the sample

Tap on the features to prompt a popup that displays information about the feature.

## How it works

1. Create and load a `Map` using a URL.
2. Set the map to a `MapView` and connect to the `MapQuickView::mouseClicked` signal.
3. Use `GeoView::identifyLayer(layer, x, y, tolerance, allowPopupsOnly, maximumResults)` to identify features.
4. Create a `PopupManager` for each of the result's `Popup`s and append them to a list.
5. Assign the list of popup managers to the `PopupStackView.popupManagers` property.
6. Display the popup stack view.

## Relevant API

* [IdentifyLayerResult](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-identifylayerresult.html)
* [Map](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-map.html)
* [Popup](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-popup.html)
* [PopupView](https://github.com/Esri/arcgis-maps-sdk-toolkit-qt/blob/main/uitools/toolkitcpp/docs/PopupView.md)

## About the data

This sample uses a [feature layer](https://arcgis.com/home/item.html?id=f7a011555feb423397601a47a56665d8) that contains point features for every mountain peak in California with an elevation that exceeds 14,000 feet (4,267.2 meters) above mean sea level. Each feature contains a predefined popup with information about its associated peak, including an image, chart, and feature table data.

## Additional information

In order to use the PopupManager with a QML UI, the PopupManager, PopupAttachmentManager, PopupAttachmentListModel, and PopupAttributeListModel classes must be registered as QML Types. For more information [visit our developer site](https://developers.arcgis.com/qt/latest/cpp/api-reference/esri-arcgisruntime-popupmanager.html#details).

## Tags

feature, feature layer, popup, web map
