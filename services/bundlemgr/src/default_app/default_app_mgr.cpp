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

#include "default_app_mgr.h"

#include "bundle_data_mgr.h"
#include "bundle_mgr_service.h"
#include "bundle_permission_mgr.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
    const std::string BROWSER = "BROWSER";
    const std::string IMAGE = "IMAGE";
    const std::string AUDIO = "AUDIO";
    const std::string VIDEO = "VIDEO";
    const std::string PERMISSION_GET_DEFAULT_APPLICATION = "ohos.permission.GET_DEFAULT_APPLICATION";
    const std::string PERMISSION_SET_DEFAULT_APPLICATION = "ohos.permission.SET_DEFAULT_APPLICATION";
}

DefaultAppMgr::DefaultAppMgr()
{
    APP_LOGI("create DefaultAppMgr.");
    InitSupportAppTypes();
}

DefaultAppMgr::~DefaultAppMgr()
{
    APP_LOGI("destroy DefaultAppMgr.");
}

bool DefaultAppMgr::IsDefaultApplication(int32_t userId, const std::string& type)
{
    APP_LOGI("begin to call IsDefaultApplication, userId : %{public}d, type : %{public}s", userId, type.c_str());
    bool ret = IsUserIdExist(userId);
    if (!ret) {
        APP_LOGE("userId doesn't exist.");
        return false;
    }

    std::shared_ptr<BundleDataMgr> dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (dataMgr == nullptr) {
        APP_LOGE("get BundleDataMgr failed.");
        return false;
    }

    // get bundle name via calling uid
    APP_LOGI("callingUid : %{public}d", IPCSkeleton::GetCallingUid());
    std::string callingBundleName;
    ret = dataMgr->GetBundleNameForUid(IPCSkeleton::GetCallingUid(), callingBundleName);
    if (!ret) {
        APP_LOGE("GetBundleNameForUid failed.");
        return false;
    }
    APP_LOGI("callingBundleName : %{public}s", callingBundleName.c_str());

    Element element;
    ret = defaultAppDb_->GetDefaultApplicationInfo(userId, type, element);
    if (!ret) {
        APP_LOGE("GetDefaultApplicationInfo failed.");
        return false;
    }
    return element.bundleName == callingBundleName;
}

bool DefaultAppMgr::GetDefaultApplication(int32_t userId, const std::string& type, BundleInfo& bundleInfo)
{
    APP_LOGI("begin to GetDefaultApplication, userId : %{public}d, type : %{public}s", userId, type.c_str());
    bool ret = IsUserIdExist(userId);
    if (!ret) {
        APP_LOGE("userId doesn't exist.");
        return false;
    }

    if (!IsAppType(type) && !IsFileType(type)) {
        APP_LOGE("invalid type, not app type or file type.");
        return false;
    }

    if (!BundlePermissionMgr::VerifyCallingPermission(PERMISSION_GET_DEFAULT_APPLICATION)) {
        APP_LOGE("verify permission ohos.permission.GET_DEFAULT_APPLICATION failed.");
        return false;
    }

    if (IsAppType(type)) {
        Element element;
        ret = defaultAppDb_->GetDefaultApplicationInfo(userId, type, element);
        if (!ret) {
            APP_LOGE("GetDefaultApplicationInfo failed.");
            return false;
        }
        ret = GetBundleInfo(userId, type, element, bundleInfo);
        if (!ret) {
            APP_LOGE("GetBundleInfo failed.");
            return false;
        }
        APP_LOGI("GetDefaultApplication success.");
        return true;
    }

    if (IsFileType(type)) {
        std::map<std::string, Element> infos;
        ret = defaultAppDb_->GetDefaultApplicationInfos(userId, infos);
        if (!ret) {
            APP_LOGE("get default app infos from db failed.");
            return false;
        }
        std::map<std::string, Element> defaultAppTypeInfos;
        std::map<std::string, Element> defaultFileTypeInfos;
        for (const auto& item : infos) {
            if (IsAppType(item.first)) {
                defaultAppTypeInfos.emplace(item);
            }
            if (IsFileType(item.first)) {
                defaultFileTypeInfos.emplace(item);
            }
        }
        // match default app type
        for (const auto& item : defaultAppTypeInfos) {
            if (GetBundleInfo(userId, type, item.second, bundleInfo)) {
                APP_LOGI("match default app type success.");
                return true;
            }
        }
        // match default file type
        for (const auto& item : defaultFileTypeInfos) {
            if (item.first == type && GetBundleInfo(userId, type, item.second, bundleInfo)) {
                APP_LOGI("match default file type success.");
                return true;
            }
        }
        APP_LOGE("GetDefaultApplication failed.");
        return false;
    }

    APP_LOGE("GetDefaultApplication failed.");
    return false;
}

