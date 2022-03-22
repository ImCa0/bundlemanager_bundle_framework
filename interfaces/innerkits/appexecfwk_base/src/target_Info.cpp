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

#include "app_log_wrapper.h"
#include "parcel_macro.h"
#include "string_ex.h"
#include "target_Info.h"

namespace OHOS{
namespace AppExecFwk{

    bool TargetInfo::ReadFromParcel(Parcel &parcel)
    {
        transactId = Str16ToStr8(parcel.ReadString16());
        bundleName = Str16ToStr8(parcel.ReadString16());
        moduleName = Str16ToStr8(parcel.ReadString16());
        abilityName = Str16ToStr8(parcel.ReadString16());
        flags = parcel.ReadInt32();
        callingUid = parcel.ReadInt32();
        callingAppType = parcel.ReadInt32();
        if (!parcel.ReadStringVector(&callingBundleNames)) {
            APP_LOGE("read callingBundleNames from parcel failed");
            return false;
        }

        if (!parcel.ReadStringVector(&callingAppIds)) {
            APP_LOGE("read callingAppIds from parcel failed");
            return false;
        }

        return true;
    }

    bool TargetInfo::Marshalling(Parcel &parcel) const
    {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(transactId));
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(bundleName));
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(moduleName));
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(abilityName));
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, flags);
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, callingUid);
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, callingAppType);
        for (auto &callingBundleName : callingBundleNames) {
            WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(callingBundleName));
        }
        for (auto &callingAppId : callingAppIds) {
            WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(callingAppId));
        }

        return true;
    }

    TargetInfo *TargetInfo::Unmarshalling(Parcel &parcel)
    {
        TargetInfo *targetInfo = new (std::nothrow) TargetInfo();
        if (targetInfo && !targetInfo->ReadFromParcel(parcel)) {
            APP_LOGE("read from parcel failed");
            delete targetInfo;
            targetInfo = nullptr;
        }
        return targetInfo;
    }

}  //  namespace AppExecFwk
}  //  namespace OHOS