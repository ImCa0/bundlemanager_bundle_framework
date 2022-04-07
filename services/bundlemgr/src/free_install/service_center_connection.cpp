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

#include "service_center_connection.h"

#include <semaphore.h>

#include "app_log_wrapper.h"
#include "parcel.h"
#include "json_util.h"
#include "bundle_info.h"
#include "service_center_callback.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {

void ServiceCenterConnection::OnAbilityConnectDone(
    const AppExecFwk::ElementName &element, const sptr<IRemoteObject> &remoteObject, int resultCode)
{
    APP_LOGD("enter OnAbilityConnectDone");
    remoteObject_ = remoteObject;
    APP_LOGD("remoteObject_ = remoteObject");
    connectState_ = ConnectState::CONNECTED;
    APP_LOGD("connectState_ = ConnectState::CONNECTED");
    sem_post(&sem_);
    APP_LOGD("sem_post");
}

void ServiceCenterConnection::OnAbilityDisconnectDone(const AppExecFwk::ElementName &element, int resultCode)
{
    APP_LOGD("enter OnAbilityDisconnectDone");
    remoteObject_ = nullptr;
}

sptr<IRemoteObject> ServiceCenterConnection::GetRemoteObject()
{
    return remoteObject_;
}
}  // namespace AppExecFwk
}  // namespace OHOS