// [WriteFile Name=AddGaussianSplatLayer, Category=Layers]
// [Legal]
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
// [Legal]

#ifndef ADDGAUSSIANSPLATLAYER_H
#define ADDGAUSSIANSPLATLAYER_H

// ArcGIS Maps SDK headers
#include "Camera.h"
#include "MapViewTypes.h"

// Qt headers
#include <QList>
#include <QObject>
#include <QString>
#include <QStringList>

namespace Esri::ArcGISRuntime {
class GaussianSplatLayer;
class LocalSceneQuickView;
class Scene;
}

Q_MOC_INCLUDE("LocalSceneQuickView.h")

class AddGaussianSplatLayer : public QObject
{
    Q_OBJECT

    Q_PROPERTY(Esri::ArcGISRuntime::LocalSceneQuickView* sceneView MEMBER m_sceneView
                   WRITE setSceneView NOTIFY sceneViewChanged)
    Q_PROPERTY(QStringList layerNames MEMBER m_layerNames CONSTANT)
    Q_PROPERTY(int selectedLayerIndex MEMBER m_selectedLayerIndex
                   WRITE setSelectedLayerIndex NOTIFY selectedLayerIndexChanged)
    Q_PROPERTY(double splatBudgetFactor MEMBER m_splatBudgetFactor
                   WRITE setSplatBudgetFactor NOTIFY splatBudgetFactorChanged)
    Q_PROPERTY(QString drawStatus READ drawStatus NOTIFY drawStatusChanged)

public:
    explicit AddGaussianSplatLayer(QObject* parent = nullptr);
    ~AddGaussianSplatLayer() override;

    static void init();

signals:
    void sceneViewChanged();
    void selectedLayerIndexChanged();
    void splatBudgetFactorChanged();
    void drawStatusChanged();

private:
    void setSceneView(Esri::ArcGISRuntime::LocalSceneQuickView* sceneView);
    void setSelectedLayerIndex(int index);
    void setSplatBudgetFactor(double factor);
    QString drawStatus() const;
    void updateDrawStatus(Esri::ArcGISRuntime::DrawStatus status);

    Esri::ArcGISRuntime::Scene* m_scene = nullptr;
    Esri::ArcGISRuntime::LocalSceneQuickView* m_sceneView = nullptr;
    QList<Esri::ArcGISRuntime::GaussianSplatLayer*> m_layers;
    QList<Esri::ArcGISRuntime::Camera> m_cameras;
    const QStringList m_layerNames{QStringLiteral("Phoenix"), QStringLiteral("Denver Broncos"),
                                   QStringLiteral("Milano City")};
    int m_selectedLayerIndex = 0;
    double m_splatBudgetFactor = 1.0;
    QString m_drawStatus = QStringLiteral("Unknown");
};

#endif // ADDGAUSSIANSPLATLAYER_H
