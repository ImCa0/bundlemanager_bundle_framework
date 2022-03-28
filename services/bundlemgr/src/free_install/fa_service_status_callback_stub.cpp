/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "fa_service_status_callback_stub.h"

#include "hilog_wrapper.h"
#include "ipc_types.h"
#include "json_util.h"
#include "message_parcel.h"

namespace OHOS {
namespace AppExecFwk {
FAServiceStatusCallbackStub::FAServiceStatusCallbackStub()
{
    APP_LOGI("FAServiceStatusCallbackStub is created");
}

int FAServiceStatusCallbackStub::OnInstallFinishedInner(MessageParcel &data, MessageParcel &reply)
{
    auto result = data.ReadString();
    InstallResult installResult;
    //  if (!ParseInfoFromJsonStr(result.c_str(), installResult)) {
    //         APP_LOGE("Parse info from json fail");
    //         return ERR_INVALID_STATE;
    //     }
    OnInstallFinished(installResult);
    return NO_ERROR;
}

int FAServiceStatusCallbackStub::OnRemoteRequest(
    uint32_t code, MessageParcel &data, MessageParcel &reply, MessageOption &option)
{
    std::u16string descriptor = FAServiceStatusCallbackStub::GetDescriptor();
    std::u16string remoteDescriptor = data.ReadInterfaceToken();
    if (descriptor != remoteDescriptor) {
        HILOG_INFO("Local descriptor is not equal to remote");
        return ERR_INVALID_STATE;
    }
    return (this->OnInstallFinishedInner)(data, reply);
}
}  // namespace AppExecFwk
}  // namespace OHOS
