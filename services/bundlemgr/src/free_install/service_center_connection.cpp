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
    APP_LOGD("enter");
    remoteObject_ = remoteObject;

    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);
    if (!data.WriteInterfaceToken(Str8ToStr16("token test"))) {
        APP_LOGE("fail to WriteInterfaceToken due to write MessageParcel fail");
        return;
    }
    data.WriteInt32(666);
    BundleInfo2 bundleInfo2;
    bundleInfo2.name = "name2222222";
    bundleInfo2.versionCode = 66;
    auto str = GetJsonStrFromInfo<BundleInfo2>(bundleInfo2);
    APP_LOGD("json = %{public}s", str.c_str());
    data.WriteString16(Str8ToStr16(str));

    sptr<ServiceCenterCallback> callback(new (std::nothrow) ServiceCenterCallback());
    data.WriteRemoteObject(callback);

    int32_t ret = remoteObject_->SendRequest(1, data, reply, option);
    
    APP_LOGD("end, resultCode = %{public}d", ret);
}

void ServiceCenterConnection::OnAbilityDisconnectDone(const AppExecFwk::ElementName &element, int resultCode)
{
    remoteObject_ = nullptr;
}

sptr<IRemoteObject> ServiceCenterConnection::GetRemoteObject()
{
    return remoteObject_;
}
}  // namespace AppExecFwk
}  // namespace OHOS