bool DefaultAppMgr::SetDefaultApplication(int32_t userId, const std::string& type, const Element& element)
{
    APP_LOGI("begin to SetDefaultApplication, userId : %{public}d, type : %{public}s", userId, type.c_str());
    APP_LOGI("bundleName : %{public}s, moduleName : %{public}s, abilityName : %{public}s, extensionName : %{public}s",
        element.bundleName.c_str(), element.moduleName.c_str(), element.abilityName.c_str(), element.extensionName.c_str());
    bool ret = IsUserIdExist(userId);
    if (!ret) {
        APP_LOGE("userId doesn't exist.");
        return false;
    }

    if (!IsAppType(type) && !IsFileType(type)) {
        APP_LOGE("invalid type, not app type or file type.");
        return false;
    }

    if (!BundlePermissionMgr::VerifyCallingPermission(PERMISSION_SET_DEFAULT_APPLICATION)) {
        APP_LOGE("verify permission ohos.permission.SET_DEFAULT_APPLICATION failed.");
        return false;
    }

    // clear default app
    if (element.bundleName.empty() && element.moduleName.empty() && element.abilityName.empty() && element.extensionName.empty()) {
        APP_LOGI("clear default app.");
        ret = defaultAppDb_->DeleteDefaultApplicationInfo(userId, type);
        if (!ret) {
            APP_LOGE("DeleteDefaultApplicationInfo failed");
            return false;
        }
        APP_LOGI("SetDefaultApplication success.");
        return true;
    }

    BundleInfo bundleInfo;
    ret = GetBundleInfo(userId, type, element, bundleInfo);
    if (!ret) {
        APP_LOGE("GetBundleInfo failed.");
        return false;
    }

    ret = defaultAppDb_->SetDefaultApplicationInfo(userId, type, element);
    if (!ret) {
        APP_LOGE("SetDefaultApplicationInfo failed.");
        return false;
    }

    APP_LOGI("SetDefaultApplication success.");
    return true;
}

bool DefaultAppMgr::ResetDefaultApplication(int32_t userId, const std::string& type)
{
    APP_LOGI("begin to ResetDefaultApplication, userId : %{public}d, type : %{public}s", userId, type.c_str());
    bool ret = IsUserIdExist(userId);
    if (!ret) {
        APP_LOGE("userId doesn't exist.");
        return false;
    }

    if (!IsAppType(type)) {
        APP_LOGE("invalid type, not app type or file type.");
        return false;
    }

    if (!BundlePermissionMgr::VerifyCallingPermission(PERMISSION_SET_DEFAULT_APPLICATION)) {
        APP_LOGE("verify permission ohos.permission.SET_DEFAULT_APPLICATION failed.");
        return false;
    }

    Element element;
    ret = defaultAppDb_->GetDefaultApplicationInfo(-1, type, element);
    if (!ret) {
        APP_LOGE("GetDefaultApplicationInfo failed.");
        // load from config file.
        return false;
    }
    BundleInfo bundleInfo;
    ret = GetBundleInfo(userId, type, element, bundleInfo);
    if (!ret) {
        APP_LOGE("GetBundleInfo failed.");
        return false;
    }

    ret = defaultAppDb_->SetDefaultApplicationInfo(userId, type, element);
    if (!ret) {
        APP_LOGE("SetDefaultApplicationInfo failed.");
        return false;
    }

    APP_LOGI("ResetDefaultApplication success.");
    return true;
}

