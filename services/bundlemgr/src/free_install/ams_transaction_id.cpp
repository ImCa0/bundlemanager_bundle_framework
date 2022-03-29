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

#include "ams_transaction_id.h"

namespace OHOS {
namespace AppExecFwk {
AmsTransactionId::AmsTransactionId()
{
}

AmsTransactionId::~AmsTransactionId()
{
}
std::map<std::string, FreeInstallParams> AmsTransactionId::AmsTransactionId::GetFreeInstallParamsMap()
{
    return freeInstallParamsMap;
}

void AmsTransactionId::putFreeInstallParamsMap
(std::string transactId, const FreeInstallParams &freeInstallParams)
{
    freeInstallParamsMap.emplace(transactId, freeInstallParams);
}

bool AmsTransactionId::GetFreeInstallParams(std::string transactId, FreeInstallParams &freeInstallParams)
{
    auto amsNode  = freeInstallParamsMap.find(transactId);
    if (amsNode != freeInstallParamsMap.end()) {
        freeInstallParams = amsNode->second;
        return true;
    }
    return false;
}

bool AmsTransactionId::RemoveFreeInstallParamsMap(std::string transactId)
{
    return freeInstallParamsMap.erase(transactId);
}


int AmsTransactionId::GetFreeInstallParamsMapSize()
{
    return freeInstallParamsMap.size();
}

}  // namespace AppExecFwk
}  // namespace OHOS