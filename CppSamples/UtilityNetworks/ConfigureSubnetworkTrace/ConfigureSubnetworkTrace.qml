// [WriteFile Name=ConfigureSubnetworkTrace, Category=UtilityNetworks]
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
import QtQuick.Shapes
import Esri.Samples

Item {
    readonly property var comparisonOperatorModel: ["Equal","NotEqual","GreaterThan","GreaterThanEqual","LessThan","LessThanEqual","IncludesTheValues","DoesNotIncludeTheValues","IncludesAny","DoesNotIncludeAny"]

    Rectangle {
        id: rootRectangle
        anchors.fill: parent
        color: palette.base

        ScrollView {
            id: scrollView
            anchors.fill: parent
            anchors.margins: 5
            ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

            ColumnLayout {
                id: controlItemsLayout
                anchors.centerIn: parent
                width: scrollView.availableWidth

                // Spacer
                Item {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 20
                }

                CheckBox {
                    text: qsTr("Include barriers")
                    Layout.fillWidth: true
                    enabled: !busyIndicator.visible
                    checkState: Qt.Checked
                    onCheckStateChanged: model.changeIncludeBarriersState(checked);
                }

                // Spacer
                Item {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 2
                }

                CheckBox {
                    text: qsTr("Include containers")
                    Layout.fillWidth: true
                    enabled: !busyIndicator.visible
                    checkState: Qt.Checked
                    onCheckStateChanged: model.changeIncludeContainersState(checked);
                }

                // Spacer
                Item {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 2
                }

                Shape {
                    height: 2
                    ShapePath {
                        strokeWidth: 1
                        strokeColor: "black"
                        strokeStyle: ShapePath.SolidLine
                        startX: 2; startY: 0
                        PathLine { x: controlItemsLayout.width - 2 ; y: 0 }
                    }
                }

                Label {
                    text: qsTr("Example barrier condition for this data. 'Transformer Load' Equal '15'")
                    font.pixelSize: 11
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    enabled: !model.busy
                }

                Shape {
                    height: 2
                    ShapePath {
                        strokeWidth: 1
                        strokeColor: "black"
                        strokeStyle: ShapePath.SolidLine
                        startX: 2; startY: 0
                        PathLine { x: controlItemsLayout.width - 2 ; y: 0 }
                    }
                }

                Label {
                    text: qsTr("New Barrier Condition:")
                    Layout.fillWidth: true
                }

                ComboBox {
                    id: networkAttributeComboBox
                    model: model.attributeListModel ? model.attributeListModel : null
                    Layout.fillWidth: true
                    enabled: !busyIndicator.visible

                    onModelChanged: currentIndex = 0;

                    onCurrentTextChanged: model.codedValueOrInputText(currentText);
                }

                ComboBox {
                    id: comparisonOperatorComboBox
                    model: comparisonOperatorModel
                    Layout.fillWidth: true
                    enabled: !busyIndicator.visible
                }

                RowLayout {
                    enabled: !model.busy
                    ComboBox {
                        id: valueSelectionComboBox
                        Layout.fillWidth: true
                        enabled: !busyIndicator.visible
                        visible: !model.textFieldVisible
                        model: model.valueSelectionListModel
                    }

                    TextField {
                        id: inputTextField
                        Layout.minimumHeight: valueSelectionComboBox.height
                        Layout.fillWidth: true
                        visible: model.textFieldVisible
                        validator: DoubleValidator {}
                        placeholderText: qsTr("Enter value here")
                        selectByMouse: true
                        background: Rectangle {
                            height: parent.height
                            width: parent.width
                            color: palette.mid
                        }
                    }
                }

                Button {
                    text: qsTr("Add")
                    Layout.fillWidth: true
                    enabled: !busyIndicator.visible
                    onClicked: {
                        if (model.textFieldVisible) {
                            if (inputTextField.text)
                                model.addCondition(networkAttributeComboBox.currentText, comparisonOperatorComboBox.currentIndex, inputTextField.text);
                            return;
                        } else {
                            model.addCondition(networkAttributeComboBox.currentText, comparisonOperatorComboBox.currentIndex, valueSelectionComboBox.currentIndex);
                        }
                    }
                }

                ScrollView {
                    Layout.fillWidth: true
                    Layout.minimumHeight: 50
                    Layout.maximumHeight: .15 * rootRectangle.height
                    clip: true
                    Row {
                        anchors.fill: parent
                        Label {
                            text: model.expressionBuilder
                        }
                    }
                }

                RowLayout {
                    enabled: !model.busy
                    Button {
                        text: qsTr("Trace")
                        Layout.fillWidth: true
                        enabled: !busyIndicator.visible
                        onClicked: model.trace();
                    }

                    Button {
                        text: qsTr("Reset")
                        Layout.fillWidth: true
                        enabled: !busyIndicator.visible
                        onClicked: model.reset();
                    }
                }
            }
        }
    }

    Dialog {
        id: dialog
        modal: true
        standardButtons: Dialog.Ok
        x: (parent.width - width) / 2
        y: (parent.height - height) / 2

        Label {
            text: model.dialogText
            anchors.centerIn: parent
        }
    }

    BusyIndicator {
        id: busyIndicator
        anchors.centerIn: parent
        visible: model.busy
    }

    ConfigureSubnetworkTraceSample {
        id: model

        onShowDialog: dialog.open();
    }
}
