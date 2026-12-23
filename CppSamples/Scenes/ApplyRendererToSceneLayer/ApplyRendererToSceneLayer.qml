// [WriteFile Name=ApplyRendererToSceneLayer, Category=Scenes]
// [Legal]
// Copyright 2026 Esri.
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
    id: root

    // Create LocalSceneView here, and create its Scene etc. in C++ code
    LocalSceneView {
        id: view
        anchors.fill: parent
    }

    // Declare the C++ instance which creates the scene etc. and supply the view
    ApplyRendererToSceneLayerSample {
        id: sampleModel
        localSceneView: view
    }

    Pane {
        anchors {
            top: parent.top
            left: parent.left
            margins: 12
        }
        width: Math.min(320, root.width - 24)

        ColumnLayout {
            width: parent.width
            spacing: 8

            Label {
                text: "Buildings renderer"
                font.bold: true
            }

            ComboBox {
                Layout.fillWidth: true
                enabled: sampleModel.ready
                textRole: "text"
                valueRole: "value"
                model: ListModel {
                    ListElement { text: qsTr("Null renderer"); value: ApplyRendererToSceneLayerSample.Null}
                    ListElement { text: qsTr("Simple renderer"); value: ApplyRendererToSceneLayerSample.Simple }
                    ListElement { text: qsTr("Class breaks (height)"); value: ApplyRendererToSceneLayerSample.ClassBreaks }
                    ListElement { text: qsTr("Unique values (building type)"); value: ApplyRendererToSceneLayerSample.UniqueValues }
                }
                currentIndex: 1
                onActivated: sampleModel.rendererType = currentValue
                Accessible.name: "Buildings renderer"
            }

            Label {
                Layout.fillWidth: true
                visible: !sampleModel.ready && sampleModel.errorMessage.length === 0
                text: sampleModel.errorMessage.length > 0 ? sampleModel.errorMessage : "Loading Buildings layer..."
                wrapMode: Text.WordWrap
            }

            // The RendererLegend component and its associated RendererLegendData class
            // was created specifically for this sample and is not intended for general use
            RendererLegend {
                id: legend
                Layout.fillWidth: true
                legendData: sampleModel.rendererLegend
                visible: sampleModel.ready && legend.entries.length > 0
            }
        }
    }
}
