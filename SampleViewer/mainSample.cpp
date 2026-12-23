// [Legal]
// Copyright 2025 Esri.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
// http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
// [Legal]

#include "pch.hpp" // IWYU pragma: keep

// Qt headers
#include <QApplication>
#include <QDir>
#include <QGuiApplication>
#include <QJSEngine>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QtGlobal>

#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
#include <QFontDatabase>
#endif

#include <QtWebView>

#include "ArcGISRuntimeEnvironment.h"
#include "ArcGISQt_global.h" // IWYU pragma: keep - for LOCALSERVER_SUPPORTED

#include "SampleManager.h"

#include "CategoryListModel.h"
#include "DataItem.h"
#include "DataItemListModel.h"
#include "Esri/ArcGISRuntime/Toolkit/register.h"
#include "Sample.h"
#include "SampleCategory.h"
#include "SampleListModel.h"
#include "SampleSearchFilterModel.h"
#include "SearchFilterCriteria.h"
#include "SourceCode.h"
#include "SourceCodeListModel.h"
#include "SyntaxHighlighter/SyntaxHighlighter.h"
#include "TextDocumentUtils.h"
#include "../CppSamples/Layers/AddAPointSceneLayer/AddAPointSceneLayer.h"
#include "../CppSamples/Layers/AddIntegratedMeshLayer/AddIntegratedMeshLayer.h"
#include "../CppSamples/Layers/ControlAnnotationSublayerVisibility/ControlAnnotationSublayerVisibility.h"
#include "../CppSamples/Layers/DisplayClusters/DisplayClusters.h"

#ifdef ESRI_BUILD
#include "buildnum.h"
#endif

#ifdef PERFORMANCE_MONITOR
#include "PerformanceMonitor.h"
#include "SampleViewerPerfAdapter.h"
#endif // PERFORMANCE_MONITOR