bool DefaultAppMgr::GetBundleInfo(int32_t userId, const std::string& type, const Element& element,
    BundleInfo& bundleInfo)
{
    APP_LOGI("begin to GetBundleInfo.");
    if (!IsElementValid(element)) {
        APP_LOGE("Element invalid.");
        return false;
    }

    std::shared_ptr<BundleDataMgr> dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (dataMgr == nullptr) {
        APP_LOGE("get BundleDataMgr failed.");
        return false;
    }
    AbilityInfo abilityInfo;
    ExtensionAbilityInfo extensionInfo;
    std::vector<Skill> skills;
    // verify if element exists
    bool ret = dataMgr->QueryInfoAndSkillsByElement(userId, element, abilityInfo, extensionInfo, skills);
    if (!ret) {
        APP_LOGE("QueryInfoAndSkillsByElement failed.");
        return false;
    }
    // match type and skills
    ret = IsMatch(type, skills);
    if (!ret) {
        APP_LOGE("type and skills not match.");
        return false;
    }

    ret = dataMgr->GetBundleInfo(element.bundleName, GET_BUNDLE_DEFAULT, bundleInfo, userId);
    if (!ret) {
        APP_LOGE("GetBundleInfo failed.");
        return false;
    }
    bool isAbility = !element.abilityName.empty();
    if (isAbility) {
        bundleInfo.abilityInfos.emplace_back(abilityInfo);
    } else {
        bundleInfo.extensionInfos.emplace_back(extensionInfo);
    }

    APP_LOGI("GetBundleInfo success.");
    return true;
}

bool DefaultAppMgr::IsMatch(const std::string& type, const std::vector<Skill>& skills)
{
    if (IsAppType(type)) {
        return MatchAppType(type, skills);
    }
    if (IsFileType(type)) {
        return MatchFileType(type, skills);
    }
    return false;
}

bool DefaultAppMgr::MatchAppType(const std::string& type, const std::vector<Skill>& skills)
{
    APP_LOGE("begin to match app type, type : %{public}s.", type.c_str());
    if (type == BROWSER) {
        return IsBrowserSkillsValid(skills);
    } else if (type == IMAGE) {
        return IsImageSkillsValid(skills);
    } else if (type == AUDIO) {
        return IsAudioSkillsValid(skills);
    } else if (type == VIDEO) {
        return IsVideoSkillsValid(skills);
    } else {
        return false;
    }
}

bool DefaultAppMgr::IsBrowserSkillsValid(const std::vector<Skill>& skills)
{
    for (const Skill& skill : skills) {
        auto item = std::find(skill.actions.cbegin(), skill.actions.cend(), "ohos.want.action.viewData");
        if (item == skill.actions.cend()) {
            continue;
        }
        item = std::find(skill.entities.cbegin(), skill.entities.cend(), "entity.system.browsable");
        if (item == skill.entities.cend()) {
            continue;
        }
        for (const SkillUri& skillUri : skill.uris) {
            if (skillUri.scheme == "http" || skillUri.scheme == "https") {
                APP_LOGI("browser skills is valid.");
                return true;
            }
        }
    }
    APP_LOGE("browser skills is invalid.");
    return false;
}

bool DefaultAppMgr::IsImageSkillsValid(const std::vector<Skill>& skills)
{
    for (const Skill& skill : skills) {
        auto item = std::find(skill.actions.cbegin(), skill.actions.cend(), "ohos.want.action.viewData");
        if (item == skill.actions.cend()) {
            continue;
        }
        for (const SkillUri& skillUri : skill.uris) {
            if (skill.MatchType("image/*", skillUri.type)) {
                APP_LOGI("image skills is valid.");
                return true;
            }
        }
    }
    APP_LOGE("image skills is invalid.");
    return false;
}

