// [WriteFile Name=ChangeSublayerRenderer, Category=Visualization]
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
import QtQuick.Window
import QtQuick.Controls
import Esri.Samples

ChangeSublayerRendererSample {
    id: rootRectangle
    clip: true
    width: 800
    height: 600



    // add a mapView component
    MapView {
        anchors.fill: parent
        objectName: "mapView"

        Component.onCompleted: {
            // Set the focus on MapView to initially enable keyboard navigation
            forceActiveFocus();
        }
    }

    onSublayerLoaded: {
        applyRendererButton.enabled = true;
        resetRendererButton.enabled = true;
    }

    Column {
        anchors {
            left: parent.left
            top: parent.top
            margins: 5
        }
        spacing: 5

        Button {
            id: applyRendererButton
            width: 200
            enabled: false
            text: qsTr("Apply Renderer")
            onClicked: applyRenderer();
        }

        Button {
            id: resetRendererButton
            width: 200
            enabled: false
            text: qsTr("Reset")
            onClicked: resetRenderer();
        }
    }
}
