/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "app_dependent_shared_package_info.h"

#include "app_log_wrapper.h"
#include "json_util.h"
#include "nlohmann/json.hpp"
#include "parcel_macro.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
bool AppInfo::ReadFromParcel(Parcel &parcel)
{
    bundleName = Str16ToStr8(parcel.ReadString16());
    moduleName = Str16ToStr8(parcel.ReadString16());
    return true;
}

bool AppInfo::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(bundleName));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(moduleName));
    return true;
}

AppInfo *AppInfo::Unmarshalling(Parcel &parcel)
{
    AppInfo *info = new (std::nothrow) AppInfo();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

bool AppDependentSharedPackageInfo::ReadFromParcel(Parcel &parcel)
{
    std::unique_ptr<AppInfo> info(parcel.ReadParcelable<AppInfo>());
    if (!info) {
        APP_LOGE("ReadParcelable<AppInfo> failed");
        return false;
    }
    appInfo = *info;

    int32_t size;
    READ_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, size);
    CONTAINER_SECURITY_VERIFY(parcel, size, &sharedPackages);
    for (auto i = 0; i < size; i++) {
        std::unique_ptr<SharedPackageInfo> packageInfo(parcel.ReadParcelable<SharedPackageInfo>());
        if (!packageInfo) {
            APP_LOGE("ReadParcelable<SharedPackageInfo> failed");
            return false;
        }
        sharedPackages.emplace_back(*packageInfo);
    }

    return true;
}

bool AppDependentSharedPackageInfo::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &appInfo);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, sharedPackages.size());
    for (auto &info : sharedPackages) {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &info);
    }
    return true;
}

AppDependentSharedPackageInfo *AppDependentSharedPackageInfo::Unmarshalling(Parcel &parcel)
{
    AppDependentSharedPackageInfo *info = new (std::nothrow) AppDependentSharedPackageInfo();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}
} // AppExecFwk
} // OHOS