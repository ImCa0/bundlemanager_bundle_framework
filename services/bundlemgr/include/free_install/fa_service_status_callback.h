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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_FA_SERVICE_STATUS_CALLBACK_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_FA_SERVICE_STATUS_CALLBACK_H

#include <iremote_object.h>
#include <iremote_stub.h>

#include "ability_info.h"
#include "bundle_connect_ability_mgr.h"
#include "fa_service_status_callback_stub.h"
#include "install_result.h"

namespace OHOS {
namespace AppExecFwk {
class BundleConnectAbilityMgr;
/**
 * @class FAServiceStatusCallback
 * FAServiceStatusCallback.
 */
class FAServiceStatusCallback : public FAServiceStatusCallbackStub {
public:
    explicit FAServiceStatusCallback(const std::weak_ptr<BundleConnectAbilityMgr> &server);
    virtual ~FAServiceStatusCallback() = default;
    /**
     * @brief  free install is complete.
     * @param installResult install result
     */
    void OnInstallFinished(std::string installResult);

private:
    std::weak_ptr<BundleConnectAbilityMgr> server_;
};
}  //  namespace AppExecFwk
}  //  namespace OHOS
#endif  //  FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_FA_SERVICE_STATUS_CALLBACK_H
