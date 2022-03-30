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

#include "service_center_callback.h"

#include "app_log_wrapper.h"
#include "parcel.h"
#include "json_util.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {

int ServiceCenterCallback::OnRemoteRequest(uint32_t code, MessageParcel &data, MessageParcel &reply,
    MessageOption &option)
{
    APP_LOGD("code = %{public}d", code);
    auto token = Str16ToStr8(data.ReadInterfaceToken());
    APP_LOGD("token = %{public}s", token.c_str());
    int32_t num = data.ReadInt32();
    APP_LOGD("num = %{public}d", num);
    std::string json = Str16ToStr8(data.ReadString16());
    APP_LOGD("json = %{public}s", json.c_str());

    return 0;
}
}  // namespace AppExecFwk
}  // namespace OHOS