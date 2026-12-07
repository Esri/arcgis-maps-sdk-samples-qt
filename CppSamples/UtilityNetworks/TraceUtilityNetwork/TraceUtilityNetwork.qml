// [WriteFile Name=TraceUtilityNetwork, Category=UtilityNetworks]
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
    TraceUtilityNetworkSample {
        id: model
        mapView: view
    }

    Dialog {
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel
        anchors.centerIn: parent
        width: Math.min(parent.width - 40, 400)
        visible: model.terminalDialogVisisble

        ColumnLayout {
            width: parent.width

            Label {
                text: qsTr("Select the terminal for this junction.")
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
                Layout.fillWidth: true
            }

            ComboBox {
                id: terminalSelection
                model: ["High", "Low"]
                Layout.alignment: Qt.AlignHCenter
            }
        }

        onAccepted: model.multiTerminalIndex(terminalSelection.currentIndex);
    }

    Dialog {
        modal: true
        standardButtons: Dialog.Ok
        anchors.centerIn: parent
        width: Math.min(parent.width - 40, 400)
        visible: model.dialogVisible

        Label {
            width: parent.width
            text: model.dialogText
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
        }
    }

    BusyIndicator {
        id: busy
        anchors.centerIn: parent
        visible: model.busy
    }

    Rectangle {
        id: backBox
        anchors {
            right: parent.right
            top: parent.top
            margins: 3
        }
        width: contentColumn.implicitWidth + 16
        height: contentColumn.implicitHeight + 16
        color: palette.base
        radius: 5

        border {
            width: 1
            color: "darkgrey"
        }

        // catch mouse signals from propagating to parent
        MouseArea {
            anchors.fill: parent
            acceptedButtons: Qt.LeftButton | Qt.RightButton
            onClicked: mouse => mouse.accepted = true
            onDoubleClicked: mouse => mouse.accepted = true
            onWheel: wheel => wheel.accepted = true
        }

        Column {
            id: contentColumn
            anchors.centerIn: parent
            GridLayout {
                columns: 2
                rows: 3
                flow: GridLayout.LeftToRight
                RadioButton {
                    id: startingLocBtn
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                    checked: true
                    text: qsTr("Add starting location(s)")
                    onToggled: model.startingLocationsEnabled = checked;
                }

                RadioButton {
                    id: barriersBtn
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                    text: qsTr("Add barrier(s)")
                    onToggled: model.startingLocationsEnabled = !checked;
                }

                Label {
                    text: qsTr("Trace Type:")
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                }

                ComboBox {
                    id: traceTypes
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                    model: ["Connected", "Subnetwork", "Upstream", "Downstream"]
                }

                Button {
                    id: resetBtn
                    text: qsTr("Reset")
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                    enabled: !busy.visible
                    onClicked: model.reset();
                }

                Button {
                    id: traceBtn
                    text: qsTr("Trace")
                    Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
                    enabled: !busy.visible
                    onClicked: model.trace(traceTypes.currentIndex);
                }
            }

            Label {
                // Displays fraction along edge or if a junction is selected
                text: model.junctionSelected ? qsTr("Junction selected") : qsTr("Fraction along edge: %1".arg(model.fractionAlongEdge.toFixed(6)))
                anchors.horizontalCenter: parent.horizontalCenter
            }

        }
    }
}
