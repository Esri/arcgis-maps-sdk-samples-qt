// [WriteFile Name=CreateKmlMultiTrack, Category=EditAndManageData]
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

import QtQuick
import QtQuick.Controls
import Esri.Samples
import QtQuick.Layouts

Item {
    MapView {
        id: view
        width: parent.width
        height: parent.height * 0.8
        Component.onCompleted: {
            // Set the focus on MapView to initially enable keyboard navigation
            forceActiveFocus();
        }
    }
    Rectangle {
        width: parent.width
        height: parent.height * 0.2
        anchors.top: view.bottom
        color: palette.base
        Loader {
            anchors.fill: parent
            sourceComponent: multiTrackModel.isShowTracksFromFileEnabled ? trackBrowseOptions : trackSimulationOptions
        }
    }

    // Track Browse Options Component
    Component {
        id: trackSimulationOptions
        ColumnLayout {
            anchors.fill: parent
            Component.onCompleted : multiTrackModel.startNavigation()

            // Spacer
            Item {
                height: 10
            }

            Label {
                visible: multiTrackModel.isRecordingTrack
                text: multiTrackModel.isRecordingTrack ? qsTr("Recording KML track. Elements added = ") + multiTrackModel.elementsCount : ""
                font.pixelSize: 18
                font.bold: true
                color: "red"
                Layout.alignment: Qt.AlignCenter
            }

            Label {
                text: qsTr("Number of tracks in Multitrack: ") + multiTrackModel.multiTrackCount
                font.pixelSize: 15
                font.bold: true
                Layout.alignment: Qt.AlignCenter
            }

            RowLayout {
                spacing: 0
                Layout.bottomMargin: 30
                ToolButton {
                    Layout.leftMargin: 30
                    width: 40
                    height: 40
                    padding: 0
                    display: AbstractButton.IconOnly
                    enabled: multiTrackModel.isRecenterButtonEnabled
                    icon {
                        source: "qrc:/Samples/EditAndManageData/CreateKmlMultiTrack/point-24.svg"
                        width: 40
                        height: 40
                        color: (hovered && enabled) ? palette.buttonText : palette.text
                    }
                    onClicked: {
                        multiTrackModel.recenter()
                    }

                    background: Rectangle {
                        implicitWidth: 40
                        implicitHeight: 40
                        color: (parent.hovered && parent.enabled) ? palette.highlight : palette.base
                        radius: 20
                    }
                }

                // Spacer
                Item {
                    Layout.fillWidth: true
                }

                Button {
                    id: startRecordingButton
                    text: multiTrackModel.isRecordingTrack ? qsTr("Stop Recording") : qsTr("Record Track(s)")
                    background: Rectangle {
                        color: palette.button
                        radius: 20
                    }
                    onClicked: {
                        if (multiTrackModel.isRecordingTrack) {
                            multiTrackModel.stopRecordingKmlTrack();
                        } else {
                            multiTrackModel.startRecordingKmlTrack();
                        }
                    }
                }

                // Spacer
                Item {
                    Layout.fillWidth: true
                }

                ToolButton {
                    Layout.rightMargin: 30
                    width: 30
                    height: 30
                    padding: 0
                    display: AbstractButton.IconOnly
                    enabled: !multiTrackModel.isRecordingTrack
                    icon {
                        source: "qrc:/Samples/EditAndManageData/CreateKmlMultiTrack/save-24.svg"
                        width: 30
                        height: 30
                        color: (hovered && enabled) ? palette.buttonText : palette.text
                    }
                    onClicked: {
                        multiTrackModel.exportKmlMultiTrack()
                    }

                    background: Rectangle {
                        implicitWidth: 30
                        implicitHeight: 30
                        color: (parent.hovered && parent.enabled) ? palette.highlight : palette.base
                        radius: 4
                    }
                }
            }
        }
    }

    // Track Browse Options Component
    Component {
        id: trackBrowseOptions
        ColumnLayout {
            anchors.fill: parent
            Component.onCompleted : multiTrackModel.loadLocalKmlFile()
            Label {
                width: parent.width
                text: qsTr("Browse KML Tracks")
                font.pixelSize: 18
                font.bold: true
                Layout.alignment: Qt.AlignBottom | Qt.AlignHCenter
            }

            RowLayout {
                Layout.alignment: Qt.AlignTop | Qt.AlignCenter
                // Dropdown Menu for Tracks
                ComboBox {
                    id: trackDropdown
                    height: 50
                    model: multiTrackModel.trackGeometriesCount
                    onCurrentIndexChanged: {
                        multiTrackModel.previewKmlTrack(currentIndex)
                    }
                }

                // Reset Button
                Button {
                    text: qsTr("Reset")
                    font {
                        pixelSize: 15
                        bold: true
                    }
                    background: Rectangle {
                        radius: 10
                        color: palette.button
                    }

                    onClicked: multiTrackModel.reset()
                }
            }
        }
    }

    // Declare the C++ instance which creates the map etc. and supply the view
    CreateKmlMultiTrackSample {
        id: multiTrackModel
        mapView: view
    }
}
