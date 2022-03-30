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

#include "bundle_pack_info.h"

#include "json_util.h"
#include "message_parcel.h"
#include "parcel_macro.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string PACKAGECONFIG_NAME = "name";
const std::string PACKAGECONFIG_DEVICETYPE = "deviceType";
const std::string PACKAGECONFIG_MODULETYPE = "moduleType";
const std::string PACKAGECONFIG_DELIVERYWITHINSTALL = "deliveryWithInstall";
const std::string BUNDLECONFIGINFO_BUNDLENAME = "bundleName";
const std::string BUNDLECONFIGINFO_VERSION = "version";
const std::string VERSION_NAME = "name";
const std::string VERSION_MINCOMPATIBLEVERSIONCODE = "minCompatibleVersionCode";
const std::string VERSION_CODE = "code";
const std::string APIVERSION_RELEASETYPE = "releaseType";
const std::string APIVERSION_COMPATIBLE = "compatible";
const std::string APIVERSION_TARGET = "target";
const std::string ABILITYFORMINFO_NAME = "name";
const std::string ABILITYFORMINFO_TYPE = "type";
const std::string ABILITYFORMINFO_UPDATEENABLED = "updateEnabled";
const std::string ABILITYFORMINFO_SCHEDULEDUPATETIME = "scheduledUpateTime";
const std::string ABILITYFORMINFO_UPDATEDURATION = "updateDuration";
const std::string ABILITYFORMINFO_SUPPORTDIMENSIONS = "supportDimensions";
const std::string ABILITYFORMINFO_DEFAULTDIMENSION = "defaultDimension";
const std::string MODULEABILITYINFO_NAME = "name";
const std::string MODULEABILITYINFO_LABEL = "label";
const std::string MODULEABILITYINFO_VISIBLE = "visible";
const std::string MODULEABILITYINFO_FORMS = "forms";
const std::string MODULEDISTROINFO_DELIVERYWITHINSTALL = "deliveryWithInstall";
const std::string MODULEDISTROINFO_INSTALLATIONFREE = "installationFree";
const std::string MODULEDISTROINFO_MODULETYPE = "moduleType";
const std::string MODULEDISTROINFO_MODULENAME = "moduleName";
const std::string MODULEDISTROINFO_MAINABILITY = "mainAbility";

const std::string MODULECONFIGINFO_APIVERSION = "apiVersion";
const std::string MODULECONFIGINFO_DEVICETYPE = "deviceType";
const std::string MODULECONFIGINFO_DISTRO = "distro";
const std::string MODULECONFIGINFO_ABILITIES = "abilities";

const std::string PACKAGESUMMARY_APP = "app";
const std::string PACKAGESUMMARY_MODULES = "modules";

const std::string BUNDLE_PACK_INFO_SUMMARY = "summary";
const std::string BUNDLE_PACK_INFO_PACKAGES = "packages";
}  // namespace

Version *Version::Unmarshalling(Parcel &parcel)
{
    Version *info = new (std::nothrow) Version();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

bool Version::ReadFromParcel(Parcel &parcel)
{
    name = Str16ToStr8(parcel.ReadString16());
    minCompatibleVersionCode = parcel.ReadInt32();
    code = parcel.ReadInt32();
    return true;
}

bool Version::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(name));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, minCompatibleVersionCode);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, code);
    return true;
}

ApiVersion *ApiVersion::Unmarshalling(Parcel &parcel)
{
    ApiVersion *info = new (std::nothrow) ApiVersion();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

bool ApiVersion::ReadFromParcel(Parcel &parcel)
{
    releaseType = Str16ToStr8(parcel.ReadString16());
    compatible = parcel.ReadInt32();
    target = parcel.ReadInt32();
    return true;
}

bool ApiVersion::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(releaseType));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, compatible);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, target);
    return true;
}

