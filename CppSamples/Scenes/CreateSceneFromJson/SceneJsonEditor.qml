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

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Esri.Samples

Pane {
    id: panel

    required property CreateSceneFromJsonSample model
    property int preferredColorScheme: Qt.ColorScheme.Unknown
    readonly property bool darkMode: (preferredColorScheme === Qt.ColorScheme.Unknown
                                      ? Qt.styleHints.colorScheme : preferredColorScheme) === Qt.ColorScheme.Dark
    readonly property color foregroundColor: darkMode ? "#f0f3f6" : "#20252b"
    readonly property string validationError: model.validateJson(jsonEditor.text)

    function focusEditor() {
        jsonEditor.forceActiveFocus()
    }

    function loadPreset(local: bool) {
        const json = panel.model.readPreset(local)
        if (json.length > 0) {
            jsonEditor.text = json
            jsonEditor.cursorPosition = 0
        }
    }

    padding: 12
    palette.window: darkMode ? "#25282d" : "#f1f3f5"
    palette.windowText: foregroundColor
    palette.base: darkMode ? "#191c20" : "#ffffff"
    palette.text: foregroundColor
    palette.button: darkMode ? "#383d45" : "#e2e6eb"
    palette.buttonText: foregroundColor

    ColumnLayout {
        anchors.fill: parent
        spacing: 8

        RowLayout {
            Layout.fillWidth: true

            Label {
                Layout.fillWidth: true
                text: qsTr("Scene JSON")
                font.bold: true
            }

            Switch {
                text: qsTr("Dark mode")
                checked: panel.darkMode
                onToggled: panel.preferredColorScheme = checked ? Qt.ColorScheme.Dark : Qt.ColorScheme.Light
            }
        }

        RowLayout {
            Layout.fillWidth: true

            Button {
                text: qsTr("Load Global JSON")
                enabled: !panel.model.loading
                onClicked: panel.loadPreset(false)
            }

            Button {
                text: qsTr("Load Local JSON")
                enabled: !panel.model.loading
                onClicked: panel.loadPreset(true)
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: panel.palette.base
            border.color: panel.palette.mid
            radius: 4

            ScrollView {
                anchors.fill: parent
                anchors.margins: 1
                contentWidth: Math.max(availableWidth, jsonEditor.implicitWidth)

                TextArea {
                    id: jsonEditor
                    Component.onCompleted: text = panel.model.initialJson
                    Accessible.name: qsTr("Scene JSON editor")
                    textFormat: TextEdit.PlainText
                    wrapMode: TextEdit.NoWrap
                    selectByMouse: true
                    font.family: Qt.platform.os === "windows" ? "Consolas" : "monospace"
                    font.pixelSize: 14
                    color: panel.palette.text
                }
            }
        }

        Label {
            Layout.fillWidth: true
            color: !panel.model.loading && panel.validationError
                   ? (panel.darkMode ? "#ffb4a9" : "#a52217") : panel.palette.windowText
            text: panel.model.loading ? qsTr("Loading scene\u2026")
                 : panel.validationError || qsTr("JSON syntax is valid.")
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
        }

        Label {
            Layout.fillWidth: true
            visible: panel.model.sceneError.length > 0
            color: panel.darkMode ? "#ffb4a9" : "#a52217"
            text: panel.model.sceneError
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
        }

        Button {
            text: qsTr("Create Scene From JSON")
            enabled: !panel.model.loading && panel.validationError.length === 0
            onClicked: panel.model.createScene(jsonEditor.text)
        }
    }
}
