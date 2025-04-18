/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "bundle_manager_element_name.h"
#include "app_log_wrapper.h"
#include "element_name.h"
#include "securec.h"

using OHOS::AppExecFwk::ElementName;

namespace OHOS {
namespace CJSystemapi {
namespace BundleManager {

char* CreateCStringFromString(const std::string& source)
{
    if (source.size() == 0) {
        return nullptr;
    }
    size_t length = source.size() + 1;
    auto res = static_cast<char*>(malloc(length));
    if (res == nullptr) {
        APP_LOGE("null res");
        return nullptr;
    }
    if (strcpy_s(res, length, source.c_str()) != 0) {
        free(res);
        APP_LOGE("Strcpy failed");
        return nullptr;
    }
    return res;
}

extern "C" {
FFI_EXPORT ElementNameHandle FfiElementNameCreateWithContent(
    char* deviceId, char* bundleName, char* abilityName, char* moduleName)
{
    return new ElementName(deviceId, bundleName, abilityName, moduleName);
}

FFI_EXPORT void FfiElementNameDelete(ElementNameHandle elementNameHandle)
{
    if (elementNameHandle == nullptr) {
        APP_LOGE("null elementNameHandle");
        return;
    }
    auto actualElementName = reinterpret_cast<ElementName*>(elementNameHandle);
    delete actualElementName;
    actualElementName = nullptr;
}

// The return variable needs to delete in Cangjie by `FFICJElementNameParamsDelete`.
FFI_EXPORT ElementNameParamsV2* FfiElementNameGetElementNameInfo(ElementNameHandle elementNameHandle)
{
    ElementNameParamsV2* buffer = static_cast<ElementNameParamsV2*>(malloc(sizeof(ElementNameParamsV2)));
    if (buffer == nullptr) {
        APP_LOGE("null buffer");
        return nullptr;
    }

    auto actualElementName = reinterpret_cast<ElementName*>(elementNameHandle);
    buffer->deviceId = CreateCStringFromString(actualElementName->GetDeviceID());
    buffer->bundleName = CreateCStringFromString(actualElementName->GetBundleName());
    buffer->abilityName = CreateCStringFromString(actualElementName->GetAbilityName());
    buffer->moduleName = CreateCStringFromString(actualElementName->GetModuleName());
    buffer->shortName = CreateCStringFromString("");
    return buffer;
}

FFI_EXPORT void FfiElementNameParamsDelete(ElementNameParamsV2* elementNameParams)
{
    free(static_cast<void*>(elementNameParams->deviceId));
    free(static_cast<void*>(elementNameParams->bundleName));
    free(static_cast<void*>(elementNameParams->abilityName));
    free(static_cast<void*>(elementNameParams->moduleName));
    free(static_cast<void*>(elementNameParams->shortName));
    free(static_cast<void*>(elementNameParams));
}
}

} // BundleManager
} // CJSystemapi
} // OHOS
