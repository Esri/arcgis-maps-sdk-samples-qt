# Configure subnetwork trace

Get a server-defined trace configuration for a given tier and modify its traversability scope, add new condition barriers and control what is included in the subnetwork trace result.

![](screenshot.png)

## Use case

While some traces are built from an ad-hoc group of parameters, many are based on a variation of the trace configuration taken from the subnetwork definition. For example, an electrical trace will be based on the trace configuration of the subnetwork, but may add additional clauses to constrain the trace along a single phase. Similarly, a trace in a gas or electric design application may include features with a status of "In Design" that are normally excluded from trace results.

## How to use the sample

The sample loads with a server-defined trace configuration from a tier. Check or uncheck which options to include in the trace - such as containers or barriers. Use the selection boxes to define a new condition network attribute comparison, and then use 'Add' to add the it to the trace configuration. Click 'Trace' to run a subnetwork trace with this modified configuration from a default starting location.

Example barrier conditions for the default dataset:

* 'Transformer Load' Equal '15'
* 'Phases Current' DoesNotIncludeTheValues 'A'
* 'Generation KW' LessThan '50'

## How it works

1. Create a `ServiceGeodatabase` with a feature service URL.
2. Create and load a `UtilityNetwork` with a feature service URL, then get an asset type and a tier by their names.
3. Populate the choice list for the comparison source with the non-system defined `Definition::networkAttributes`. Populate the choice list for the comparison operator with the enum values from `UtilityAttributeComparisonOperator`.
4. Create a `UtilityElement` from this asset type to use as the starting location for the trace.
5. Update the selected barrier expression and the checked options in the UI using this tier's `TraceConfiguration`.
6. When 'Network Attribute' is selected, if its `Domain` is a `CodedValueDomain`, populate the choice list for the comparison value with its `CodedValues`. Otherwise, display a free-form textbox for entering an attribute value.
7. When 'Add' is clicked, create a new `UtilityNetworkAttributeComparison` using the selected comparison source, operator, and selected or typed value. Use the selected source's `NetworkAttribute::dataType` to convert the comparison value to the correct data type.
8. If the Traversability's list of `Barriers` is not empty, create a `UtilityTraceOrCondition` with the existing `Barriers` and the new comparison from Step 6.
9. When 'Trace' is clicked, create `UtilityTraceParameters` passing in `UtilityTraceType::subnetwork` and the default starting location. Set its `TraceConfiguration` with the modified options, selections, and expression; then run a `UtilityNetwork::traceAsync`.
10. When `Reset` is clicked, set the trace configurations expression back to its original value.
11. Display the count of returned `UtilityElementTraceResult::elements`.

## Relevant API

* [CodedValueDomain](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-codedvaluedomain.html)
* [UtilityAssetType](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilityassettype.html)
* [UtilityAttributeComparisonOperator](https://developers.arcgis.com/qt/cpp/api-reference/utilitynetworktypes-h.html#UtilityAttributeComparisonOperator-enum)
* [UtilityCategory](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitycategory.html)
* [UtilityCategoryComparison](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitycategorycomparison.html)
* [UtilityCategoryComparisonOperator](https://developers.arcgis.com/qt/cpp/api-reference/utilitynetworktypes-h.html#UtilityCategoryComparisonOperator-enum)
* [UtilityDomainNetwork](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitydomainnetwork.html)
* [UtilityElement](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilityelement.html)
* [UtilityElementTraceResult](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilityelementtraceresult.html)
* [UtilityNetwork](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitynetwork.html)
* [UtilityNetworkAttribute](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitynetworkattribute.html)
* [UtilityNetworkAttributeComparison](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitynetworkattributecomparison.html)
* [UtilityNetworkDefinition](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitynetworkdefinition.html)
* [UtilityTerminal](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilityterminal.html)
* [UtilityTier](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitytier.html)
* [UtilityTraceAndCondition](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitytraceandcondition.html)
* [UtilityTraceConfiguration](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitytraceconfiguration.html)
* [UtilityTraceOrCondition](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitytraceorcondition.html)
* [UtilityTraceParameters](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitytraceparameters.html)
* [UtilityTraceResult](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitytraceresult.html)
* [UtilityTraceType](https://developers.arcgis.com/qt/cpp/api-reference/utilitynetworktypes-h.html#UtilityTraceType-enum)
* [UtilityTraversability](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-utilitytraversability.html)

## About the data

The [Naperville electrical](https://sampleserver7.arcgisonline.com/server/rest/services/UtilityNetwork/NapervilleElectric/FeatureServer) network feature service, hosted on ArcGIS Online, contains a utility network used to run the subnetwork-based trace shown in this sample.

## Additional information

Using utility network on ArcGIS Enterprise 10.8 requires an ArcGIS Enterprise member account licensed with the [Utility Network user type extension](https://enterprise.arcgis.com/en/portal/latest/administer/windows/license-user-type-extensions.htm#ESRI_SECTION1_41D78AD9691B42E0A8C227C113C0C0BF). Please refer to the [utility network services documentation](https://enterprise.arcgis.com/en/server/latest/publish-services/windows/utility-network-services.htm).

Credentials:
* Username: viewer01
* Password: I68VGU^nMurF

## Tags

category comparison, condition barriers, network analysis, network attribute comparison, subnetwork trace, trace configuration, traversability, utility network, validate consistency
