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

#include "fa_service_center_connection.h"

#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
FaServiceCenterConnection::~FaServiceCenterConnection()
{
    APP_LOGI("FaServiceCenterConnection destory");
}

void FaServiceCenterConnection::OnAbilityConnectDone(
    const AppExecFwk::ElementName &element, const sptr<IRemoteObject> &remoteObject, int32_t resultCode)
{
    APP_LOGI("OnAbilityConnectDone bundleName:%{public}s", element.GetBundleName().c_str());
    APP_LOGI("OnAbilityConnectDone resultCode:%{public}d", resultCode);
}

void FaServiceCenterConnection::OnAbilityDisconnectDone(const AppExecFwk::ElementName &element, int32_t resultCode)
{
    APP_LOGI("OnAbilityDisconnectDone resultCode:%{public}d", resultCode);
}

}  // namespace AppExecFwk
}  // namespace OHOS