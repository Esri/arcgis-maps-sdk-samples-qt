# Statistical query

Query a table to get aggregated statistics back for a specific field.

![](screenshot.png)

## Use case

For example, a county boundaries table with population information can be queried to return aggregated results for total, average, maximum, and minimum population, rather than downloading the values for every county and calculating statistics manually.

## How to use the sample

Pan and zoom to define the extent for the query. Use the 'Cities in current extent' checkbox to control whether the query only includes features in the visible extent. Use the 'Cities grater than 5M' checkbox to filter the results to only those cities with a population greater than 5 million people. Click 'Get statistics' to perform the query. The query will return population-based statistics from the combined results of all features matching the query criteria.

## How it works

1. Create a `ServiceFeatureTable` with a URL to the feature service.
2. Create `StatisticsQueryParameters`, and `StatisticDefinition` objects, and add to the parameters.
3. Execute `queryStatisticsAsync` on the `ServiceFeatureTable`. Depending on the state of the two checkboxes, additional parameters are set.
4. Display each `StatisticRecord` in the first returned `QueryStatisticsResult`.

## Relevant API

* [QueryParameters](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-queryparameters.html)
* [ServiceFeatureTable](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-servicefeaturetable.html)
* [StatisticDefinition](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-statisticdefinition.html)
* [StatisticRecord](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-statisticrecord.html)
* [StatisticsQueryParameters](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-statisticsqueryparameters.html)
* [StatisticsQueryResult](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-statisticsqueryresult.html)
* [StatisticType](https://developers.arcgis.com/qt/cpp/api-reference/coretypes-h.html#StatisticType-enum)

## Tags

analysis, average, bounding geometry, filter, intersect, maximum, mean, minimum, query, spatial query, standard deviation, statistics, sum, variance
