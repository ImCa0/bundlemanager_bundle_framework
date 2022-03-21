/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "target_ability_Info.h"
#include "string_ex.h"
#include "parcel_macro.h"
#include "app_log_wrapper.h"

namespace OHOS{
namespace AppExecFwk{

    bool TargetAbilityInfo::ReadFromParcel(Parcel &parcel)
    {
        version = Str16ToStr8(parcel.ReadString16());
        auto params = parcel.ReadParcelable<TargetInfo>();
        if (params != nullptr)
        {
            targetInfo = *params;
            delete params;
            params = nullptr;
        } else {return false;}
        targetExtSetting = Str16ToStr8(parcel.ReadString16());
        return true;
    }

    bool TargetAbilityInfo::Marshalling(Parcel &parcel) const
    {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(version));
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &targetInfo);
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(targetExtSetting));
        return true;
    }

    TargetAbilityInfo *TargetAbilityInfo::Unmarshalling(Parcel &parcel)
    {
        TargetAbilityInfo *targetAbilityInfo = new (std::nothrow) TargetAbilityInfo();
        if (targetAbilityInfo && !targetAbilityInfo->ReadFromParcel(parcel))
        {
            APP_LOGW("read from parcel failed");
            delete targetAbilityInfo;
            targetAbilityInfo = nullptr;
        }
        return targetAbilityInfo;
    }

    // void ConvertToCompatiableTargetInfo(TargetAbilityInfo& targetAbilityInfo) const
    // {
    //     targetAbilityInfo.version = version;
    //     targetAbilityInfo.targetInfo = targetInfo;
    //     targetAbilityInfo.targetExtSetting = targetExtSetting;
    // }

    }  //  namespace AppExecFwk
}  //  namespace OHOS