// All Samples
#include "../CppSamples/Accessibility/NavigateMapViewAndIdentifyFeaturesWithKeyboard/NavigateMapViewAndIdentifyFeaturesWithKeyboard.h"
#include "../CppSamples/Accessibility/UpdateLabelsAndSymbolsToScaleForVisualAccessibility/UpdateLabelsAndSymbolsToScaleForVisualAccessibility.h"
#include "../CppSamples/Analysis/AnalyzeHotspots/AnalyzeHotspots.h"
#include "../CppSamples/Analysis/ApplyMapAlgebra/ApplyMapAlgebra.h"
#include "../CppSamples/Analysis/Buffer/Buffer.h"
#include "../CppSamples/Analysis/ControlMapAlgebraInputsWithFloatSuppliers/ControlMapAlgebraInputsWithFloatSuppliers.h"
#include "../CppSamples/Analysis/AnalyzeTerrainSuitabilityWithSlopeAndAspect/AnalyzeTerrainSuitabilityWithSlopeAndAspect.h"
#include "../CppSamples/Analysis/ConvexHull/ConvexHull.h"
#include "../CppSamples/Analysis/DistanceMeasurementAnalysis/DistanceMeasurementAnalysis.h"
#include "../CppSamples/Analysis/GetFieldFunctionValueFromAPoint/GetFieldFunctionValueFromAPoint.h"
#include "../CppSamples/Analysis/NearestVertex/NearestVertex.h"
#include "../CppSamples/Analysis/ServiceArea/ServiceArea.h"
#include "../CppSamples/Analysis/ShowExploratoryLineOfSightBetweenGeoElements/ShowExploratoryLineOfSightBetweenGeoElements.h"
#include "../CppSamples/Analysis/ShowExploratoryLineOfSightBetweenPoints/ShowExploratoryLineOfSightBetweenPoints.h"
#include "../CppSamples/Analysis/ShowExploratoryViewshedFromCameraInScene/ShowExploratoryViewshedFromCameraInScene.h"
#include "../CppSamples/Analysis/ShowExploratoryViewshedFromGeoElementInScene/ShowExploratoryViewshedFromGeoElementInScene.h"
#include "../CppSamples/Analysis/ShowExploratoryViewshedFromPointInScene/ShowExploratoryViewshedFromPointInScene.h"
#include "../CppSamples/Analysis/ShowLineOfSightAnalysisInMap/ShowLineOfSightAnalysisInMap.h"
#include "../CppSamples/Analysis/ShowInteractiveViewshedWithAnalysisOverlay/ShowInteractiveViewshedWithAnalysisOverlay.h"
#include "../CppSamples/Analysis/ShowViewshedCalculatedFromGeoprocessingTask/ShowViewshedCalculatedFromGeoprocessingTask.h"
#include "../CppSamples/Analysis/SpatialRelationships/SpatialRelationships.h"
#include "../CppSamples/CloudAndPortal/CreateAndSaveMap/CreateAndSaveMap.h"
#include "../CppSamples/CloudAndPortal/IntegratedWindowsAuthentication/IntegratedWindowsAuthentication.h"
#include "../CppSamples/CloudAndPortal/TokenAuthentication/TokenAuthentication.h"
#include "../CppSamples/EditAndManageData/AddFeaturesWithSharedTemplates/AddFeaturesWithSharedTemplates.h"
#include "../CppSamples/EditAndManageData/ApplyScheduledMapUpdates/ApplyScheduledMapUpdates.h"
#include "../CppSamples/EditAndManageData/ClipGeometry/ClipGeometry.h"
#include "../CppSamples/EditAndManageData/ContingentValues/ContingentValues.h"
#include "../CppSamples/EditAndManageData/CreateAndEditGeometries/CreateAndEditGeometries.h"
#include "../CppSamples/EditAndManageData/CreateAndSaveKmlFile/CreateAndSaveKmlFile.h"
#include "../CppSamples/EditAndManageData/CreateGeometries/CreateGeometries.h"
#include "../CppSamples/EditAndManageData/CreateKmlMultiTrack/CreateKmlMultiTrack.h"
#include "../CppSamples/EditAndManageData/CreateMobileGeodatabase/CreateMobileGeodatabase.h"
#include "../CppSamples/EditAndManageData/CutGeometry/CutGeometry.h"
#include "../CppSamples/EditAndManageData/DensifyAndGeneralize/DensifyAndGeneralize.h"
#include "../CppSamples/EditAndManageData/DownloadPreplannedMap/DownloadPreplannedMap.h"
#include "../CppSamples/EditAndManageData/DownloadRasterTilesToLocalCache/DownloadRasterTilesToLocalCache.h"
#include "../CppSamples/EditAndManageData/DownloadVectorTilesToLocalCache/DownloadVectorTilesToLocalCache.h"
#include "../CppSamples/EditAndManageData/EditAndSyncFeatures/EditAndSyncFeatures.h"
#include "../CppSamples/EditAndManageData/EditFeatureAttachments/EditFeatureAttachments.h"
#include "../CppSamples/EditAndManageData/EditFeaturesWithFeatureLinkedAnnotation/EditFeaturesWithFeatureLinkedAnnotation.h"
#include "../CppSamples/EditAndManageData/EditGeodatabaseWithTransactions/EditGeodatabaseWithTransactions.h"
#include "../CppSamples/EditAndManageData/DisplayGeometryEditorInformationDuringInteraction/DisplayGeometryEditorInformationDuringInteraction.h"
#include "../CppSamples/EditAndManageData/EditGeometriesWithProgrammaticReticleTool/EditGeometriesWithProgrammaticReticleTool.h"
#include "../CppSamples/EditAndManageData/EditWithBranchVersioning/EditWithBranchVersioning.h"
#include "../CppSamples/EditAndManageData/FormatCoordinates/FormatCoordinates.h"
#include "../CppSamples/EditAndManageData/GenerateGeodatabaseReplicaFromFeatureService/GenerateGeodatabaseReplicaFromFeatureService.h"
#include "../CppSamples/EditAndManageData/GenerateOfflineMap/GenerateOfflineMap.h"
#include "../CppSamples/EditAndManageData/GenerateOfflineMap_Overrides/GenerateOfflineMap_Overrides.h"
#include "../CppSamples/EditAndManageData/GenerateOfflineMapLocalBasemap/GenerateOfflineMapLocalBasemap.h"
#include "../CppSamples/EditAndManageData/ListKmlContents/ListKmlContents.h"
#include "../CppSamples/EditAndManageData/ListTransformations/ListTransformations.h"
#include "../CppSamples/EditAndManageData/ManageFeaturesFeatureService/ManageFeaturesFeatureService.h"
#include "../CppSamples/EditAndManageData/OpenMobileMap_MapPackage/OpenMobileMap_MapPackage.h"
#include "../CppSamples/EditAndManageData/ProjectGeometry/ProjectGeometry.h"
#include "../CppSamples/EditAndManageData/ShowPopup/ShowPopup.h"
#include "../CppSamples/EditAndManageData/SnapGeometryEdits/SnapGeometryEdits.h"
#include "../CppSamples/EditAndManageData/SpatialOperations/SpatialOperations.h"
#include "../CppSamples/EditAndManageData/TileCacheLayer/TileCacheLayer.h"
#include "../CppSamples/Layers/AddBuildingSceneLayer/AddBuildingSceneLayer.h"
#include "../CppSamples/Layers/AddCustomDynamicEntityDataSource/AddCustomDynamicEntityDataSource.h"
#include "../CppSamples/Layers/AddDynamicEntityLayer/AddDynamicEntityLayer.h"
#include "../CppSamples/Layers/AddGaussianSplatLayer/AddGaussianSplatLayer.h"
#include "../CppSamples/Layers/AddKmlLayer/AddKmlLayer.h"
#include "../CppSamples/Layers/ApplyMosaicRuleToRasters/ApplyMosaicRuleToRasters.h"
#include "../CppSamples/Layers/ArcGISMapImageLayerUrl/ArcGISMapImageLayerUrl.h"
#include "../CppSamples/Layers/ArcGISTiledLayerUrl/ArcGISTiledLayerUrl.h"
#include "../CppSamples/Layers/BrowseOGCAPIFeatureService/BrowseOGCAPIFeatureService.h"
#include "../CppSamples/Layers/BrowseWfsLayers/BrowseWfsLayers.h"
#include "../CppSamples/Layers/ChangeSublayerVisibility/ChangeSublayerVisibility.h"
#include "../CppSamples/Layers/ConfigureClusters/ConfigureClusters.h"
#include "../CppSamples/Layers/ConfigureElectronicNavigationalCharts/ConfigureElectronicNavigationalCharts.h"
#include "../CppSamples/Layers/DisplayAnnotation/DisplayAnnotation.h"
#include "../CppSamples/Layers/DisplayDimensions/DisplayDimensions.h"
#include "../CppSamples/Layers/DisplayFeatureLayers/DisplayFeatureLayers.h"
#include "../CppSamples/Layers/DisplayKmlNetworkLinks/DisplayKmlNetworkLinks.h"
#include "../CppSamples/Layers/DisplayOgcApiFeatureCollection/DisplayOgcApiFeatureCollection.h"
#include "../CppSamples/Layers/DisplaySceneLayer/DisplaySceneLayer.h"
#include "../CppSamples/Layers/DisplaySubtypeFeatureLayer/DisplaySubtypeFeatureLayer.h"
#include "../CppSamples/Layers/DisplayWfsLayer/DisplayWfsLayer.h"
#include "../CppSamples/Layers/FeatureCollectionLayerFromPortal/FeatureCollectionLayerFromPortal.h"
#include "../CppSamples/Layers/FeatureCollectionLayerQuery/FeatureCollectionLayerQuery.h"
#include "../CppSamples/Layers/Feature_Collection_Layer/Feature_Collection_Layer.h"
#include "../CppSamples/Layers/FilterBuildingSceneLayer/FilterBuildingSceneLayer.h"
#include "../CppSamples/Layers/GroupLayers/GroupLayers.h"
#include "../CppSamples/Layers/IdentifyKmlFeatures/IdentifyKmlFeatures.h"
#include "../CppSamples/Layers/IdentifyRasterCell/IdentifyRasterCell.h"
#include "../CppSamples/Layers/LoadWfsXmlQuery/LoadWfsXmlQuery.h"
#include "../CppSamples/Layers/OSM_Layer/OSM_Layer.h"
#include "../CppSamples/Layers/RasterLayerFile/RasterLayerFile.h"
#include "../CppSamples/Layers/RasterLayerGeoPackage/RasterLayerGeoPackage.h"
#include "../CppSamples/Layers/RasterLayerService/RasterLayerService.h"
#include "../CppSamples/Layers/ReadGeoPackage/ReadGeoPackage.h"
#include "../CppSamples/Layers/WMTS_Layer/WMTS_Layer.h"
#include "../CppSamples/Layers/Web_Tiled_Layer/Web_Tiled_Layer.h"
#include "../CppSamples/Layers/WmsLayerUrl/WmsLayerUrl.h"
#include "../CppSamples/Maps/BrowseBuildingFloors/BrowseBuildingFloors.h"
#include "../CppSamples/Maps/ChangeBasemap/ChangeBasemap.h"
#include "../CppSamples/Maps/ChangeViewpoint/ChangeViewpoint.h"
#include "../CppSamples/Maps/ConfigureBasemapStyleLanguage/ConfigureBasemapStyleLanguage.h"
#include "../CppSamples/Maps/CreateDynamicBasemapGallery/CreateDynamicBasemapGallery.h"
#include "../CppSamples/Maps/DisplayDeviceLocation/DisplayDeviceLocation.h"
#include "../CppSamples/Maps/DisplayDeviceLocationWithNmeaDataSources/DisplayDeviceLocationWithNmeaDataSources.h"
#include "../CppSamples/Maps/DisplayDrawingStatus/DisplayDrawingStatus.h"
#include "../CppSamples/Maps/DisplayLayerViewDrawState/DisplayLayerViewDrawState.h"
#include "../CppSamples/Maps/DisplayMap/DisplayMap.h"
#include "../CppSamples/Maps/DisplayOverviewMap/DisplayOverviewMap.h"
#include "../CppSamples/Maps/Geotriggers/Geotriggers.h"
#include "../CppSamples/Maps/HonorMobileMapPackageExpiration/HonorMobileMapPackageExpiration.h"
#include "../CppSamples/Maps/ManageBookmarks/ManageBookmarks.h"
#include "../CppSamples/Maps/ManageOperationalLayers/DrawOrderLayerListModel.h"
#include "../CppSamples/Maps/ManageOperationalLayers/ManageOperationalLayers.h"
#include "../CppSamples/Maps/MapLoaded/MapLoaded.h"
#include "../CppSamples/Maps/MapReferenceScale/MapReferenceScale.h"
#include "../CppSamples/Maps/MapRotation/MapRotation.h"
#include "../CppSamples/Maps/MinMaxScale/MinMaxScale.h"
#include "../CppSamples/Maps/MobileMap_SearchAndRoute/MobileMap_SearchAndRoute.h"
#include "../CppSamples/Maps/OpenMapUrl/OpenMapUrl.h"
#include "../CppSamples/Maps/SetInitialMapArea/SetInitialMapArea.h"
#include "../CppSamples/Maps/SetInitialMapLocation/SetInitialMapLocation.h"
#include "../CppSamples/Maps/SetMapSpatialReference/SetMapSpatialReference.h"
#include "../CppSamples/Maps/SetMaxExtent/SetMaxExtent.h"
#include "../CppSamples/Maps/ShowCallout/ShowCallout.h"
#include "../CppSamples/Maps/ShowDeviceLocationUsingIndoorPositioning/ShowDeviceLocationUsingIndoorPositioning.h"
#include "../CppSamples/Maps/ShowLocationHistory/ShowLocationHistory.h"
#include "../CppSamples/Maps/ShowMagnifier/ShowMagnifier.h"
#include "../CppSamples/Maps/TakeScreenshot/MapImageProvider.h"
#include "../CppSamples/Maps/TakeScreenshot/TakeScreenshot.h"
#include "../CppSamples/RoutingAndLogistics/ClosestFacility/ClosestFacility.h"
#include "../CppSamples/RoutingAndLogistics/DisplayRouteLayer/DisplayRouteLayer.h"
#include "../CppSamples/RoutingAndLogistics/FindClosestFacilityToMultipleIncidentsService/FindClosestFacilityToMultipleIncidentsService.h"
#include "../CppSamples/RoutingAndLogistics/FindRoute/FindRoute.h"
#include "../CppSamples/RoutingAndLogistics/FindServiceAreasForMultipleFacilities/FindServiceAreasForMultipleFacilities.h"
#include "../CppSamples/RoutingAndLogistics/NavigateARouteWithRerouting/NavigateARouteWithRerouting.h"
#include "../CppSamples/RoutingAndLogistics/NavigateRoute/NavigateRoute.h"
#include "../CppSamples/RoutingAndLogistics/OfflineRouting/OfflineRouting.h"
#include "../CppSamples/RoutingAndLogistics/RouteAroundBarriers/RouteAroundBarriers.h"
#include "../CppSamples/Scenes/Add3DTilesLayer/Add3DTilesLayer.h"
#include "../CppSamples/Scenes/Animate3DSymbols/Animate3DSymbols.h"
#include "../CppSamples/Scenes/ApplyPointCloudRendererAndFilter/ApplyPointCloudRendererAndFilter.h"
#include "../CppSamples/Scenes/ApplyRendererToSceneLayer/ApplyRendererToSceneLayer.h"
#include "../CppSamples/Scenes/ChangeAtmosphereEffect/ChangeAtmosphereEffect.h"
#include "../CppSamples/Scenes/ChooseCameraController/ChooseCameraController.h"
#include "../CppSamples/Scenes/ConfigureSceneEnvironment/ConfigureSceneEnvironment.h"
#include "../CppSamples/Scenes/CreateTerrainSurfaceFromLocalRaster/CreateTerrainSurfaceFromLocalRaster.h"
#include "../CppSamples/Scenes/CreateTerrainSurfaceFromLocalTilePackage/CreateTerrainSurfaceFromLocalTilePackage.h"
#include "../CppSamples/Scenes/DisplayLocalSceneView/DisplayLocalSceneView.h"
#include "../CppSamples/Scenes/DisplayScene/DisplayScene.h"
#include "../CppSamples/Scenes/DisplayWebSceneFromPortalItem/DisplayWebSceneFromPortalItem.h"
#include "../CppSamples/Scenes/DistanceCompositeSymbol/DistanceCompositeSymbol.h"
#include "../CppSamples/Scenes/ExtrudeGraphics/ExtrudeGraphics.h"
#include "../CppSamples/Scenes/FilterFeaturesInScene/FilterFeaturesInScene.h"
#include "../CppSamples/Scenes/GetElevationAtPoint/GetElevationAtPoint.h"
#include "../CppSamples/Scenes/OpenMobileScenePackage/OpenMobileScenePackage.h"
#include "../CppSamples/Scenes/OrbitCameraAroundObject/OrbitCameraAroundObject.h"
#include "../CppSamples/Scenes/RealisticLightingAndShadows/RealisticLightingAndShadows.h"
#include "../CppSamples/Scenes/SceneLayerSelection/SceneLayerSelection.h"
#include "../CppSamples/Scenes/SetSurfacePlacementMode/SetSurfacePlacementMode.h"
#include "../CppSamples/Scenes/SyncMapViewSceneView/SyncMapViewSceneView.h"
#include "../CppSamples/Scenes/TerrainExaggeration/TerrainExaggeration.h"
#include "../CppSamples/Scenes/ViewContentBeneathTerrainSurface/ViewContentBeneathTerrainSurface.h"
#include "../CppSamples/Scenes/ViewPointCloudDataOffline/ViewPointCloudDataOffline.h"
#include "../CppSamples/SearchAndQuery/FeatureLayerQuery/FeatureLayerQuery.h"
#include "../CppSamples/SearchAndQuery/FeatureLayerSelection/FeatureLayerSelection.h"
#include "../CppSamples/SearchAndQuery/FilterByDefinitionExpressionOrDisplayFilter/FilterByDefinitionExpressionOrDisplayFilter.h"
#include "../CppSamples/SearchAndQuery/FindAddress/FindAddress.h"
#include "../CppSamples/SearchAndQuery/FindPlace/FindPlace.h"
#include "../CppSamples/SearchAndQuery/IdentifyLayers/IdentifyLayers.h"
#include "../CppSamples/SearchAndQuery/ListRelatedFeatures/ListRelatedFeatures.h"
#include "../CppSamples/SearchAndQuery/OfflineGeocode/OfflineGeocode.h"
#include "../CppSamples/SearchAndQuery/QueryFeaturesWithArcadeExpression/QueryFeaturesWithArcadeExpression.h"
#include "../CppSamples/SearchAndQuery/QueryMapImageSublayer/QueryMapImageSublayer.h"
#include "../CppSamples/SearchAndQuery/QueryOGCAPICQLFilters/QueryOGCAPICQLFilters.h"
#include "../CppSamples/SearchAndQuery/ReverseGeocodeOnline/ReverseGeocodeOnline.h"
#include "../CppSamples/SearchAndQuery/SearchDictionarySymbolStyle/SearchDictionarySymbolStyle.h"
#include "../CppSamples/SearchAndQuery/QueryDynamicEntities/QueryDynamicEntities.h"
#include "../CppSamples/SearchAndQuery/StatisticalQuery/StatisticalQuery.h"
#include "../CppSamples/SearchAndQuery/StatisticalQueryGroupSort/StatisticalQueryGroupSort.h"
#include "../CppSamples/SearchAndQuery/ToggleBetweenFeatureRequestModes/ToggleBetweenFeatureRequestModes.h"
#include "../CppSamples/UtilityNetworks/ConfigureSubnetworkTrace/ConfigureSubnetworkTrace.h"
#include "../CppSamples/UtilityNetworks/CreateLoadReport/CreateLoadReport.h"
#include "../CppSamples/UtilityNetworks/DisplayContentOfUtilityNetworkContainer/DisplayContentOfUtilityNetworkContainer.h"
#include "../CppSamples/UtilityNetworks/DisplayUtilityAssociations/DisplayUtilityAssociations.h"
#include "../CppSamples/UtilityNetworks/PerformValveIsolationTrace/PerformValveIsolationTrace.h"
#include "../CppSamples/UtilityNetworks/SnapGeometryEditsWithRules/SnapGeometryEditsWithRules.h"
#include "../CppSamples/UtilityNetworks/TraceUtilityNetwork/TraceUtilityNetwork.h"
#include "../CppSamples/UtilityNetworks/ValidateUtilityNetworkTopology/ValidateUtilityNetworkTopology.h"
#include "../CppSamples/Visualization/AddGraphicsWithRenderer/AddGraphicsWithRenderer.h"
#include "../CppSamples/Visualization/AddVectorTiledLayerFromCustomStyle/AddVectorTiledLayerFromCustomStyle.h"
#include "../CppSamples/Visualization/AnimateImagesWithImageOverlay/AnimateImagesWithImageOverlay.h"
#include "../CppSamples/Visualization/ApplyUniqueValuesWithAlternateSymbols/ApplyUniqueValuesWithAlternateSymbols.h"
#include "../CppSamples/Visualization/BlendRasterLayer/BlendRasterLayer.h"
#include "../CppSamples/Visualization/BuildLegend/BuildLegend.h"
#include "../CppSamples/Visualization/ChangeSublayerRenderer/ChangeSublayerRenderer.h"
#include "../CppSamples/Visualization/ControlTimeExtentTimeSlider/ControlTimeExtentTimeSlider.h"
#include "../CppSamples/Visualization/CreateSymbolStylesFromWebStyles/CreateSymbolStylesFromWebStyles.h"
#include "../CppSamples/Visualization/CustomDictionaryStyle/CustomDictionaryStyle.h"
#include "../CppSamples/Visualization/EditKmlGroundOverlay/EditKmlGroundOverlay.h"
#include "../CppSamples/Visualization/FeatureLayerChangeRenderer/FeatureLayerChangeRenderer.h"
#include "../CppSamples/Visualization/FeatureLayerDictionaryRenderer/FeatureLayerDictionaryRenderer.h"
#include "../CppSamples/Visualization/FeatureLayerExtrusion/FeatureLayerExtrusion.h"
#include "../CppSamples/Visualization/FeatureLayerRenderingModeMap/FeatureLayerRenderingModeMap.h"
#include "../CppSamples/Visualization/FeatureLayerRenderingModeScene/FeatureLayerRenderingModeScene.h"
#include "../CppSamples/Visualization/FilterMosaicDatasetRasterByTimeExtent/FilterMosaicDatasetRasterByTimeExtent.h"
#include "../CppSamples/Visualization/GeodesicOperations/GeodesicOperations.h"
#include "../CppSamples/Visualization/GODictionaryRenderer/GODictionaryRenderer.h"
#include "../CppSamples/Visualization/GODictionaryRenderer_3D/GODictionaryRenderer_3D.h"
#include "../CppSamples/Visualization/GOSymbols/GOSymbols.h"
#include "../CppSamples/Visualization/Hillshade_Renderer/Hillshade_Renderer.h"
#include "../CppSamples/Visualization/IdentifyGraphics/IdentifyGraphics.h"
#include "../CppSamples/Visualization/Picture_Marker_Symbol/Picture_Marker_Symbol.h"
#include "../CppSamples/Visualization/PlayAKmlTour/PlayAKmlTour.h"
#include "../CppSamples/Visualization/RasterColormapRenderer/RasterColormapRenderer.h"
#include "../CppSamples/Visualization/RasterFunctionService/RasterFunctionService.h"
#include "../CppSamples/Visualization/RasterRenderingRule/RasterRenderingRule.h"
#include "../CppSamples/Visualization/RasterRgbRenderer/RasterRgbRenderer.h"
#include "../CppSamples/Visualization/RasterStretchRenderer/RasterStretchRenderer.h"
#include "../CppSamples/Visualization/ReadSymbolsFromMobileStyle/ReadSymbolsFromMobileStyle.h"
#include "../CppSamples/Visualization/RenderMultilayerSymbols/RenderMultilayerSymbols.h"
#include "../CppSamples/Visualization/ScenePropertiesExpressions/ScenePropertiesExpressions.h"
#include "../CppSamples/Visualization/ShowGrid/ShowGrid.h"
#include "../CppSamples/Visualization/ShowLabelsOnLayerIn3D/ShowLabelsOnLayerIn3D.h"
#include "../CppSamples/Visualization/ShowLabelsOnLayers/ShowLabelsOnLayers.h"
#include "../CppSamples/Visualization/Simple_Marker_Symbol/Simple_Marker_Symbol.h"
#include "../CppSamples/Visualization/Simple_Renderer/Simple_Renderer.h"
#include "../CppSamples/Visualization/StyleWmsLayer/StyleWmsLayer.h"
#include "../CppSamples/Visualization/SymbolizeShapefile/SymbolizeShapefile.h"
#include "../CppSamples/Visualization/Symbols/Symbols.h"
#include "../CppSamples/Visualization/Unique_Value_Renderer/Unique_Value_Renderer.h"

