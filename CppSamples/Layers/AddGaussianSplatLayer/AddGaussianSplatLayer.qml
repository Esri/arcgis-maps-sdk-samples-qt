// [WriteFile Name=AddGaussianSplatLayer, Category=Layers]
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

    LocalSceneView {
        id: view
        anchors.fill: parent

        Component.onCompleted: {
            // Enable keyboard navigation in the scene.
            forceActiveFocus();
        }
    }

    AddGaussianSplatLayerSample {
        id: sampleModel
        sceneView: view
    }

    Pane {
        id: controlsPanel
        wheelEnabled: true
        anchors.bottom: view.bottom
        anchors.left: parent.left
        anchors.margins: 12
        anchors.bottomMargin: 12 + view.attributionRect.height
        width: Math.min(320, Math.max(0, root.width - 24))
        padding: 16

        background: Rectangle {
            color: controlsPanel.palette.window
            radius: 6
        }

        contentItem: ColumnLayout {
            spacing: 12

            Label {
                text: qsTr("Layer")
                font.weight: Font.DemiBold
            }

            ComboBox {
                id: layerComboBox
                Layout.fillWidth: true
                model: sampleModel.layerNames
                currentIndex: sampleModel.selectedLayerIndex
                Accessible.name: qsTr("Layer")
                onActivated: sampleModel.selectedLayerIndex = layerComboBox.currentIndex
            }

            Label {
                Layout.fillWidth: true
                text: qsTr("Splat budget factor")
                wrapMode: Text.WordWrap
            }

            ButtonGroup {
                id: budgetFactorButtonGroup
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 0

                Button {
                    Layout.fillWidth: true
                    text: qsTr("0.25")
                    checkable: true
                    checked: sampleModel.splatBudgetFactor === 0.25
                    ButtonGroup.group: budgetFactorButtonGroup
                    Accessible.name: qsTr("Splat budget factor 0.25")
                    onClicked: sampleModel.splatBudgetFactor = 0.25
                }

                Button {
                    Layout.fillWidth: true
                    text: qsTr("1.0")
                    checkable: true
                    checked: sampleModel.splatBudgetFactor === 1.0
                    ButtonGroup.group: budgetFactorButtonGroup
                    Accessible.name: qsTr("Splat budget factor 1.0")
                    onClicked: sampleModel.splatBudgetFactor = 1.0
                }
            }

            Label {
                Layout.fillWidth: true
                text: qsTr("DrawStatus: %1").arg(sampleModel.drawStatus)
                horizontalAlignment: Text.AlignLeft
            }
        }
    }
}