BundleConfigInfo *BundleConfigInfo::Unmarshalling(Parcel &parcel)
{
    BundleConfigInfo *info = new (std::nothrow) BundleConfigInfo();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

bool BundleConfigInfo::ReadFromParcel(Parcel &parcel)
{
    bundleName = Str16ToStr8(parcel.ReadString16());
    std::unique_ptr<Version> versionPointer(parcel.ReadParcelable<Version>());
    if (!versionPointer) {
        APP_LOGE("ReadParcelable<RequestPermissionUsedScene> failed");
        return false;
    }
    version = *versionPointer;
    return true;
}

bool BundleConfigInfo::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(bundleName));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &version);
    return true;
}

AbilityFormInfo *AbilityFormInfo::Unmarshalling(Parcel &parcel)
{
    AbilityFormInfo *info = new (std::nothrow) AbilityFormInfo();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

bool AbilityFormInfo::ReadFromParcel(Parcel &parcel)
{
    name = Str16ToStr8(parcel.ReadString16());
    type = Str16ToStr8(parcel.ReadString16());
    updateEnabled = parcel.ReadBool();
    scheduledUpdateTime = Str16ToStr8(parcel.ReadString16());
    updateDuration = parcel.ReadInt32();
    int32_t supportDimensionsSize = parcel.ReadInt32();
    APP_LOGW("read  AbilityFormInfo supportDimensionsSize is %{public}d", supportDimensionsSize);
    for (int32_t i = 0; i < supportDimensionsSize; i++) {
        supportDimensions.emplace_back(parcel.ReadInt32());
    }
    defaultDimension = parcel.ReadInt32();
    return true;
}

bool AbilityFormInfo::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(name));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(type));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Bool, parcel, updateEnabled);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(scheduledUpdateTime));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, updateDuration);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, supportDimensions.size());
    for (auto &supportDimension : supportDimensions) {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, supportDimension);
    }
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, defaultDimension);
    return true;
}

ModuleAbilityInfo *ModuleAbilityInfo::Unmarshalling(Parcel &parcel)
{
    ModuleAbilityInfo *info = new (std::nothrow) ModuleAbilityInfo();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

bool ModuleAbilityInfo::ReadFromParcel(Parcel &parcel)
{
    name = Str16ToStr8(parcel.ReadString16());
    label = Str16ToStr8(parcel.ReadString16());
    visible = parcel.ReadBool();
    int32_t formsSize = parcel.ReadInt32();
    APP_LOGW("read  AbilityFormInfo formsSize is %{public}d", formsSize);
    for (int32_t i = 0; i < formsSize; i++) {
        std::unique_ptr<AbilityFormInfo> form(parcel.ReadParcelable<AbilityFormInfo>());
        if (!form) {
            APP_LOGE("ReadParcelable<AbilityFormInfo> failed");
            return false;
        }
        forms.emplace_back(*form);
    }
    return true;
}

bool ModuleAbilityInfo::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(name));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(label));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Bool, parcel, visible);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, forms.size());
    for (auto &form : forms) {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &form);
    }
    return true;
}

ModuleDistroInfo *ModuleDistroInfo::Unmarshalling(Parcel &parcel)
{
    ModuleDistroInfo *info = new (std::nothrow) ModuleDistroInfo();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

bool ModuleDistroInfo::ReadFromParcel(Parcel &parcel)
{
    deliveryWithInstall = parcel.ReadBool();
    installationFree = parcel.ReadBool();
    moduleName = Str16ToStr8(parcel.ReadString16());
    moduleType = Str16ToStr8(parcel.ReadString16());
    mainAbility = Str16ToStr8(parcel.ReadString16());
    return true;
}

bool ModuleDistroInfo::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Bool, parcel, deliveryWithInstall);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Bool, parcel, installationFree);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(moduleName));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(moduleType));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(mainAbility));
    return true;
}