#ifdef LOCALSERVER_SUPPORTED
#include "../CppSamples/LocalServer/LocalServerGeoprocessing/LocalServerGeoprocessing.h"
#include "../CppSamples/LocalServer/LocalServerFeatureLayer/LocalServerFeatureLayer.h"
#include "../CppSamples/LocalServer/LocalServerMapImageLayer/LocalServerMapImageLayer.h"
#include "../CppSamples/LocalServer/LocalServerServices/LocalServerServices.h"
#endif // LOCALSERVER_SUPPORTED

#ifdef SHOW_PORTAL_SAMPLES
#include "../CppSamples/CloudAndPortal/SearchForWebmap/SearchForWebmap.h"
#include "../CppSamples/CloudAndPortal/AddItemsToPortal/AddItemsToPortal.h"
#include "../CppSamples/CloudAndPortal/PortalUserInfo/PortalUserInfo.h"
#include "../CppSamples/Maps/ShowOrgBasemaps/ShowOrgBasemaps.h"
#endif // HIDE_PORTAL_SAMPLES

#ifdef SHOW_RASTER_FUNCTION_SAMPLE
#include "../CppSamples/Visualization/RasterFunctionFile/RasterFunctionFile.h"
#endif // SHOW_RASTER_FUNCTION_SAMPLE

