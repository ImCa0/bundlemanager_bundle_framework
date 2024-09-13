/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "bundle_stat_info.h"

#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>

#include "parcel_macro.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
bool BundleStatInfo::ReadFromParcel(Parcel &parcel)
{
    std::u16string bundleNameVal;
    READ_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, bundleNameVal);
    bundleName = Str16ToStr8(bundleNameVal);
    READ_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, appIndex);
    READ_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, uid);
    int32_t bundleStatsSize;
    READ_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, bundleStatsSize);
    CONTAINER_SECURITY_VERIFY(parcel, bundleStatsSize, &bundleStats);
    for (int32_t index = 0; index < bundleStatsSize; ++index) {
        bundleStats.emplace_back(parcel.ReadInt64());
    }
    return true;
}

BundleStatInfo *BundleStatInfo::Unmarshalling(Parcel &parcel)
{
    BundleStatInfo *info = new (std::nothrow) BundleStatInfo();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }

    return info;
}

bool BundleStatInfo::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(bundleName));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, appIndex);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, uid);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, bundleStats.size());
    for (auto &bundleStat : bundleStats) {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int64, parcel, bundleStat);
    }
    return true;
}
} // namespace AppExecFwk
} // namespace OHOS