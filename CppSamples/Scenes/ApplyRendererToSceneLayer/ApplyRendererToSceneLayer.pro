#-------------------------------------------------
# Copyright 2026 Esri.

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
# http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#-------------------------------------------------

mac {
    cache()
}

#-------------------------------------------------------------------------------

CONFIG += c++17

# additional modules are pulled in via arcgisruntime.pri
QT += qml quick

TEMPLATE = app
TARGET = ApplyRendererToSceneLayer

include($$PWD/../../../ArcGISRuntimeVersion.pri)
include($$PWD/arcgisruntime.pri)

#-------------------------------------------------------------------------------

# Uncomment the following to embed the ArcGIS API key in the build files when running qmake so it is available to deployed applications.
# Note that this option will include your API key in the build files and binaries.

# _embedded_arcgis_api_key = $$(ARCGIS_API_KEY)
# isEmpty(_embedded_arcgis_api_key) {
#     warning("Build environment variable ARCGIS_API_KEY has no value. Set it to your API key to enable API key authentication for your app.")
# } else {
#     message("Compiling with API key from environment variable ARCGIS_API_KEY. Build files and binaries will contain this key.")
#     DEFINES += EMBEDDED_ARCGIS_API_KEY=$$_embedded_arcgis_api_key
# }
# unset(_embedded_arcgis_api_key)

#-------------------------------------------------------------------------------

HEADERS += \
    ApplyRendererToSceneLayer.h

SOURCES += \
    main.cpp \
    ApplyRendererToSceneLayer.cpp

RESOURCES += ApplyRendererToSceneLayer.qrc

#-------------------------------------------------------------------------------

win32 {
    LIBS += \
        Ole32.lib
}

ios {
    INCLUDEPATH += $$PWD
    DEPENDPATH += $$PWD

    OTHER_FILES += \
        $$PWD/Info.plist

    QMAKE_INFO_PLIST = $$PWD/Info.plist
}

android {
    INCLUDEPATH += $$PWD
    DEPENDPATH += $$PWD
}
