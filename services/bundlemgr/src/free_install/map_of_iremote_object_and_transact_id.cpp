/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "map_of_iremote_object_and_transact_id.h"

namespace OHOS {
namespace AppExecFwk {
MapOfIRemoteObjectAndTransatId::MapOfIRemoteObjectAndTransatId()
{
}

MapOfIRemoteObjectAndTransatId::~MapOfIRemoteObjectAndTransatId()
{
}
std::map<std::string, FreeInstallParams> MapOfIRemoteObjectAndTransatId::
MapOfIRemoteObjectAndTransatId::GetFreeInstallParamsMap()
{
    return freeInstallParamsMap;
}

void MapOfIRemoteObjectAndTransatId::putFreeInstallParamsMap
(std::string transactId, const FreeInstallParams &freeInstallParams)
{
    freeInstallParamsMap.emplace(transactId, freeInstallParams);
}

bool MapOfIRemoteObjectAndTransatId::GetFreeInstallParams(std::string transactId, FreeInstallParams &freeInstallParams)
{
    auto amsNode  = freeInstallParamsMap.find(transactId);
    if (amsNode != freeInstallParamsMap.end()) {
        freeInstallParams = amsNode->second;
        return true;
    }
    return false;
}

bool MapOfIRemoteObjectAndTransatId::RemoveFreeInstallParamsMap(std::string transactId)
{
    return freeInstallParamsMap.erase(transactId);
}


int MapOfIRemoteObjectAndTransatId::GetFreeInstallParamsMapSize()
{
    return freeInstallParamsMap.size();
}

}  // namespace AppExecFwk
}  // namespace OHOS