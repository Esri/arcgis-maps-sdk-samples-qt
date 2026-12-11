// [WriteFile Name=DownloadPreplannedMap, Category=EditAndManageData]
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
    }

    // Declare the C++ instance which creates the map etc. and supply the view
    DownloadPreplannedMapSample {
        id: model
        mapView: view
    }

    Rectangle {
        id: buttonBackground
        anchors {
            left: parent.left
            top: parent.top
            margins: 3
        }
        width: childrenRect.width
        height: childrenRect.height
        color: palette.base
        radius: 5

        // catch mouse signals from propagating to parent
        MouseArea {
            anchors.fill: parent
            acceptedButtons: Qt.LeftButton | Qt.RightButton
            onClicked: mouse => mouse.accepted = true
            onDoubleClicked: mouse => mouse.accepted = true
            onWheel: wheel => wheel.accepted = true
        }

        ColumnLayout {
            width: 250
            spacing: 0
            Button {
                Layout.fillWidth: true
                Layout.margins: 1
                Layout.alignment: Qt.AlignHCenter
                enabled: !busy.visible & !model.viewingOnlineMaps & !progressBar_loading.visible
                text: qsTr("Show Online Map")
                onClicked: model.showOnlineMap(preplannedCombo.currentIndex);
            }

            Label {
                text: qsTr("Available Preplanned Areas:")
                Layout.alignment: Qt.AlignHCenter
            }

            ComboBox {
                id: preplannedCombo
                Layout.fillWidth: true
                Layout.margins: 1
                enabled: !busy.visible & !progressBar_loading.visible
                model: model.preplannedList
                textRole: "itemTitle"
                onActivated: model.checkIfMapExists(preplannedCombo.currentIndex);

                //Add a background to the ComboBox
                Rectangle {
                    anchors.fill: parent
                    radius: 10
                    color: palette.base
                    // Make the rectangle visible if a dropdown indicator exists
                    // An indicator only exists if a theme is set
                    visible: parent.indicator
                    border.width: 1
                }
            }

            Button {
                id: downloadOrView
                Layout.fillWidth: true
                Layout.margins: 1
                enabled: !busy.visible & !progressBar_loading.visible
                text: model.preplannedMapExists ? qsTr("View preplanned area") : qsTr("Download preplanned area")
                onClicked: model.checkIfMapAreaIsLoaded(preplannedCombo.currentIndex);
            }

            Label {
                text: qsTr("Download(s) deleted on exit")
                Layout.alignment: Qt.AlignHCenter
                Layout.margins: 1
            }
        }
    }

    BusyIndicator {
        id: busy
        anchors.centerIn: parent
        visible: model.busy
    }

    ProgressBar {
        id: progressBar_loading
        anchors.centerIn: parent
        visible: (value !== 0.0 && value !== 1.0)
        value: model.percentDownloaded
    }
}
