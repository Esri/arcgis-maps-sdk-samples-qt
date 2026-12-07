// [WriteFile Name=CreateAndSaveKmlFile, Category=EditAndManageData]
// [Legal]
// Copyright 2019 Esri.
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
import QtQuick.Dialogs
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

        Button {
            anchors {
                horizontalCenter: parent.horizontalCenter
                bottom: parent.attributionTop
                bottomMargin: 10
            }
            text: qsTr("Save kmz file")

            enabled: model.busy === false

            onClicked: {
                model.saveKml();
            }
        }
    }

    // Declare the C++ instance which creates the map etc. and supply the view
    CreateAndSaveKmlFileSample {
        id: model
        mapView: view

        onKmlSaveCompleted: saveCompleteDialog.open();
    }

    BusyIndicator {
        anchors.centerIn: parent
        visible: model.busy
    }

    Dialog {
        id: saveCompleteDialog
        anchors.centerIn: parent
        width: parent.width * .8
        standardButtons: Dialog.Ok
        title: qsTr("Item saved to temporary location:")
        Label {
            text: model.kmlFilePath
            wrapMode: Text.Wrap
            width: parent.width
        }
    }
}
