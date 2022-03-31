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

#include "free_install_params_map.h"

#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
FreeInstallParamsMap::FreeInstallParamsMap()
{
}

FreeInstallParamsMap::~FreeInstallParamsMap()
{
}
std::map<std::string, FreeInstallParams> FreeInstallParamsMap::
FreeInstallParamsMap::GetFreeInstallParamsMap()
{
    return freeInstallParamsMap;
}

void FreeInstallParamsMap::PutFreeInstallParamsMap
(std::string transactId, const FreeInstallParams &freeInstallParams)
{
    freeInstallParamsMap.emplace(transactId, freeInstallParams);
}

bool FreeInstallParamsMap::GetFreeInstallParams(std::string transactId, FreeInstallParams &freeInstallParams)
{
    auto amsNode  = freeInstallParamsMap.find(transactId);
    if (amsNode != freeInstallParamsMap.end()) {
        freeInstallParams = amsNode->second;
        return true;
    }
    APP_LOGD("amsNode is nullptr");
    return false;
}

bool FreeInstallParamsMap::RemoveFreeInstallParamsMap(std::string transactId)
{
    return freeInstallParamsMap.erase(transactId);
}


int FreeInstallParamsMap::GetFreeInstallParamsMapSize()
{
    return freeInstallParamsMap.size();
}
}  // namespace AppExecFwk
}  // namespace OHOS