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
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 12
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

            ColumnLayout {
                id: legend
                readonly property var legendData: sampleModel.rendererLegend
                readonly property var entries: legendData.entries ?? []

                Layout.fillWidth: true
                visible: sampleModel.ready && entries.length > 0

                Label {
                    Layout.fillWidth: true
                    visible: legend.legendData.continuous === true
                    text: legend.legendData.title ?? ""
                    wrapMode: Text.WordWrap
                }

                Item {
                    id: ramp
                    Layout.fillWidth: true
                    Layout.preferredHeight: 16
                    visible: legend.legendData.continuous === true
                    Accessible.ignored: true

                    Repeater {
                        model: ramp.visible ? Math.max(0, legend.entries.length - 1) : 0

                        Rectangle {
                            id: segment
                            required property int index
                            readonly property var start: legend.entries[index]
                            readonly property var end: legend.entries[index + 1]

                            x: start.position * ramp.width
                            width: (end.position - start.position) * ramp.width
                            height: ramp.height
                            gradient: Gradient {
                                orientation: Gradient.Horizontal
                                GradientStop { position: 0; color: segment.start.color }
                                GradientStop { position: 1; color: segment.end.color }
                            }
                        }
                    }
                }

                Item {
                    id: ticks
                    Layout.fillWidth: true
                    Layout.preferredHeight: tickMetrics.height
                    visible: legend.legendData.continuous === true

                    Label {
                        id: tickMetrics
                        visible: false
                        text: "0"
                    }

                    Repeater {
                        model: ticks.visible ? legend.entries : []

                        Label {
                            required property var modelData
                            x: Math.max(0, Math.min(ticks.width - width,
                                                    modelData.position * ticks.width - width / 2))
                            text: modelData.label
                        }
                    }
                }

                Repeater {
                    model: legend.legendData.continuous === false ? legend.entries : []

                    RowLayout {
                        id: category
                        required property var modelData
                        Layout.fillWidth: true

                        Rectangle {
                            Layout.preferredWidth: 16
                            Layout.preferredHeight: 16
                            color: category.modelData.color
                            border.color: palette.mid
                            Accessible.ignored: true
                        }

                        Label {
                            Layout.fillWidth: true
                            text: category.modelData.label
                            wrapMode: Text.WordWrap
                        }
                    }
                }
            }
        }
    }
}
