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

#ifndef OHOS_BUNDLE_MANAGER_ELEMENT_NAME_H
#define OHOS_BUNDLE_MANAGER_ELEMENT_NAME_H

#include "native/ffi_remote_data.h"
#include "cj_common_ffi.h"

namespace OHOS {
namespace CJSystemapi {
namespace BundleManager {

using ElementNameHandle = void*;

extern "C" {

struct ElementNameParamsV2 {
    char* deviceId;
    char* bundleName;
    char* abilityName;
    char* shortName;
    char* moduleName;
};

FFI_EXPORT ElementNameHandle FfiElementNameCreateWithContent(
    char* deviceId, char* bundleName, char* abilityName, char* moduleName);
FFI_EXPORT void FfiElementNameDelete(ElementNameHandle elementNameHandle);
FFI_EXPORT ElementNameParamsV2* FfiElementNameGetElementNameInfo(ElementNameHandle elementNameHandle);
FFI_EXPORT void FfiElementNameParamsDelete(ElementNameParamsV2* elementNameParams);
}
} // BundleManager
} // CJSystemapi
} // OHOS

#endif // OHOS_BUNDLE_MANAGER_ELEMENT_NAME_H
