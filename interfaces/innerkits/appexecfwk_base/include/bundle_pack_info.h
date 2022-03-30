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

#ifndef FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_BASE_INCLUDE_BUNDLE_PACK_INFO_H
#define FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_BASE_INCLUDE_BUNDLE_PACK_INFO_H

#include <vector>

#include "bundle_constants.h"
#include "parcel.h"

namespace OHOS {
namespace AppExecFwk {
struct PackageConfig : public Parcelable {
    std::vector<std::string> deviceType;
    std::string name;
    std::string moduleType;
    bool deliveryWithInstall = false;

    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static PackageConfig *Unmarshalling(Parcel &parcel);
};

struct ModuleDistroInfo : public Parcelable {
    bool deliveryWithInstall = false;
    bool installationFree = false;
    std::string moduleName;
    std::string moduleType;
    std::string mainAbility;

    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static ModuleDistroInfo *Unmarshalling(Parcel &parcel);
};

struct AbilityFormInfo : public Parcelable {
    std::string name;
    std::string type;
    bool updateEnabled = false;
    std::string scheduledUpdateTime;
    int32_t updateDuration = 0;
    std::vector<int32_t> supportDimensions;
    int32_t defaultDimension = 0;

    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static AbilityFormInfo *Unmarshalling(Parcel &parcel);
};

struct ModuleAbilityInfo : public Parcelable {
    std::string name;
    std::string label;
    bool visible = false;
    std::vector<AbilityFormInfo> forms;

    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static ModuleAbilityInfo *Unmarshalling(Parcel &parcel);
};

struct Version : public Parcelable {
    std::string name;
    int32_t minCompatibleVersionCode = 0;
    int32_t code = 0;

    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static Version *Unmarshalling(Parcel &parcel);
};

struct ApiVersion : public Parcelable {
    std::string releaseType;
    int32_t compatible = 0;
    int32_t target = 0;

    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static ApiVersion *Unmarshalling(Parcel &parcel);
};

struct BundleConfigInfo : public Parcelable {
    std::string bundleName;
    Version version;

    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static BundleConfigInfo *Unmarshalling(Parcel &parcel);
};

struct ModuleConfigInfo : public Parcelable {
    ApiVersion apiVersion;
    std::vector<std::string> deviceType;
    ModuleDistroInfo distro;
    std::vector<ModuleAbilityInfo> abilities;

    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static ModuleConfigInfo *Unmarshalling(Parcel &parcel);
};

struct PackageSummary : public Parcelable {
    BundleConfigInfo app;
    std::vector<ModuleConfigInfo> modules;

    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static PackageSummary *Unmarshalling(Parcel &parcel);
};

struct BundlePackInfo : public Parcelable {
    // result
    PackageSummary summary;
    std::vector<PackageConfig> packages;

    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static BundlePackInfo *Unmarshalling(Parcel &parcel);
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_BASE_INCLUDE_BUNDLE_PACK_INFO_H