ModuleConfigInfo *ModuleConfigInfo::Unmarshalling(Parcel &parcel)
{
    ModuleConfigInfo *info = new (std::nothrow) ModuleConfigInfo();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

bool ModuleConfigInfo::ReadFromParcel(Parcel &parcel)
{
    std::unique_ptr<ApiVersion> apiPointer(parcel.ReadParcelable<ApiVersion>());
    if (!apiPointer) {
        APP_LOGE("ReadParcelable<ApiVersion> failed");
        return false;
    }
    apiVersion = *apiPointer;
    int32_t deviceTypeSize = parcel.ReadInt32();
    APP_LOGE("ModuleConfigInfo  deviceTypeSize is %{public}d ", deviceTypeSize);
    for (int32_t i = 0; i < deviceTypeSize; i++) {
        deviceType.emplace_back(Str16ToStr8(parcel.ReadString16()));
    }
    std::unique_ptr<ModuleDistroInfo> distroPoitor(parcel.ReadParcelable<ModuleDistroInfo>());
    if (!distroPoitor) {
        APP_LOGE("ReadParcelable<ModuleDistroInfo> failed");
        return false;
    }
    distro = *distroPoitor;
    int32_t abilitiesSize = parcel.ReadInt32();
    APP_LOGE("ModuleConfigInfo  abilitiesSize is %{public}d ", abilitiesSize);
    for (int32_t i = 0; i < abilitiesSize; i++) {
        std::unique_ptr<ModuleAbilityInfo> ability(parcel.ReadParcelable<ModuleAbilityInfo>());
        if (!ability) {
            APP_LOGE("ReadParcelable<ModuleInfo> failed");
            return false;
        }
        abilities.emplace_back(*ability);
    }
    return true;
}

bool ModuleConfigInfo::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &apiVersion);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, deviceType.size());
    for (auto &type : deviceType) {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(type));
    }
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &distro);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, abilities.size());
    for (auto &ability : abilities) {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &ability);
    }
    return true;
}

PackageSummary *PackageSummary::Unmarshalling(Parcel &parcel)
{
    PackageSummary *info = new (std::nothrow) PackageSummary();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

bool PackageSummary::ReadFromParcel(Parcel &parcel)
{
    std::unique_ptr<BundleConfigInfo> configInfo(parcel.ReadParcelable<BundleConfigInfo>());
    if (!configInfo) {
        APP_LOGE("ReadParcelable<BundleConfigInfo> failed");
        return false;
    }
    app = *configInfo;
    int32_t modulesSize = parcel.ReadInt32();
    APP_LOGE("read from PackageSummary modulesSize is %{public}d", modulesSize);
    for (int32_t i = 0; i < modulesSize; i++) {
        std::unique_ptr<ModuleConfigInfo> module(parcel.ReadParcelable<ModuleConfigInfo>());
        if (!module) {
            APP_LOGE("ReadParcelable<ModuleConfigInfo> failed");
            return false;
        }
        modules.emplace_back(*module);
    }
    return true;
}

bool PackageSummary::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &app);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, modules.size());
    for (auto &module : modules) {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &module);
    }
    return true;
}

PackageConfig *PackageConfig::Unmarshalling(Parcel &parcel)
{
    PackageConfig *info = new (std::nothrow) PackageConfig();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

bool PackageConfig::ReadFromParcel(Parcel &parcel)
{
    int32_t deviceTypeSize;
    READ_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, deviceTypeSize);
    for (int32_t i = 0; i < deviceTypeSize; i++) {
        deviceType.emplace_back(Str16ToStr8(parcel.ReadString16()));
    }
    name = Str16ToStr8(parcel.ReadString16());
    moduleType = Str16ToStr8(parcel.ReadString16());
    deliveryWithInstall = parcel.ReadBool();
    return true;
}

bool PackageConfig::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, deviceType.size());
    for (auto &type : deviceType) {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(type));
    }
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(name));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(moduleType));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Bool, parcel, deliveryWithInstall);
    return true;
}

bool BundlePackInfo::ReadFromParcel(Parcel &parcel)
{
    std::unique_ptr<PackageSummary> summaryPointer(parcel.ReadParcelable<PackageSummary>());
    if (!summaryPointer) {
        APP_LOGE("ReadParcelable<PackageSummary> failed");
        return false;
    }
    summary = *summaryPointer;
    int32_t packagesSize = parcel.ReadInt32();
    APP_LOGE("packagesSize size is %{public}d", packagesSize);
    for (int32_t i = 0; i < packagesSize; i++) {
        std::unique_ptr<PackageConfig> package(parcel.ReadParcelable<PackageConfig>());
        if (!package) {
            APP_LOGE("ReadParcelable<PackageConfig> failed");
            return false;
        }
        packages.emplace_back(*package);
    }
    return true;
}