#define STRINGIZE(x) #x
#define QUOTE(x) STRINGIZE(x)

QObject* esriSampleManagerProvider(QQmlEngine* engine, QJSEngine* scriptEngine);
QObject* syntaxHighlighterProvider(QQmlEngine* engine, QJSEngine* scriptEngine);
QObject* textDocumentUtilsProvider(QQmlEngine* engine, QJSEngine* scriptEngine);
void registerClasses();
void registerCppSampleClasses();

int main(int argc, char* argv[])
{
  QtWebView::initialize();

  QGuiApplication::setApplicationName("ArcGIS Maps Qt Samples");
  QGuiApplication::setOrganizationName("Esri");
  QApplication app(argc, argv);

#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
  if (qEnvironmentVariableIsSet("ESRI_AUTOMATION_TEST_SUSE_FONT_PATH"))
  {
    const auto fontPath = qEnvironmentVariable("ESRI_AUTOMATION_TEST_SUSE_FONT_PATH");
    // There is a known issue on certain Linux distros with newer versions of Qt
    // where no fonts are loaded by default. Work around it by loading a specific font
    QFontDatabase::addApplicationFont(fontPath);
  }
#endif

  // register sample viewer classes
  registerClasses();

  QQmlApplicationEngine engine;
  engine.addImportPath(QDir(QCoreApplication::applicationDirPath()).filePath("qml"));
#ifdef ESRI_BUILD
  engine.rootContext()->setContextProperty("buildNum", BUILD_NUM);
#else
  engine.rootContext()->setContextProperty("buildNum", QUOTE(ArcGIS_Runtime_Version));
#endif
  engine.rootContext()->setContextProperty("qtVersion", QUOTE(Qt_Version));
  engine.addImportPath(QString("qrc:/qml"));
  engine.addImportPath(QString("qrc:/"));

// in macOS, applicationDirPath() returns a path within the app bundle. bin folder must be explicitly added to import path
#ifdef ESRI_IMPORT_PATH
  QString EsriQmlImportPath = QUOTE(ESRI_IMPORT_PATH);
  engine.addImportPath(EsriQmlImportPath);
#endif

#ifdef BUILD_FROM_CONFIGURED_SDK
  QString arcGISRuntimeImportPath = QUOTE(ARCGIS_RUNTIME_IMPORT_PATH);

#if defined(LINUX_PLATFORM_REPLACEMENT)
  // on some linux platforms the string 'linux' is replaced with 1
  // fix the replacement paths which were created
  QString replaceString = QUOTE(LINUX_PLATFORM_REPLACEMENT);
  arcGISRuntimeImportPath = arcGISRuntimeImportPath.replace(replaceString, "linux", Qt::CaseSensitive);
#endif // LINUX_PLATFORM_REPLACEMENT

  engine.addImportPath(arcGISRuntimeImportPath);
#endif // BUILD_FROM_CONFIGURED_SDK

  // register toolkit components
  Esri::ArcGISRuntime::Toolkit::registerComponents(engine);

  // add image provider
  const QString name = MapImageProvider::imageProviderId();
  engine.addImageProvider(name, new MapImageProvider);

  engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

#ifdef PERFORMANCE_MONITOR
  // load() populates rootObjects() synchronously, so the window exists by now.
  if (auto* monitor = PerformanceMonitor::install(&engine))
  {
    // The adapter feeds sample and GeoView events into the monitor and dies with its parent.
    new SampleViewerPerfAdapter(monitor, engine.singletonInstance<SampleManager*>("Esri.ArcGISRuntimeSamples", "SampleManager"),
                                qobject_cast<QQuickWindow*>(engine.rootObjects().constFirst()), monitor);
  }
#endif // PERFORMANCE_MONITOR

  return app.exec();
}

