// [WriteFile Name=CreateSceneFromJson, Category=Scenes]
// [Legal]
// Copyright 2026 Esri.

// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
// http://www.apache.org/licenses/LICENSE-2.0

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

    property bool editorOpen: false

    CreateSceneFromJsonSample {
        id: controller
        sceneView: viewLoader.item
    }

    Component.onCompleted: {
        if (controller.initialJson.length > 0)
            controller.createScene(controller.initialJson)
    }

    Component {
        id: globalView
        SceneView {}
    }

    Component {
        id: localView
        LocalSceneView {}
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: root.width / 2

            Loader {
                id: viewLoader
                anchors.fill: parent
                sourceComponent: controller.localScene ? localView : globalView
                onLoaded: {
                    if (!root.editorOpen)
                        item.forceActiveFocus()
                }
            }

            ToolButton {
                id: toggleEditor
                anchors.top: parent.top
                anchors.right: parent.right
                anchors.margins: 12
                text: root.editorOpen ? "\u203a" : "\u2039"
                font.pixelSize: 24
                Accessible.name: root.editorOpen ? qsTr("Hide scene JSON editor")
                                                 : qsTr("Show scene JSON editor")
                ToolTip.visible: hovered
                ToolTip.text: Accessible.name

                onClicked: {
                    root.editorOpen = !root.editorOpen
                    if (root.editorOpen)
                        editor.focusEditor()
                    else if (viewLoader.status === Loader.Ready)
                        viewLoader.item.forceActiveFocus()
                }
            }

            Pane {
                anchors.top: toggleEditor.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.margins: 12
                visible: !root.editorOpen && (controller.loading || controller.sceneError.length > 0)

                Label {
                    width: parent.width
                    text: controller.loading ? qsTr("Loading scene\u2026") : controller.sceneError
                    textFormat: Text.PlainText
                    wrapMode: Text.Wrap
                }
            }
        }

        // Keep the editor alive when collapsed so its draft and undo history are retained.
        SceneJsonEditor {
            id: editor
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: root.width / 2
            visible: root.editorOpen
            model: controller
        }
    }
}