bool BundlePackInfo::Marshalling(Parcel &parcel) const
{
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &summary);
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, packages.size());
    for (auto &package : packages) {
        WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Parcelable, parcel, &package);
    }
    return true;
}

BundlePackInfo *BundlePackInfo::Unmarshalling(Parcel &parcel)
{
    BundlePackInfo *info = new (std::nothrow) BundlePackInfo();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

void to_json(nlohmann::json &jsonObject, const Version &version)
{
    jsonObject = nlohmann::json{{VERSION_NAME, version.name},
        {VERSION_MINCOMPATIBLEVERSIONCODE, version.minCompatibleVersionCode}, {VERSION_CODE, version.code}};
}

void from_json(const nlohmann::json &jsonObject, Version &version)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, VERSION_NAME, version.name, JsonType::STRING, false,
        parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd, VERSION_MINCOMPATIBLEVERSIONCODE,
        version.minCompatibleVersionCode, JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd, VERSION_CODE, version.code, JsonType::NUMBER, false,
        parseResult, ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read Version from database error, error code : %{public}d", parseResult);
    }
}

void to_json(nlohmann::json &jsonObject, const ApiVersion &apiVersion)
{
    jsonObject = nlohmann::json{{APIVERSION_RELEASETYPE, apiVersion.releaseType},
        {APIVERSION_COMPATIBLE, apiVersion.compatible}, {APIVERSION_TARGET, apiVersion.target}};
}

void from_json(const nlohmann::json &jsonObject, ApiVersion &apiVersion)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, APIVERSION_RELEASETYPE, apiVersion.releaseType,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd, APIVERSION_COMPATIBLE, apiVersion.compatible,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd, APIVERSION_TARGET, apiVersion.target, JsonType::NUMBER, false,
        parseResult, ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read ApiVersion from database error, error code : %{public}d", parseResult);
    }
}

void to_json(nlohmann::json &jsonObject, const BundleConfigInfo &bundleConfigInfo)
{
    jsonObject = nlohmann::json{{BUNDLECONFIGINFO_BUNDLENAME, bundleConfigInfo.bundleName},
        {BUNDLECONFIGINFO_VERSION, bundleConfigInfo.version}};
}

void from_json(const nlohmann::json &jsonObject, BundleConfigInfo &bundleConfigInfo)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, BUNDLECONFIGINFO_BUNDLENAME, bundleConfigInfo.bundleName,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<Version>(jsonObject, jsonObjectEnd, BUNDLECONFIGINFO_VERSION, bundleConfigInfo.version,
        JsonType::OBJECT, false, parseResult, ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read BundleConfigInfo from database error, error code : %{public}d", parseResult);
    }
}

void to_json(nlohmann::json &jsonObject, const AbilityFormInfo &abilityFormInfo)
{
    jsonObject = nlohmann::json{{ABILITYFORMINFO_NAME, abilityFormInfo.name},
        {ABILITYFORMINFO_TYPE, abilityFormInfo.type}, {ABILITYFORMINFO_UPDATEENABLED, abilityFormInfo.updateEnabled},
        {ABILITYFORMINFO_SCHEDULEDUPATETIME, abilityFormInfo.scheduledUpdateTime},
        {ABILITYFORMINFO_UPDATEDURATION, abilityFormInfo.updateDuration},
        {ABILITYFORMINFO_SUPPORTDIMENSIONS, abilityFormInfo.supportDimensions},
        {ABILITYFORMINFO_DEFAULTDIMENSION, abilityFormInfo.defaultDimension}};
}

void from_json(const nlohmann::json &jsonObject, AbilityFormInfo &abilityFormInfo)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, ABILITYFORMINFO_NAME, abilityFormInfo.name,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, ABILITYFORMINFO_TYPE, abilityFormInfo.type,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject, jsonObjectEnd, ABILITYFORMINFO_SCHEDULEDUPATETIME,
        abilityFormInfo.scheduledUpdateTime, JsonType::BOOLEAN, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd, ABILITYFORMINFO_UPDATEDURATION,
        abilityFormInfo.updateDuration, JsonType::BOOLEAN, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::vector<int32_t>>(jsonObject, jsonObjectEnd, ABILITYFORMINFO_SUPPORTDIMENSIONS,
        abilityFormInfo.supportDimensions, JsonType::ARRAY, false, parseResult, ArrayType::NUMBER);
    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd, ABILITYFORMINFO_DEFAULTDIMENSION,
        abilityFormInfo.defaultDimension, JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read BundleConfigInfo from database error, error code : %{public}d", parseResult);
    }
}

