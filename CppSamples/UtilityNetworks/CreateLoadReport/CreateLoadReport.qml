// [WriteFile Name=CreateLoadReport, Category=UtilityNetworks]
// [Legal]
// Copyright 2021 Esri.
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

    property var phases: ["A", "AB", "ABC", "AC", "B", "BC", "C", "DeEnergized", "Unknown"]
    property var selectedPhases: ({})
    property bool reportHasRun: false

    CreateLoadReportSample {
        id: sampleModel
    }

    ScrollView {
        id: rectangle
        anchors.centerIn: parent
        width: children.width
        height: parent.height

        Column {
            id: contents
            padding: 20
            spacing: 10

            Row {
                ButtonGroup {
                    id: checkBoxes
                    exclusive: false
                    checkState: parentBox.checkState
                }

                GridLayout {
                    id: grid
                    rows: phases.length + 1
                    flow: GridLayout.TopToBottom
                    columnSpacing: 10
                    rowSpacing: 10

                    CheckBox { id: parentBox; checkState: checkBoxes.checkState }
                    Repeater {
                        id: phaseCheckBoxes
                        model: phases
                        CheckBox { onCheckedChanged: selectedPhases[modelData] = !selectedPhases[modelData]; ButtonGroup.group: checkBoxes }
                    }

                    Label { text: qsTr("Phase"); font.pointSize: 18; font.bold: true }
                    Repeater {
                        id: phaseLabels
                        model: phases
                        Label { text: modelData }
                    }

                    Label { text: qsTr("Total customers"); font.pointSize: 18; font.bold: true; }
                    Repeater {
                        id: phaseCustomerValues
                        model: phases
                        Label { text: modelData in sampleModel.phaseCust ? sampleModel.phaseCust[modelData].toLocaleString(Qt.locale(), "f", 0) : "NA" }
                    }

                    Label { text: qsTr("Total load"); font.bold: true; font.pointSize: 18 }
                    Repeater {
                        id: phaseLoadValues
                        model: phases
                        Label { text: modelData in sampleModel.phaseLoad ? sampleModel.phaseLoad[modelData].toLocaleString(Qt.locale(), "f", 0) : "NA" }
                    }
                }
            }

            Row {
                spacing: 10

                Button {
                    text: qsTr("Run Report")

                    enabled: checkBoxes.checkState !== 0 && sampleModel.sampleStatus === CreateLoadReportSample.SampleReady

                    onClicked: {
                        let phasesToRun = [];
                        phases.forEach((phase) => {
                                           if (selectedPhases[phase])
                                           phasesToRun.push(phase)
                                       });
                        sampleModel.runReport(phasesToRun);

                        reportHasRun = phasesToRun.length !== 0;
                    }
                }

                Button {
                    text: qsTr("Reset")
                    enabled: root.reportHasRun && sampleModel.sampleStatus === CreateLoadReportSample.SampleReady

                    onClicked: {
                        for (let index = 0; index < phaseCheckBoxes.count; ++index)
                            phaseCheckBoxes.itemAt(index).checked = false;

                        root.selectedPhases = {};
                        sampleModel.runReport([]);
                        root.reportHasRun = false;
                    }
                }
            }

            Row {
                Label {
                    id: noticeText
                    text: {
                        switch (sampleModel.sampleStatus) {
                        case CreateLoadReportSample.SampleError: // SampleError
                            qsTr("Error initializing sample");
                            break;
                        case CreateLoadReportSample.SampleNotLoaded: // SampleNotLoaded
                            qsTr("Sample initializing...");
                            break;
                        case CreateLoadReportSample.SampleBusy: // SampleBusy
                            qsTr("Generating load report...");
                            break;
                        case CreateLoadReportSample.SampleReady: // SampleReady
                            if (checkBoxes.checkState === 0 && !reportHasRun) {
                                qsTr("Select phases to include in the load report");
                            } else {
                                qsTr("Tap the \"Run Report\" button to create the load report");
                            }
                            break;
                        default:
                            qsTr("Sample status is not defined");
                            break;
                        }
                    }
                }
            }
        }
    }
}