void registerCppSampleClasses()
{
  // register the draw order model
  qmlRegisterType<DrawOrderLayerListModel>("Esri.Samples", 1, 0, "DrawOrderListModel");

  // Register the Samples under the Esri.Samples namespace
  Add3DTilesLayer::init();
  AddAPointSceneLayer::init();
  AddBuildingSceneLayer::init();
  AddCustomDynamicEntityDataSource::init();
  AddDynamicEntityLayer::init();
  AddGaussianSplatLayer::init();
  AddFeaturesWithSharedTemplates::init();
  AddGraphicsWithRenderer::init();
  AddIntegratedMeshLayer::init();
  AddKmlLayer::init();
  AddVectorTiledLayerFromCustomStyle::init();
  AnalyzeHotspots::init();
  AnalyzeTerrainSuitabilityWithSlopeAndAspect::init();
  Animate3DSymbols::init();
  AnimateImagesWithImageOverlay::init();
  ApplyMapAlgebra::init();
  ApplyMosaicRuleToRasters::init();
  ApplyPointCloudRendererAndFilter::init();
  ApplyRendererToSceneLayer::init();
  ApplyScheduledMapUpdates::init();
  ApplyUniqueValuesWithAlternateSymbols::init();
  ArcGISMapImageLayerUrl::init();
  ArcGISTiledLayerUrl::init();
  BlendRasterLayer::init();
  BrowseBuildingFloors::init();
  BrowseOGCAPIFeatureService::init();
  BrowseWfsLayers::init();
  Buffer::init();
  BuildLegend::init();
  ChangeAtmosphereEffect::init();
  ChangeBasemap::init();
  ChangeSublayerRenderer::init();
  ChangeSublayerVisibility::init();
  ChangeViewpoint::init();
  ChooseCameraController::init();
  ClipGeometry::init();
  ClosestFacility::init();
  ConfigureBasemapStyleLanguage::init();
  ConfigureClusters::init();
  ConfigureElectronicNavigationalCharts::init();
  ConfigureSceneEnvironment::init();
  ConfigureSubnetworkTrace::init();
  ContingentValues::init();
  ControlMapAlgebraInputsWithFloatSuppliers::init();
  CreateKmlMultiTrack::init();
  ControlAnnotationSublayerVisibility::init();
  ControlTimeExtentTimeSlider::init();
  ConvexHull::init();
  CreateAndEditGeometries::init();
  CreateAndSaveKmlFile::init();
  CreateAndSaveMap::init();
  CreateDynamicBasemapGallery::init();
  CreateGeometries::init();
  CreateLoadReport::init();
  CreateMobileGeodatabase::init();
  CreateSymbolStylesFromWebStyles::init();
  CreateTerrainSurfaceFromLocalRaster::init();
  CreateTerrainSurfaceFromLocalTilePackage::init();
  CustomDictionaryStyle::init();
  CutGeometry::init();
  DensifyAndGeneralize::init();
  ShowLabelsOnLayerIn3D::init();
  DisplayAnnotation::init();
  DisplayClusters::init();
  DisplayContentOfUtilityNetworkContainer::init();
  DisplayDeviceLocation::init();
  DisplayDeviceLocationWithNmeaDataSources::init();
  DisplayDimensions::init();
  DisplayDrawingStatus::init();
  DisplayFeatureLayers::init();
  DisplayKmlNetworkLinks::init();
  DisplayLayerViewDrawState::init();
  DisplayLocalSceneView::init();
  DisplayMap::init();
  DisplayOgcApiFeatureCollection::init();
  DisplayOverviewMap::init();
  DisplayRouteLayer::init();
  DisplayScene::init();
  DisplaySceneLayer::init();
  DisplaySubtypeFeatureLayer::init();
  DisplayUtilityAssociations::init();
  DisplayWebSceneFromPortalItem::init();
  DisplayWfsLayer::init();
  DistanceCompositeSymbol::init();
  DistanceMeasurementAnalysis::init();
  DownloadPreplannedMap::init();
  EditAndSyncFeatures::init();
  EditFeatureAttachments::init();
  EditFeaturesWithFeatureLinkedAnnotation::init();
  EditGeodatabaseWithTransactions::init();
  DisplayGeometryEditorInformationDuringInteraction::init();
  EditGeometriesWithProgrammaticReticleTool::init();
  EditKmlGroundOverlay::init();
  EditWithBranchVersioning::init();
  DownloadRasterTilesToLocalCache::init();
  DownloadVectorTilesToLocalCache::init();
  ExtrudeGraphics::init();
  FeatureCollectionLayerFromPortal::init();
  FeatureCollectionLayerQuery::init();
  FeatureLayerChangeRenderer::init();
  FeatureLayerDictionaryRenderer::init();
  FeatureLayerExtrusion::init();
  FeatureLayerQuery::init();
  FeatureLayerRenderingModeMap::init();
  FeatureLayerRenderingModeScene::init();
  FeatureLayerSelection::init();
  Feature_Collection_Layer::init();
  FilterByDefinitionExpressionOrDisplayFilter::init();
  FilterBuildingSceneLayer::init();
  FilterFeaturesInScene::init();
  FilterMosaicDatasetRasterByTimeExtent::init();
  FindAddress::init();
  FindClosestFacilityToMultipleIncidentsService::init();
  FindPlace::init();
  FindRoute::init();
  FindServiceAreasForMultipleFacilities::init();
  FormatCoordinates::init();
  GODictionaryRenderer::init();
  GODictionaryRenderer_3D::init();
  GOSymbols::init();
  GenerateGeodatabaseReplicaFromFeatureService::init();
  GenerateOfflineMap::init();
  GenerateOfflineMapLocalBasemap::init();
  GenerateOfflineMap_Overrides::init();
  GeodesicOperations::init();
  Geotriggers::init();
  GetFieldFunctionValueFromAPoint::init();
  GetElevationAtPoint::init();
  GroupLayers::init();
  Hillshade_Renderer::init();
  HonorMobileMapPackageExpiration::init();
  IdentifyGraphics::init();
  IdentifyKmlFeatures::init();
  IdentifyLayers::init();
  IdentifyRasterCell::init();
  IntegratedWindowsAuthentication::init();
  ListKmlContents::init();
  ListRelatedFeatures::init();
  ListTransformations::init();
  LoadWfsXmlQuery::init();
  ManageBookmarks::init();
  ManageFeaturesFeatureService::init();
  ManageOperationalLayers::init();
  MapLoaded::init();
  MapReferenceScale::init();
  MapRotation::init();
  MinMaxScale::init();
  MobileMap_SearchAndRoute::init();
  NavigateARouteWithRerouting::init();
  NavigateMapViewAndIdentifyFeaturesWithKeyboard::init();
  NavigateRoute::init();
  NearestVertex::init();
  OSM_Layer::init();
  OfflineGeocode::init();
  OfflineRouting::init();
  OpenMapUrl::init();
  OpenMobileMap_MapPackage::init();
  OpenMobileScenePackage::init();
  OrbitCameraAroundObject::init();
  PerformValveIsolationTrace::init();
  Picture_Marker_Symbol::init();
  PlayAKmlTour::init();
  ProjectGeometry::init();
  QueryFeaturesWithArcadeExpression::init();
  QueryMapImageSublayer::init();
  QueryOGCAPICQLFilters::init();
  RasterColormapRenderer::init();
  RasterFunctionService::init();
  RasterLayerFile::init();
  RasterLayerGeoPackage::init();
  RasterLayerService::init();
  RasterRenderingRule::init();
  RasterRgbRenderer::init();
  RasterStretchRenderer::init();
  ReadGeoPackage::init();
  ReadSymbolsFromMobileStyle::init();
  RealisticLightingAndShadows::init();
  RenderMultilayerSymbols::init();
  ReverseGeocodeOnline::init();
  RouteAroundBarriers::init();
  SceneLayerSelection::init();
  ScenePropertiesExpressions::init();
  SearchDictionarySymbolStyle::init();
  QueryDynamicEntities::init();
  ServiceArea::init();
  ToggleBetweenFeatureRequestModes::init();
  SetInitialMapArea::init();
  SetInitialMapLocation::init();
  SetMapSpatialReference::init();
  SetMaxExtent::init();
  SetSurfacePlacementMode::init();
  ShowCallout::init();
  ShowDeviceLocationUsingIndoorPositioning::init();
  ShowExploratoryLineOfSightBetweenGeoElements::init();
  ShowExploratoryLineOfSightBetweenPoints::init();
  ShowExploratoryViewshedFromCameraInScene::init();
  ShowExploratoryViewshedFromGeoElementInScene::init();
  ShowExploratoryViewshedFromPointInScene::init();
  ShowLineOfSightAnalysisInMap::init();
  ShowInteractiveViewshedWithAnalysisOverlay::init();
  ShowViewshedCalculatedFromGeoprocessingTask::init();
  ShowGrid::init();
  ShowLabelsOnLayers::init();
  ShowLocationHistory::init();
  ShowMagnifier::init();
  ShowPopup::init();
  Simple_Marker_Symbol::init();
  Simple_Renderer::init();
  SnapGeometryEdits::init();
  SnapGeometryEditsWithRules::init();
  SpatialOperations::init();
  SpatialRelationships::init();
  StatisticalQuery::init();
  StatisticalQueryGroupSort::init();
  StyleWmsLayer::init();
  SymbolizeShapefile::init();
  Symbols::init();
  SyncMapViewSceneView::init();
  TakeScreenshot::init();
  TerrainExaggeration::init();
  TileCacheLayer::init();
  TokenAuthentication::init();
  TraceUtilityNetwork::init();
  Unique_Value_Renderer::init();
  UpdateLabelsAndSymbolsToScaleForVisualAccessibility::init();
  ValidateUtilityNetworkTopology::init();
  ViewContentBeneathTerrainSurface::init();
  ViewPointCloudDataOffline::init();
  WMTS_Layer::init();
  Web_Tiled_Layer::init();
  WmsLayerUrl::init();

#ifdef SHOW_PORTAL_SAMPLES
  PortalUserInfo::init();
  SearchForWebmap::init();
  AddItemsToPortal::init();
  ShowOrgBasemaps::init();
#endif // HIDE_PORTAL_SAMPLES

#ifdef SHOW_RASTER_FUNCTION_SAMPLE
  RasterFunctionFile::init();
#endif // SHOW_RASTER_FUNCTION_SAMPLE

#ifdef LOCALSERVER_SUPPORTED
  LocalServerServices::init();
  LocalServerMapImageLayer::init();
  LocalServerFeatureLayer::init();
  LocalServerGeoprocessing::init();
#endif // LOCALSERVER_SUPPORTED
}