void to_json(nlohmann::json &jsonObject, const ModuleAbilityInfo &moduleAbilityInfo)
{
    jsonObject = nlohmann::json{{MODULEABILITYINFO_NAME, moduleAbilityInfo.name},
        {MODULEABILITYINFO_LABEL, moduleAbilityInfo.label}, {MODULEABILITYINFO_VISIBLE, moduleAbilityInfo.visible},
        {MODULEABILITYINFO_FORMS, moduleAbilityInfo.forms}};
}

void from_json(const nlohmann::json &jsonObject, ModuleAbilityInfo &moduleAbilityInfo)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, MODULEABILITYINFO_NAME, moduleAbilityInfo.name,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, MODULEABILITYINFO_LABEL, moduleAbilityInfo.label,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject, jsonObjectEnd, MODULEABILITYINFO_VISIBLE, moduleAbilityInfo.visible,
        JsonType::BOOLEAN, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::vector<AbilityFormInfo>>(jsonObject, jsonObjectEnd, MODULEABILITYINFO_FORMS,
        moduleAbilityInfo.forms, JsonType::ARRAY, false, parseResult, ArrayType::OBJECT);
    if (parseResult != ERR_OK) {
        APP_LOGE("read ModuleAbilityInfo from database error, error code : %{public}d", parseResult);
    }
}

void to_json(nlohmann::json &jsonObject, const ModuleDistroInfo &moduleDistroInfo)
{
    jsonObject = nlohmann::json{{MODULEDISTROINFO_DELIVERYWITHINSTALL, moduleDistroInfo.deliveryWithInstall},
        {MODULEDISTROINFO_INSTALLATIONFREE, moduleDistroInfo.installationFree},
        {MODULEDISTROINFO_MODULENAME, moduleDistroInfo.moduleName},
        {MODULEDISTROINFO_MODULETYPE, moduleDistroInfo.moduleType},
        {MODULEDISTROINFO_MAINABILITY, moduleDistroInfo.mainAbility}};
}

void from_json(const nlohmann::json &jsonObject, ModuleDistroInfo &moduleDistroInfo)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<bool>(jsonObject, jsonObjectEnd, MODULEDISTROINFO_DELIVERYWITHINSTALL,
        moduleDistroInfo.deliveryWithInstall, JsonType::BOOLEAN, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject, jsonObjectEnd, MODULEDISTROINFO_INSTALLATIONFREE,
        moduleDistroInfo.installationFree, JsonType::BOOLEAN, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, MODULEABILITYINFO_VISIBLE, moduleDistroInfo.moduleName,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, MODULEDISTROINFO_MODULETYPE, moduleDistroInfo.moduleType,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, MODULEDISTROINFO_MAINABILITY,
        moduleDistroInfo.mainAbility, JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read ModuleDistroInfo from database error, error code : %{public}d", parseResult);
    }
}

void to_json(nlohmann::json &jsonObject, const ModuleConfigInfo &moduleConfigInfo)
{
    jsonObject = nlohmann::json{{MODULECONFIGINFO_APIVERSION, moduleConfigInfo.apiVersion},
        {MODULECONFIGINFO_DEVICETYPE, moduleConfigInfo.deviceType}, {MODULECONFIGINFO_DISTRO, moduleConfigInfo.distro},
        {MODULECONFIGINFO_ABILITIES, moduleConfigInfo.abilities}};
}

