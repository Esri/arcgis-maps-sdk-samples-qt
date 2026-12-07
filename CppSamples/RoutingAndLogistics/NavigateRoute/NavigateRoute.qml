// [WriteFile Name=NavigateRoute, Category=RoutingAndLogistics]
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
import Esri.Samples
import QtQuick.Layouts

Item {

    // add a mapView component
    MapView {
        id: view
        anchors.fill: parent

        Component.onCompleted: {
            // Set the focus on MapView to initially enable keyboard navigation
            forceActiveFocus();
        }

        Rectangle {
            id: backBox
            z: 1
            width: buttonRow.width * 1.5
            height: 200
            color: palette.base
            border.color: "black"
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.margins: 20
            
            MouseArea {
                anchors.fill: parent
                acceptedButtons: Qt.LeftButton | Qt.RightButton
                onClicked: mouse => mouse.accepted = true
                onDoubleClicked: mouse => mouse.accepted = true
                onWheel: wheel => wheel.accepted = true
            }

            RowLayout {
                id: buttonRow
                anchors {
                    top: parent.top
                    horizontalCenter: parent.horizontalCenter
                    margins: 5
                }
                Button {
                    text: qsTr("Navigate")
                    enabled: model.navigationEnabled
                    onClicked: {
                        model.startNavigation();
                    }
                }
                Button {
                    text: qsTr("Recenter")
                    enabled: model.recenterEnabled
                    onClicked: {
                        model.recenterMap();
                    }
                }
            }

            Rectangle {
                anchors {
                    top: buttonRow.bottom
                    left: parent.left
                    margins: 5
                }
                width: parent.width
                color: palette.base
                Label {
                    padding: 5
                    width: parent.width
                    wrapMode: Text.Wrap
                    text: model.textString
                }
            }
        }
    }

    // Declare the C++ instance which creates the map etc. and supply the view
    NavigateRouteSample {
        id: model
        mapView: view
    }
}
