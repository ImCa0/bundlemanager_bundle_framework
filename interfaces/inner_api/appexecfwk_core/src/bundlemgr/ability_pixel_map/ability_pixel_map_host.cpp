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

#include "ability_pixel_map_host.h"

#include "app_log_wrapper.h"
#include "appexecfwk_errors.h"
#include "hitrace_meter.h"
#include "ipc_types.h"

namespace OHOS {
namespace AppExecFwk {
AbilityPixelMapHost::AbilityPixelMapHost()
{
    APP_LOGD("create AbilityPixelMapHost.");
}

int AbilityPixelMapHost::OnRemoteRequest(
    uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    APP_LOGI("AbilityPixelMapHost OnRemoteRequest, message code : %{public}u", code);
    std::u16string descriptor = AbilityPixelMapHost::GetDescriptor();
    std::u16string remoteDescriptor = data.ReadInterfaceToken();
    if (descriptor != remoteDescriptor) {
        APP_LOGE("descriptor invalid.");
        return OBJECT_NULL;
    }

    switch (code) {
        case IAbilityPixelMap::Message::GET_ABILITY_PIXELMAP_ICON:
            return HandleGetAbilityPixelMapIcon(data, reply);
        case IAbilityPixelMap::Message::GET_ABILITY_PIXELMAP_ICON_WITH_MODULE_NAME:
            return HandleGetAbilityPixelMapIconWithModuleName(data, reply);
        default:
            APP_LOGW("AbilityPixelMapHost receive unknown code, code = %{public}d", code);
            return IPCObjectStub::OnRemoteRequest(code, data, reply, option);
    }
}

ErrCode AbilityPixelMapHost::HandleGetAbilityPixelMapIcon(Parcel &data, Parcel &reply)
{
#ifdef BUNDLE_FRAMEWORK_GRAPHICS
    HITRACE_METER_NAME(HITRACE_TAG_APP, __PRETTY_FUNCTION__);
    std::string bundleName = data.ReadString();
    std::string abilityName = data.ReadString();

    APP_LOGI("HandleGetAbilityPixelMapIcon:%{public}s, %{public}s", bundleName.c_str(), abilityName.c_str());
    std::shared_ptr<Media::PixelMap> pixelMap = GetAbilityPixelMapIcon(bundleName, abilityName);
    if (!pixelMap) {
        APP_LOGE("GetAbilityPixelMapIcon failed");
        return ERR_APPEXECFWK_PARCEL_ERROR;
    }
    if (!reply.WriteBool(true)) {
        APP_LOGE("write failed");
        return ERR_APPEXECFWK_PARCEL_ERROR;
    }
    if (!reply.WriteParcelable(pixelMap.get())) {
        APP_LOGE("pixelMap write failed");
        return ERR_APPEXECFWK_PARCEL_ERROR;
    }
#endif
    return ERR_OK;
}

ErrCode AbilityPixelMapHost::HandleGetAbilityPixelMapIconWithModuleName(Parcel &data, Parcel &reply)
{
#ifdef BUNDLE_FRAMEWORK_GRAPHICS
    HITRACE_METER_NAME(HITRACE_TAG_APP, __PRETTY_FUNCTION__);
    std::string bundleName = data.ReadString();
    std::string moduleName = data.ReadString();
    std::string abilityName = data.ReadString();

    APP_LOGI("HandleGetAbilityPixelMapIcon:%{public}s, %{public}s, %{public}s",
        bundleName.c_str(), moduleName.c_str(), abilityName.c_str());
    std::shared_ptr<Media::PixelMap> pixelMap = GetAbilityPixelMapIcon(bundleName, moduleName, abilityName);
    if (!pixelMap) {
        APP_LOGE("GetAbilityPixelMapIcon failed");
        return ERR_APPEXECFWK_PARCEL_ERROR;
    }
    if (!reply.WriteBool(true)) {
        APP_LOGE("write failed");
        return ERR_APPEXECFWK_PARCEL_ERROR;
    }
    if (!reply.WriteParcelable(pixelMap.get())) {
        APP_LOGE("pixelMap write failed");
        return ERR_APPEXECFWK_PARCEL_ERROR;
    }
#endif
    return ERR_OK;
}
} // AppExecFwk
} // OHOS