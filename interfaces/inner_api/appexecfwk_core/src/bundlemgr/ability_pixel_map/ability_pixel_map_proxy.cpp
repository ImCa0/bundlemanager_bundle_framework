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

#include "ability_pixel_map_proxy.h"

#include "app_log_wrapper.h"
#include "hitrace_meter.h"
#include "ipc_types.h"
#include "parcel.h"

namespace OHOS {
namespace AppExecFwk {
AbilityPixelMapProxy::AbilityPixelMapProxy(const sptr<IRemoteObject>& object)
    : IRemoteProxy<IAbilityPixelMap>(object)
{
    APP_LOGD("create AbilityPixelMapProxy.");
}

AbilityPixelMapProxy::~AbilityPixelMapProxy()
{
    APP_LOGD("destroy AbilityPixelMapProxy.");
}

#ifdef BUNDLE_FRAMEWORK_GRAPHICS
std::shared_ptr<Media::PixelMap> AbilityPixelMapProxy::GetAbilityPixelMapIcon(const std::string &bundleName,
    const std::string &abilityName)
{
    HITRACE_METER_NAME(HITRACE_TAG_APP, __PRETTY_FUNCTION__);
    APP_LOGI("begin to get ability pixelmap icon of %{public}s, %{public}s", bundleName.c_str(), abilityName.c_str());
    if (bundleName.empty() || abilityName.empty()) {
        APP_LOGE("fail to GetAbilityPixelMapIcon due to params empty");
        return nullptr;
    }

    MessageParcel data;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        APP_LOGE("fail to GetAbilityPixelMapIcon due to write InterfaceToken fail");
        return nullptr;
    }
    if (!data.WriteString(bundleName)) {
        APP_LOGE("fail to GetAbilityPixelMapIcon due to write bundleName fail");
        return nullptr;
    }
    if (!data.WriteString(abilityName)) {
        APP_LOGE("fail to GetAbilityPixelMapIcon due to write abilityName fail");
        return nullptr;
    }
    MessageParcel reply;
    if (!SendTransactCmd(IAbilityPixelMap::Message::GET_ABILITY_PIXELMAP_ICON, data, reply)) {
        APP_LOGE("SendTransactCmd result false");
        return nullptr;
    }
    if (!reply.ReadBool()) {
        APP_LOGE("reply result false");
        return nullptr;
    }
    std::shared_ptr<Media::PixelMap> info(reply.ReadParcelable<Media::PixelMap>());
    if (!info) {
        APP_LOGE("readParcelableInfo failed");
        return nullptr;
    }
    APP_LOGD("get ability pixelmap icon success");
    return info;
}

std::shared_ptr<Media::PixelMap> AbilityPixelMapProxy::GetAbilityPixelMapIcon(const std::string &bundleName,
    const std::string &moduleName, const std::string &abilityName)
{
    HITRACE_METER_NAME(HITRACE_TAG_APP, __PRETTY_FUNCTION__);
    APP_LOGI("begin to get ability pixelmap icon of %{public}s, %{public}s", bundleName.c_str(), abilityName.c_str());
    if (bundleName.empty() || moduleName.empty() || abilityName.empty()) {
        APP_LOGE("fail to GetAbilityPixelMapIcon due to params empty");
        return nullptr;
    }

    MessageParcel data;
    if (!data.WriteInterfaceToken(GetDescriptor())) {
        APP_LOGE("fail to GetAbilityPixelMapIcon due to write InterfaceToken fail");
        return nullptr;
    }
    if (!data.WriteString(bundleName)) {
        APP_LOGE("fail to GetAbilityPixelMapIcon due to write bundleName fail");
        return nullptr;
    }
    if (!data.WriteString(moduleName)) {
        APP_LOGE("fail to GetAbilityPixelMapIcon due to write moduleName fail");
        return nullptr;
    }
    if (!data.WriteString(abilityName)) {
        APP_LOGE("fail to GetAbilityPixelMapIcon due to write abilityName fail");
        return nullptr;
    }
    MessageParcel reply;
    if (!SendTransactCmd(IAbilityPixelMap::Message::GET_ABILITY_PIXELMAP_ICON_WITH_MODULE_NAME, data, reply)) {
        APP_LOGE("SendTransactCmd result false");
        return nullptr;
    }
    if (!reply.ReadBool()) {
        APP_LOGE("reply result false");
        return nullptr;
    }
    std::shared_ptr<Media::PixelMap> info(reply.ReadParcelable<Media::PixelMap>());
    if (!info) {
        APP_LOGE("readParcelableInfo failed");
        return nullptr;
    }
    APP_LOGD("get ability pixelmap icon success");
    return info;
}
#endif

bool AbilityPixelMapProxy::SendTransactCmd(IAbilityPixelMap::Message code, MessageParcel& data, MessageParcel& reply)
{
    MessageOption option(MessageOption::TF_SYNC);
    sptr<IRemoteObject> remote = Remote();
    if (remote == nullptr) {
        APP_LOGE("failed to send request %{public}d due to remote object null.", code);
        return false;
    }
    int32_t result = remote->SendRequest(code, data, reply, option);
    if (result != NO_ERROR) {
        APP_LOGE("receive error code %{public}d in transact %{public}d", result, code);
        return false;
    }
    return true;
}
} // AppExecFwk
} // OHOS
