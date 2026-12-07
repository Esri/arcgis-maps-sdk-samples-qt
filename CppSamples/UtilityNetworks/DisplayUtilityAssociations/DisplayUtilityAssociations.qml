// [WriteFile Name=DisplayUtilityAssociations, Category=UtilityNetworks]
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

        Control {
            background: Rectangle {
                color: palette.base
                border.color: "black"
                border.width: 1
                
                MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton | Qt.RightButton
                    onClicked: mouse => mouse.accepted = true
                    onDoubleClicked: mouse => mouse.accepted = true
                    onWheel: wheel => wheel.accepted = true
                }
            }
            padding: 5
            visible: model.attachmentSymbolUrl !== "" && model.connectivitySymbolUrl !== ""
            anchors {
                top: parent.top
                left: parent.left
                margins: 20
            }

            contentItem: GridLayout {
                id: grid
                columns: 2
                anchors.horizontalCenter: parent.horizontalCenter
                Layout.fillWidth: true
                Label {
                    text: qsTr("Utility association types")
                    Layout.alignment: Qt.AlignHCenter
                    Layout.fillWidth: true
                    Layout.columnSpan: 2
                }

                Image {
                    id: attachmentImage
                    source: model.attachmentSymbolUrl
                    fillMode: Image.PreserveAspectFit
                }
                Label {
                    id: attachmentLabel
                    text: qsTr("Attachment symbol")
                    visible: model.attachmentSymbolUrl !== "" && model.connectivitySymbolUrl !== ""
                }

                Image {
                    id: connectivityImage
                    source: model.connectivitySymbolUrl
                }
                Label {
                    id: connectivityLabel
                    text: qsTr("Connectivity symbol")
                    visible: model.attachmentSymbolUrl !== "" && model.connectivitySymbolUrl !== ""
                }
            }
        }
    }

    // Declare the C++ instance which creates the map etc. and supply the view
    DisplayUtilityAssociationsSample {
        id: model
        mapView: view
    }
}