void from_json(const nlohmann::json &jsonObject, ModuleConfigInfo &moduleConfigInfo)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<ApiVersion>(jsonObject, jsonObjectEnd, MODULECONFIGINFO_APIVERSION, moduleConfigInfo.apiVersion,
        JsonType::OBJECT, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::vector<std::string>>(jsonObject, jsonObjectEnd, MODULECONFIGINFO_DEVICETYPE,
        moduleConfigInfo.deviceType, JsonType::ARRAY, false, parseResult, ArrayType::STRING);
    GetValueIfFindKey<ModuleDistroInfo>(jsonObject, jsonObjectEnd, MODULECONFIGINFO_DISTRO, moduleConfigInfo.distro,
        JsonType::OBJECT, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::vector<ModuleAbilityInfo>>(jsonObject, jsonObjectEnd, MODULECONFIGINFO_ABILITIES,
        moduleConfigInfo.abilities, JsonType::ARRAY, false, parseResult, ArrayType::OBJECT);
    if (parseResult != ERR_OK) {
        APP_LOGE("read ModuleConfigInfo from database error, error code : %{public}d", parseResult);
    }
}

void to_json(nlohmann::json &jsonObject, const PackageSummary &packageSummary)
{
    jsonObject =
        nlohmann::json{{PACKAGESUMMARY_APP, packageSummary.app}, {PACKAGESUMMARY_MODULES, packageSummary.modules}};
}

void from_json(const nlohmann::json &jsonObject, PackageSummary &packageSummary)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<BundleConfigInfo>(jsonObject, jsonObjectEnd, PACKAGESUMMARY_APP, packageSummary.app,
        JsonType::OBJECT, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::vector<ModuleConfigInfo>>(jsonObject, jsonObjectEnd, PACKAGESUMMARY_MODULES,
        packageSummary.modules, JsonType::ARRAY, false, parseResult, ArrayType::OBJECT);
    if (parseResult != ERR_OK) {
        APP_LOGE("read PackageSummary from database error, error code : %{public}d", parseResult);
    }
}

void to_json(nlohmann::json &jsonObject, const PackageConfig &packageConfig)
{
    jsonObject = nlohmann::json{{PACKAGECONFIG_NAME, packageConfig.name},
        {PACKAGECONFIG_DEVICETYPE, packageConfig.deviceType}, {PACKAGECONFIG_MODULETYPE, packageConfig.moduleType},
        {PACKAGECONFIG_DELIVERYWITHINSTALL, packageConfig.deliveryWithInstall}};
}

void from_json(const nlohmann::json &jsonObject, PackageConfig &packageConfig)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, PACKAGECONFIG_NAME, packageConfig.name, JsonType::OBJECT,
        false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::vector<std::string>>(jsonObject, jsonObjectEnd, PACKAGECONFIG_DEVICETYPE,
        packageConfig.deviceType, JsonType::ARRAY, false, parseResult, ArrayType::STRING);
    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd, PACKAGECONFIG_MODULETYPE, packageConfig.moduleType,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject, jsonObjectEnd, PACKAGECONFIG_DELIVERYWITHINSTALL,
        packageConfig.deliveryWithInstall, JsonType::BOOLEAN, false, parseResult, ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read PackageSummary from database error, error code : %{public}d", parseResult);
    }
}

void to_json(nlohmann::json &jsonObject, const BundlePackInfo &bundlePackInfo)
{
    jsonObject = nlohmann::json{
        {BUNDLE_PACK_INFO_SUMMARY, bundlePackInfo.summary}, {BUNDLE_PACK_INFO_PACKAGES, bundlePackInfo.packages}};
}

void from_json(const nlohmann::json &jsonObject, BundlePackInfo &bundlePackInfo)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<PackageSummary>(jsonObject, jsonObjectEnd, BUNDLE_PACK_INFO_SUMMARY, bundlePackInfo.summary,
        JsonType::OBJECT, false, parseResult, ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::vector<PackageConfig>>(jsonObject, jsonObjectEnd, BUNDLE_PACK_INFO_PACKAGES,
        bundlePackInfo.packages, JsonType::ARRAY, false, parseResult, ArrayType::OBJECT);
    if (parseResult != ERR_OK) {
        APP_LOGE("read BundleConfigInfo from database error, error code : %{public}d", parseResult);
    }
}
}  // namespace AppExecFwk
}  // namespace OHOS
