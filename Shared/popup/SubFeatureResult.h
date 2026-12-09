/*******************************************************************************
 *  Copyright 2012-2026 Esri
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 ******************************************************************************/

#ifndef SUBFEATURERESULT_H
#define SUBFEATURERESULT_H

// Qt
#include <QString>

namespace Esri::ArcGISRuntime
{
  class Popup;
}

namespace Dsa
{

  class SubFeatureResult
  {
  public:
    explicit SubFeatureResult(Esri::ArcGISRuntime::Popup* popup, QString timestamp);

    Esri::ArcGISRuntime::Popup* popup() const;
    QString timestamp() const;
    int position() const;
    void setPosition(int position);

  private:
    Esri::ArcGISRuntime::Popup* m_popup = nullptr;
    QString m_timestamp;
    int m_position = 0;
  };

} // namespace Dsa

#endif // SUBFEATURERESULT_H
