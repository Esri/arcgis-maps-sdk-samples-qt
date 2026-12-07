// [WriteFile Name=FindPlace, Category=SearchAndQuery]
// [Legal]
// Copyright 2017 Esri.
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
import QtQuick.Effects

TextField {
    width: parent.width
    selectByMouse: true

    property url imageUrl
    signal imageClicked

    Rectangle {
        anchors {
            verticalCenter: parent.verticalCenter
            right: parent.right
            margins: 5
        }
        height: 22
        width: height
        color: "transparent"

        Image {
            anchors {
                fill: parent
                margins: 2
            }
            source: imageUrl
            layer.enabled: true
            layer.effect: MultiEffect {
                colorization: 1.0
                colorizationColor: palette.text
                brightness: 1.0
            }

            MouseArea {
                anchors.fill: parent
                onClicked: imageClicked()
            }

        }
    }
}

