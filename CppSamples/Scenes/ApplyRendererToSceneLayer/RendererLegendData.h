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

// DISCLAIMER: This class was created specifically for the
// "Apply Renderers to Scene Layer" sample and is not intended
// for general use.

#ifndef RENDERERLEGENDDATA_H
#define RENDERERLEGENDDATA_H

#include <QVariantMap>

namespace Esri::ArcGISRuntime
{
  class Renderer;
}

namespace ApplyRendererToSceneLayerLegend
{
  QVariantMap dataForRenderer(const Esri::ArcGISRuntime::Renderer* renderer);
}

#endif // RENDERERLEGENDDATA_H