bool DefaultAppMgr::IsAudioSkillsValid(const std::vector<Skill>& skills)
{
    for (const Skill& skill : skills) {
        auto item = std::find(skill.actions.cbegin(), skill.actions.cend(), "ohos.want.action.viewData");
        if (item == skill.actions.cend()) {
            continue;
        }
        for (const SkillUri& skillUri : skill.uris) {
            if (skill.MatchType("audio/*", skillUri.type)) {
                APP_LOGI("audio skills is valid.");
                return true;
            }
        }
    }
    APP_LOGE("audio skills is invalid.");
    return false;
}

bool DefaultAppMgr::IsVideoSkillsValid(const std::vector<Skill>& skills)
{
    for (const Skill& skill : skills) {
        auto item = std::find(skill.actions.cbegin(), skill.actions.cend(), "ohos.want.action.viewData");
        if (item == skill.actions.cend()) {
            continue;
        }
        for (const SkillUri& skillUri : skill.uris) {
            if (skill.MatchType("video/*", skillUri.type)) {
                APP_LOGI("video skills is valid.");
                return true;
            }
        }
    }
    APP_LOGE("video skills is invalid.");
    return false;
}

bool DefaultAppMgr::MatchFileType(const std::string& type, const std::vector<Skill>& skills)
{
    APP_LOGE("begin to match file type, type : %{public}s.", type.c_str());
    for (const Skill& skill : skills) {
        for (const SkillUri& skillUri : skill.uris) {
            if (skill.MatchType(type, skillUri.type)) {
                APP_LOGE("match file type success.");
                return true;
            }
        }
    }
    APP_LOGE("match file type failed.");
    return false;
}

void DefaultAppMgr::InitSupportAppTypes()
{
    supportAppTypes.insert(BROWSER);
    supportAppTypes.insert(IMAGE);
    supportAppTypes.insert(AUDIO);
    supportAppTypes.insert(VIDEO);
}

bool DefaultAppMgr::IsAppType(const std::string& type)
{
    if (type.empty()) {
        return false;
    }
    return supportAppTypes.find(type) != supportAppTypes.end();
}

bool DefaultAppMgr::IsFileType(const std::string& type)
{
    // valid fileType format : type/subType
    if (type.empty() || type.find("*") != type.npos) {
        APP_LOGE("invalid file type.");
        return false;
    }
    std::vector<std::string> vector;
    SplitStr(type, "/", vector, false, false);
    if (vector.size() == 2 && !vector[0].empty() && !vector[1].empty()) {
        return true;
    }
    APP_LOGE("invalid file type.");
    return false;
}

bool DefaultAppMgr::IsUserIdExist(int32_t userId)
{
    std::shared_ptr<BundleDataMgr> dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (dataMgr == nullptr) {
        APP_LOGE("get BundleDataMgr failed.");
        return false;
    }
    return dataMgr->HasUserId(userId);
}

bool DefaultAppMgr::IsElementValid(const Element& element)
{
    const std::string& bundleName = element.bundleName;
    const std::string& moduleName = element.moduleName;
    const std::string& abilityName = element.abilityName;
    const std::string& extensionName = element.extensionName;
    if (bundleName.empty()) {
        APP_LOGE("bundleName empty, Element invalid.");
        return false;
    }
    if (moduleName.empty()) {
        APP_LOGE("moduleName empty, Element invalid.");
        return false;
    }
    if (abilityName.empty() && extensionName.empty()) {
        APP_LOGE("abilityName and extensionName both empty, Element invalid.");
        return false;
    }
    if (!abilityName.empty() && !extensionName.empty()) {
        APP_LOGE("abilityName and extensionName both non-empty, Element invalid.");
        return false;
    }
    return true;
}
}
}