void registerClasses()
{
  qmlRegisterSingletonType<SampleManager>("Esri.ArcGISRuntimeSamples", 1, 0, "SampleManager", &esriSampleManagerProvider);

  qmlRegisterSingletonType<SyntaxHighlighter>("Esri.ArcGISRuntimeSamples", 1, 0, "SyntaxHighlighter", &syntaxHighlighterProvider);
  qmlRegisterSingletonType<TextDocumentUtils>("Esri.ArcGISRuntimeSamples", 1, 0, "TextDocumentUtils", &textDocumentUtilsProvider);
  qmlRegisterUncreatableType<DataItem>("Esri.ArcGISRuntimeSamples", 1, 0, "DataItem", "DataItem is an uncreatable type");
  qmlRegisterUncreatableType<DataItemListModel>("Esri.ArcGISRuntimeSamples", 1, 0, "DataItemListModel", "DataItemListModel is an uncreatable type");
  qmlRegisterUncreatableType<CategoryListModel>("Esri.ArcGISRuntimeSamples", 1, 0, "CategoryListModel", "CategoryListModel is an uncreatable type");
  qmlRegisterUncreatableType<SampleListModel>("Esri.ArcGISRuntimeSamples", 1, 0, "SampleListModel", "SampleListModel is an uncreatable type");
  qmlRegisterUncreatableType<SampleCategory>("Esri.ArcGISRuntimeSamples", 1, 0, "SampleCategory", "SampleCategory is an uncreatable type");
  qmlRegisterUncreatableType<Sample>("Esri.ArcGISRuntimeSamples", 1, 0, "Sample", "Sample is an uncreatable type");
  qmlRegisterUncreatableType<SourceCodeListModel>("Esri.ArcGISRuntimeSamples", 1, 0, "SourceCodeListModel",
                                                  "SourceCodeListModel is an uncreatable type");
  qmlRegisterUncreatableType<SourceCode>("Esri.ArcGISRuntimeSamples", 1, 0, "SourceCode", "SourceCode is an uncreatable type");

  qmlRegisterType<SampleSearchFilterModel>("Esri.ArcGISRuntimeSamples", 1, 0, "SampleSearchFilterModel");
  qmlRegisterUncreatableType<SearchFilterCriteria>("Esri.ArcGISRuntimeSamples", 1, 0, "SearchFilterCriteria", "Abstract base class");

  // register the Sample Classes
  registerCppSampleClasses();
}

QObject* esriSampleManagerProvider(QQmlEngine* engine, QJSEngine*)
{
  static QObject* sampleManager = new SampleManager(engine);
  return sampleManager;
}

QObject* syntaxHighlighterProvider(QQmlEngine* engine, QJSEngine*)
{
  static SyntaxHighlighter* syntaxHighlighter = new SyntaxHighlighter(engine);
  return syntaxHighlighter;
}

QObject* textDocumentUtilsProvider(QQmlEngine* engine, QJSEngine*)
{
  static TextDocumentUtils* textDocumentUtils = new TextDocumentUtils(engine);
  return textDocumentUtils;
}
