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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_FREE_INSTALL_PARAMS_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_FREE_INSTALL_PARAMS_H

#include <map>
#include <string>

#include "free_install_params.h"
#include "singleton.h"

namespace OHOS {
namespace AppExecFwk {
class FreeInstallParamsMap  {
    DECLARE_DELAYED_SINGLETON(FreeInstallParamsMap);
public:
    /**
    * @brief Start the bundle manager service.
    * @return Return the map of FreeInstallParams,which will be using when get FA service call back.
    */
    std::map<std::string, FreeInstallParams> GetFreeInstallParamsMap();
    int GetFreeInstallParamsMapSize();
    /**
     * @brief Set freeInstallParams into the designated map, key is transactId.
     * @param transactId Key of  the ability manager service callback
     * @param callback Ability manager service callback
     */
    void PutFreeInstallParamsMap(std::string transactId, const FreeInstallParams &freeInstallParams);
    /**
     * @brief Get the freeInstallParams with transactId
     * @param transactId Key of  the ability manager service callback
     * @param callback Ability manager service callback
     * @return Returns true if create async task successfully called; returns false otherwise.
     */
    bool GetFreeInstallParams(std::string transactId, FreeInstallParams &freeInstallParams);
    /**
     * @brief Delete the freeInstallParams  with transactId
     * @param transactId Key of  the ability manager service callback
     * @return Returns true if create async task successfully called; returns false otherwise.
     */
    bool RemoveFreeInstallParamsMap(std::string transactId);

private:
    std::map<std::string, FreeInstallParams> freeInstallParamsMap;
    DISALLOW_COPY_AND_MOVE(FreeInstallParamsMap);
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // #ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_FREE_INSTALL_PARAMS_H