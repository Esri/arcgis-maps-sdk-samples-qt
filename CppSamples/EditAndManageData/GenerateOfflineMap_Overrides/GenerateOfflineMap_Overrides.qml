// [WriteFile Name=GenerateOfflineMap, Category=EditAndManageData]
// [Legal]
// Copyright 2018 Esri.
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

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Esri.Samples

GenerateOfflineMap_OverridesSample {
    id: offlineMapOverridesSample
    clip: true
    width: 800
    height: 600

    onUpdateStatus: status => generateWindow.statusText = status;
    onUpdateProgress: progress => generateWindow.progressText = progress;
    onHideWindow: (time, success) => {
        generateWindow.hideWindow(time);

        if (success) {
            extentRectangle.visible = false;
            downloadButton.visible = false;
        }
    }

    onShowLayerErrors: {
        msgDialog.detailedText = error;
        msgDialog.open();
    }

    // add a mapView component
    MapView {
        id: mapView
        anchors.fill: parent
        objectName: "mapView"

        Component.onCompleted: {
            // Set the focus on MapView to initially enable keyboard navigation
            forceActiveFocus();
        }

        // Create a button and anchor it to the attribution top
        Button {
            id: downloadButton
            anchors {
                horizontalCenter: parent.horizontalCenter
                bottom: mapView.attributionTop
                margins: 5
            }

            text: qsTr("Generate Offline Map (Overrides)")
            leftPadding: 20
            rightPadding: 20
            icon {
                source: "qrc:/Samples/EditAndManageData/GenerateOfflineMap_Overrides/download-24.svg"
                width: 24
                height: 24
                color: palette.buttonText
            }
            visible: mapLoaded

            onClicked: {
                setAreaOfInterest(extentRectangle.x, extentRectangle.y, (extentRectangle.x + extentRectangle.width), (extentRectangle.y + extentRectangle.height));
            }
        }
    }

    // Create an extent rectangle for selecting the offline area
    Rectangle {
        id: extentRectangle
        anchors.centerIn: parent
        width: parent.width - 50
        height: parent.height - 125
        color: "transparent"
        visible: mapLoaded
        border {
            color: "red"
            width: 3
        }
    }

    OverridesWindow {
        id: overridesWindow
        anchors.fill: parent
        visible: overridesReady

        onBasemapLODSelected: (min, max) => setBasemapLOD(min, max);
        onBasemapBufferChanged: (buffer) => setBasemapBuffer(buffer);
        onRemoveSystemValvesChanged: removeSystemValves();
        onRemoveServiceConnectionChanged: removeServiceConnection();
        onHydrantWhereClauseChanged: (whereClause) => setHydrantWhereClause(whereClause);
        onClipWaterPipesAOIChanged: clip => setClipWaterPipesAOI(clip);
        onOverridesAccepted: {
            generateWindow.visible = true;
            takeMapOffline();
        }
    }

    GenerateWindow {
        id: generateWindow
        anchors.fill: parent
    }

    Dialog {
        id: msgDialog
        modal: true
        x: Math.round(parent.width - width) / 2
        y: Math.round(parent.height - height) / 2
        standardButtons: Dialog.Ok
        title: qsTr("Layer Errors")
        property alias text : textLabel.text
        property alias detailedText : detailsLabel.text
        ColumnLayout {
            Label {
                id: textLabel
                text: qsTr("Some layers could not be taken offline.")
            }
            Label {
                id: detailsLabel
            }
        }
    }

    BusyIndicator {
        anchors.centerIn: parent
        running: taskBusy
        visible: taskBusy
    }
}
