// [WriteFile Name=FindServiceAreasForMultipleFacilities, Category=RoutingAndLogistics]
// [Legal]
// Copyright 2020 Esri.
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

Item {

    // add a mapView component
    MapView {
        id: view
        anchors.fill: parent

        Component.onCompleted: {
            // Set the focus on MapView to initially enable keyboard navigation
            forceActiveFocus();
        }

        RowLayout {
            anchors {
                horizontalCenter: parent.horizontalCenter
                bottom: view.attributionTop
                bottomMargin: 5
            }

            Button {
                Layout.fillWidth: true
                Layout.fillHeight: true
                text: qsTr("Find service areas")
                onClicked: {
                    model.findServiceAreas();
                    enabled = false;
                }
            }
        }
    }

    // Declare the C++ instance which creates the map etc. and supply the view
    FindServiceAreasForMultipleFacilitiesSample {
        id: model
        mapView: view
    }

    BusyIndicator {
        anchors.centerIn: parent
        visible: model.taskRunning
        running: model.taskRunning
    }
}
