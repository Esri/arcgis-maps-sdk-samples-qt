# Local Server services

Demonstrates how to start and stop the Local Server and start and stop a local map, feature, and geoprocessing service running on the Local Server.

![](screenshot.png)

## Use case

For executing offline geoprocessing tasks in your apps via an offline (local) server.

## How to use the sample

Click `Start Local Server` to start the Local Server. Click `Stop Local Server` to stop the Local Server.

The `Map Service` combo box lets you to pick a local service that is available.

After browsing for the desired file, click `Start Service` to start the selected service.

When the running service's url appears, select it and click `Open Url`. To stop this running service, click `Stop Service`.

## How it works

1. Create it with `LocalServer::instance` and use `LocalServer::start()` to start the server asynchronously.
2. `LocalServer::statusChanged()` fires whenever the running status of the Local Server changes. Wait for the server to be in the `LocalServerStatus::Started` state.
3. Create and run a local service. Here is an example of running a `LocalMapService`:
    * `new LocalMapService(Url)` creates a local map service with the given URL path to map package (`mpkx` file).
    * `LocalMapService::start()` starts the service asynchronously.
    * The service is added to the `LocalServer` automatically.

To stop a `LocalServer` and stop any `LocalServices` that are added to it:

1. Get any services that are currently running on the local server with `LocalServer::services()`.
2. Loop through all services and stop the selected service (from the dropdown) if it is started.
3. Use `LocalService::status()` to check if the service's status is `LocalServerStatus::Started`.
4. `LocalService::stop()` stops the service asynchronously.
5. `LocalService::statusChanged()` fires whenever the running status of the local service has changed. Wait for all services to be in the `LocalServerStatus::Stopped` state.
6. Stop the local server with `LocalServer::stop()`.

## Relevant API

* [LocalFeatureService](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-localfeatureservice.html)
* [LocalGeoprocessingService](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-localgeoprocessingservice.html)
* [LocalMapService](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-localmapservice.html)
* [LocalServer](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-localserver.html)
* [LocalServerStatus](https://developers.arcgis.com/qt/cpp/api-reference/localservertypes-h.html#LocalServerStatus-enum)
* [LocalService](https://developers.arcgis.com/qt/cpp/api-reference/esri-arcgisruntime-localservice.html)

## Offline Data

Read more about how to set up the sample's offline data [here](http://links.esri.com/ArcGISRuntimeQtSamples#use-offline-data-in-the-samples).

Link | Local Location
---------|-------|
|[PointsOfInterest map package](https://www.arcgis.com/home/item.html?id=92ca5cdb3ff1461384bf80dc008e297b)| `<userhome>`/ArcGIS/Runtime/Data/mpkx/PointsofInterest.mpkx |
|[Contour geoprocessing package](https://www.arcgis.com/home/item.html?id=a680362d6a7447e8afe2b1eb85fcde30)| `<userhome>`/ArcGIS/Runtime/Data/gpkx/Contour.gpkx |

## Additional information

Local Server can be downloaded for Windows and Linux platforms. Local Server is not supported on **macOS**.

## Tags

feature, geoprocessing, local services, map, server, service
