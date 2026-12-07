// [WriteFile Name=DisplayContentOfUtilityNetworkContainer, Category=UtilityNetworks]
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
    id: item1

    // Declare the C++ instance which creates the map etc. and supply the view
    DisplayContentOfUtilityNetworkContainerSample {
        id: model
        mapView: view
    }

    // add a mapView component
    MapView {
        id: view
        anchors.fill: parent
        focus: true

        Component.onCompleted: {
            // Set and keep the focus on MapView to enable keyboard navigation
            forceActiveFocus();
        }
    }

    // Create outer rectangle for the legend
    Rectangle {
        id: containerViewOverlay
        anchors.fill: parent

        // Prevent MapView interaction
        ScrollView {
            anchors.fill: parent
        }

        color: "transparent"
        border.color: "transparent"

        visible: model.showContainerView
        onVisibleChanged: {
            if (containerViewOverlay.visible)
                containerViewOverlay.focus = true;
            else
                view.focus = true;
        }

        Control {
            id: legendBox
            anchors {
                top: parent.top
                left: parent.left
                margins: 20
            }
            background: Rectangle {
                color: palette.mid
                border.color: "black"
                border.width: 1
            }
            padding: 5

            contentItem: GridLayout {
                id: grid
                anchors.horizontalCenter: parent.horizontalCenter
                columns: 2
                Layout.fillWidth: true

                Label {
                    text: qsTr("Utility association types")
                    Layout.alignment: Qt.AlignHCenter
                    Layout.columnSpan: 2
                }

                Image {
                    id: attachmentImage
                    source: model.attachmentSymbolUrl
                    fillMode: Image.PreserveAspectFit
                }
                Label {
                    id: attachmentLabel
                    text: qsTr("Attachment")
                }

                Image {
                    id: connectivityImage
                    source: model.connectivitySymbolUrl
                    fillMode: Image.PreserveAspectFit
                }
                Label {
                    id: connectivityLabel
                    text: qsTr("Connectivity")
                }

                Image {
                    id: boundingBoxSymbol
                    source: model.boundingBoxSymbolUrl
                    fillMode: Image.PreserveAspectFit
                }
                Label {
                    id: boundingBoxLabel
                    text: qsTr("Bounding box")
                }
            }
        }

        Button {
            id: containerCloseButton
            anchors {
                bottom: parent.bottom
                bottomMargin: 30
                horizontalCenter: parent.horizontalCenter
            }
            text: qsTr("Close container view")
            font.pointSize: 16
            onClicked: model.showContainerView = false;
        }
    }

    Control {
        id: messageBoxPopup
        anchors.centerIn: parent
        padding: 10
        width: Math.max(messageBoxText.width, closeMessage.width) + (padding * 2)
        height: messageBoxText.height + closeMessage.height + (messageBoxPopup.padding * 3)
        background: Rectangle {
            color: palette.base
            border.color: "black"
        }

        visible: model.messageBoxText !== ""

        Label {
            id: messageBoxText
            anchors {
                top: parent.top
                topMargin: messageBoxPopup.padding
                horizontalCenter: parent.horizontalCenter
            }
            text: model.messageBoxText
        }

        Button {
            id: closeMessage
            anchors {
                bottom: parent.bottom
                bottomMargin: messageBoxPopup.padding
                horizontalCenter: parent.horizontalCenter
            }
            text: qsTr("Close")
            onClicked: model.messageBoxText = "";
        }
    }
}
