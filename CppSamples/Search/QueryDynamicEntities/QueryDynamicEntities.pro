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
TARGET = QueryDynamicEntities

_arcgis_api_key = $$(ARCGIS_API_KEY)
isEmpty(_arcgis_api_key) {
    warning("Build environment variable ARCGIS_API_KEY has no value. Set it to your API key to enable API key authentication for your app")
} else {
    message("API key set from environment variable ARCGIS_API_KEY")
    DEFINES += ARCGIS_API_KEY=$$_arcgis_api_key
}
unset(_arcgis_api_key)

include($$PWD/../../../ArcGISRuntimeVersion.pri)
include($$PWD/arcgisruntime.pri)

#-------------------------------------------------------------------------------

HEADERS += \
    CustomDynamicEntityDataSource.h \
    QueryDynamicEntities.h \
    FlightInfoListModel.h

SOURCES += \
    CustomDynamicEntityDataSource.cpp \
    main.cpp \
    QueryDynamicEntities.cpp \
    FlightInfoListModel.cpp

RESOURCES += QueryDynamicEntities.qrc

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
