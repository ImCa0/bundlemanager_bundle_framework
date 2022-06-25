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

#include "bundle_connect_fa_manager.h"

#include "app_log_wrapper.h"
#include "ability_manager_client.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string SERVICE_CENTER_BUNDLE_NAME = "com.ohos.hag.famanager";
const std::string SERVICE_CENTER_ABILITY_NAME = "com.ohos.hag.famanager.HapInstallServiceAbility";
}

bool BundleConnectFaManager::ConnectAbility(const Want &want, const sptr<IRemoteObject> &callerToken)
{
    APP_LOGI("ConnectAbility start target bundle = %{public}s", want.GetBundle().c_str());
    std::unique_lock<std::mutex> lock(mutex_);
    faServiceCenterConnection_ = new (std::nothrow) FaServiceCenterConnection();
    Want serviceCenterWant;
    serviceCenterWant.SetElementName(SERVICE_CENTER_BUNDLE_NAME, SERVICE_CENTER_ABILITY_NAME);
    int result = AbilityManagerClient::GetInstance()->ConnectAbility(want, faServiceCenterConnection_, callerToken);
    if (result == ERR_OK) {
        APP_LOGI("ConnectAbility success");
    } else {
        APP_LOGI("ConnectAbility failed");
    }
    return true;
}
}  // namespace AppExecFwk
}  // namespace OHOS
