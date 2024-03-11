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

#include "dynamic_icon_manager_host_impl.h"

#include <fcntl.h>
#include <unistd.h>

#include "app_log_wrapper.h"
#include "appexecfwk_errors.h"
#include "bundle_mgr_service.h"
#include "bundle_parser.h"
#include "bundle_permission_mgr.h"
#include "bundle_resource_manager.h"
#include "bundle_resource_parser.h"
#include "bundle_util.h"
#include "installd_client.h"
#include "ipc_skeleton.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
bool IsFileNameValid(const std::string &fileName)
{
    if (fileName.find("..") != std::string::npos
        || fileName.find("/") != std::string::npos
        || fileName.find("\\") != std::string::npos
        || fileName.find("%") != std::string::npos) {
        return false;
    }
    return true;
}

bool IsValidPath(const std::string &path)
{
    if (path.find("..") != std::string::npos) {
        return false;
    }
    return true;
}

bool IsValidKey(const std::string &key)
{
    if (key.find(" ") != std::string::npos) {
        return false;
    }
    return true;
}

void ConvertToResourceInfo(
    const std::vector<LauncherAbilityResourceInfo> &launcherAbilityResourceInfos,
    const std::string &icon, std::vector<ResourceInfo> &resourceInfos)
{
    for (const auto &launcherAbilityResourceInfo : launcherAbilityResourceInfos) {
        ResourceInfo resourceInfo;
        resourceInfo.bundleName_ = launcherAbilityResourceInfo.bundleName;
        resourceInfo.abilityName_ = launcherAbilityResourceInfo.abilityName;
        resourceInfo.moduleName_ = launcherAbilityResourceInfo.moduleName;
        resourceInfo.label_ = launcherAbilityResourceInfo.label;
        resourceInfo.icon_ = icon;
        resourceInfos.emplace_back(resourceInfo);
    }
}
}
DynamicIconManagerHostImpl::DynamicIconManagerHostImpl()
{
    APP_LOGI("create DynamicIconManagerHostImpl.");
}

DynamicIconManagerHostImpl::~DynamicIconManagerHostImpl()
{
    APP_LOGI("destroy DynamicIconManagerHostImpl.");
}

ErrCode DynamicIconManagerHostImpl::EnableDynamicIcon(const std::string &bundleName,
    const std::string &dynamicIconKey, const std::string &filePath)
{
    ErrCode ret = BeforeEnableDynamicIcon(bundleName, dynamicIconKey, filePath);
    CHECK_RESULT(ret, "BeforeEnableDynamicIcon failed %{public}d");
    ret = InnerEnableDynamicIcon(bundleName, dynamicIconKey, filePath);
    CHECK_RESULT(ret, "InnerEnableDynamicIcon failed %{public}d");
    return ERR_OK;
}

ErrCode DynamicIconManagerHostImpl::BeforeEnableDynamicIcon(const std::string &bundleName,
    const std::string &dynamicIconKey, const std::string &filePath)
{
    if (bundleName.empty() || dynamicIconKey.empty() || filePath.empty()) {
        APP_LOGE("param is empty.");
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_PARAM_ERROR;
    }
    if (!BundlePermissionMgr::VerifyCallingPermissionForAll(Constants::PERMISSION_ACCESS_DYNAMIC_ICON)) {
        APP_LOGE("verify permission failed");
        return ERR_APPEXECFWK_PERMISSION_DENIED;
    }
    if (!IsValidKey(dynamicIconKey)) {
        APP_LOGE("CheckFile dynamicIconKey(%{public}s) failed", dynamicIconKey.c_str());
        return false;
    }
    if (!CheckFileParam(filePath)) {
        APP_LOGE("CheckFile failed.");
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_PARAM_ERROR;
    }
    return ERR_OK;
}

bool DynamicIconManagerHostImpl::CheckFileParam(const std::string &filePath)
{
    if (!IsValidPath(filePath)) {
        APP_LOGE("CheckFile filePath(%{public}s) failed due to invalid path", filePath.c_str());
        return false;
    }
    if (!BundleUtil::CheckFileType(filePath, Constants::DYNAMIC_ICON_FILE_SUFFIX)) {
        APP_LOGE("CheckFile filePath(%{public}s) failed due to suffix error.", filePath.c_str());
        return false;
    }
    if (!BundleUtil::StartWith(filePath, Constants::HAP_COPY_PATH)) {
        APP_LOGE("CheckFile filePath(%{public}s) failed due to prefix error.", filePath.c_str());
        return false;
    }
    return true;
}

ErrCode DynamicIconManagerHostImpl::InnerEnableDynamicIcon(const std::string &bundleName,
    const std::string &dynamicIconKey, const std::string &filePath)
{
    InnerBundleInfo info;
    if (!GetInnerBundleInfo(bundleName, info)) {
        APP_LOGE("GetInnerBundleInfo failed %{public}s.", bundleName.c_str());
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_BUNDLE_NOT_EXIST;
    }

    DynamicIconInfo oldDynamicIconInfo = info.GetDynamicIconInfo();
    if (!oldDynamicIconInfo.dynamicIconKey.empty()) {
        APP_LOGI("Has old dynamicIconKey %{public}s.", bundleName.c_str());
    }

    // Copy files before parsing to prevent changes after parsing
    DynamicIconInfo newDynamicIconInfo;
    newDynamicIconInfo.dynamicIconKey = dynamicIconKey;
    ErrCode ret = CopyToTempDir(
        bundleName, dynamicIconKey, filePath, newDynamicIconInfo.filePath);
    CHECK_RESULT(ret, "CopyToTempDir failed %{public}d");

    if (!ParseDynamicIconFile(newDynamicIconInfo.filePath, newDynamicIconInfo)) {
        APP_LOGE("parse dynamic icon failed, error: %{public}s",
            newDynamicIconInfo.filePath.c_str());
        Rollback(newDynamicIconInfo.filePath);
        return ERR_BUNDLE_MANAGER_ENABLE_DYNAMIC_ICON_PARSE_FAILED;
    }

    if (!ProcessBundleResource(bundleName, newDynamicIconInfo)) {
        APP_LOGE("Process resource failed");
        Rollback(newDynamicIconInfo.filePath);
        return ERR_BUNDLE_MANAGER_ENABLE_DYNAMIC_ICON_PARSE_FAILED;
    }

    SaveDynamicIcon(bundleName, oldDynamicIconInfo, newDynamicIconInfo);
    SendBroadcast(bundleName, true);
    return ERR_OK;
}

void DynamicIconManagerHostImpl::SendBroadcast(
    const std::string &bundleName, bool isEnableDynamicIcon)
{
    std::shared_ptr<BundleCommonEventMgr> commonEventMgr = std::make_shared<BundleCommonEventMgr>();
    commonEventMgr->NotifyDynamicIconEvent(bundleName, isEnableDynamicIcon);
}

bool DynamicIconManagerHostImpl::ProcessBundleResource(
    const std::string &bundleName, const DynamicIconInfo &dynamicIconInfo)
{
    auto manager = DelayedSingleton<BundleResourceManager>::GetInstance();
    if (manager == nullptr) {
        APP_LOGE("manager is nullptr, bundleName: %{public}s", bundleName.c_str());
        return false;
    }

    std::vector<LauncherAbilityResourceInfo> launcherAbilityResourceInfos;
    if (!manager->GetLauncherAbilityResourceInfo(bundleName,
        static_cast<uint32_t>(ResourceFlag::GET_RESOURCE_INFO_ALL), launcherAbilityResourceInfos)) {
        APP_LOGW("GetLauncherAbilityResourceInfo failed, bundleName:%{public}s", bundleName.c_str());
    }

    BundleResourceParser bundleResourceParser;
    std::string icon;
    if (!bundleResourceParser.ParseIconResourceByPath(
        dynamicIconInfo.filePath, dynamicIconInfo.iconId, icon)) {
        APP_LOGW("ParseIconResourceByPath failed, bundleName:%{public}s", bundleName.c_str());
        return false;
    }
    if (icon.empty()) {
        APP_LOGE("icon is empty, bundleName:%{public}s", bundleName.c_str());
        return false;
    }

    std::vector<ResourceInfo> resourceInfos;
    ConvertToResourceInfo(launcherAbilityResourceInfos, icon, resourceInfos);
    if (resourceInfos.empty()) {
        APP_LOGI("%{public}s does not have default icon, build new resourceInfo", bundleName.c_str());
        ResourceInfo resourceInfo;
        resourceInfo.bundleName_ = bundleName;
        resourceInfo.icon_ = icon;
        resourceInfos.emplace_back(resourceInfo);
    }
    if (!manager->SaveResourceInfos(resourceInfos)) {
        APP_LOGE("SaveResourceInfosfailed, bundleName:%{public}s", bundleName.c_str());
        return false;
    }
    return true;
}

bool DynamicIconManagerHostImpl::SaveDynamicIcon(const std::string &bundleName,
    const DynamicIconInfo &oldDynamicIconInfo, DynamicIconInfo &dynamicIconInfo)
{
    std::string destinationFile;
    destinationFile.append(Constants::BUNDLE_CODE_DIR).append(Constants::PATH_SEPARATOR)
        .append(bundleName).append(Constants::PATH_SEPARATOR)
        .append(Constants::DYNAMIC_ICON_FILE_PATH).append(Constants::PATH_SEPARATOR)
        .append(dynamicIconInfo.dynamicIconKey).append(Constants::DYNAMIC_ICON_FILE_SUFFIX);
    ErrCode ret = InstalldClient::GetInstance()->MoveFile(dynamicIconInfo.filePath, destinationFile);
    if (ret != ERR_OK) {
        APP_LOGW("MoveFile file %{public}s failed %{public}d", destinationFile.c_str(), ret);
        return false;
    }

    dynamicIconInfo.filePath = destinationFile;
    UpateDynamicIconInfo(bundleName, dynamicIconInfo);
    if (oldDynamicIconInfo.dynamicIconKey != dynamicIconInfo.dynamicIconKey) {
        ErrCode result = InstalldClient::GetInstance()->RemoveDir(oldDynamicIconInfo.filePath);
        if (result != ERR_OK) {
            APP_LOGE("Remove failed %{public}s.", oldDynamicIconInfo.filePath.c_str());
        }
    }
    return true;
}

bool DynamicIconManagerHostImpl::ParseDynamicIconFile(
    const std::string &filePath, DynamicIconInfo &dynamicIconInfo)
{
    BundleParser bundleParser;
    ErrCode result = bundleParser.ParseIconId(filePath, dynamicIconInfo.iconId);
    if (result != ERR_OK) {
        APP_LOGE("parse bundle info %{public}s failed, error: %{public}d",
            filePath.c_str(), result);
        return result;
    }

    return ERR_OK;
}

bool DynamicIconManagerHostImpl::GetInnerBundleInfo(
    const std::string &bundleName, InnerBundleInfo &info)
{
    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (dataMgr == nullptr) {
        APP_LOGE("Get dataMgr shared_ptr nullptr");
        return false;
    }
    return dataMgr->FetchInnerBundleInfo(bundleName, info);
}

void DynamicIconManagerHostImpl::Rollback(const std::string &path)
{
    std::string targetPath;
    auto result = InstalldClient::GetInstance()->MoveFile(path, targetPath);
    if (result != ERR_OK) {
        APP_LOGE("move file to real path failed %{public}d", result);
    }
}

bool DynamicIconManagerHostImpl::CopyToTempDir(
    const std::string &bundleName, const std::string &dynamicIconKey,
    const std::string &filePath, std::string &destinationFile)
{
    std::string fileDir;
    fileDir.append(Constants::BUNDLE_CODE_DIR).append(Constants::PATH_SEPARATOR)
        .append(bundleName).append(Constants::PATH_SEPARATOR)
        .append(Constants::DYNAMIC_ICON_FILE_PATH).append(Constants::PATH_SEPARATOR);
    ErrCode ret = MkdirIfNotExist(fileDir);
    if (ret != ERR_OK) {
        APP_LOGE("mkdir fileDir %{public}s failed %{public}d", fileDir.c_str(), ret);
        return ret;
    }
    destinationFile.append(fileDir).append(dynamicIconKey).append(Constants::TMP_SUFFIX)
        .append(Constants::DYNAMIC_ICON_FILE_SUFFIX);
    ret = InstalldClient::GetInstance()->MoveFile(filePath, destinationFile);
    if (ret != ERR_OK) {
        APP_LOGE("MoveFile file %{public}s failed %{public}d", fileDir.c_str(), ret);
        return ret;
    }
    return ERR_OK;
}

ErrCode DynamicIconManagerHostImpl::MkdirIfNotExist(const std::string &dir)
{
    bool isDirExist = false;
    ErrCode result = InstalldClient::GetInstance()->IsExistDir(dir, isDirExist);
    if (result != ERR_OK) {
        APP_LOGE("Check if dir exist failed %{public}d", result);
        return result;
    }
    if (!isDirExist) {
        result = InstalldClient::GetInstance()->CreateBundleDir(dir);
        if (result != ERR_OK) {
            APP_LOGE("Create dir failed %{public}d", result);
            return result;
        }
    }
    return result;
}

bool DynamicIconManagerHostImpl::UpateDynamicIconInfo(
    const std::string &bundleName, const DynamicIconInfo &dynamicIconInfo)
{
    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (dataMgr == nullptr) {
        APP_LOGE("Get dataMgr shared_ptr nullptr");
        return false;
    }
    return dataMgr->UpateDynamicIconInfo(bundleName, dynamicIconInfo);
}

ErrCode DynamicIconManagerHostImpl::DisableDynamicIcon(const std::string &bundleName)
{
    if (bundleName.empty()) {
        APP_LOGE("fail to DisableDynamicIcon due to param is empty.");
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_PARAM_ERROR;
    }
    if (!BundlePermissionMgr::VerifyCallingPermissionForAll(Constants::PERMISSION_ACCESS_DYNAMIC_ICON)) {
        APP_LOGE("verify permission failed");
        return ERR_APPEXECFWK_PERMISSION_DENIED;
    }
    InnerBundleInfo info;
    if (!GetInnerBundleInfo(bundleName, info)) {
        APP_LOGE("GetInnerBundleInfo failed %{public}s.", bundleName.c_str());
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_BUNDLE_NOT_EXIST;
    }

    DynamicIconInfo dynamicIconInfo = info.GetDynamicIconInfo();
    if (dynamicIconInfo.dynamicIconKey.empty()) {
        APP_LOGE("dynamicIconKey is not exist %{public}s.", bundleName.c_str());
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_NOT_EXIST;
    }

    ErrCode result = InstalldClient::GetInstance()->RemoveDir(dynamicIconInfo.filePath);
    if (result != ERR_OK) {
       APP_LOGW("Remove failed %{public}s.", dynamicIconInfo.filePath.c_str());
    }

    auto manager = DelayedSingleton<BundleResourceManager>::GetInstance();
    if (manager != nullptr) {
        manager->DeleteResourceInfo(bundleName);
    }

    DynamicIconInfo emptyDynamicIcon;
    UpateDynamicIconInfo(bundleName, emptyDynamicIcon);
    SendBroadcast(bundleName, false);
    return ERR_OK;
}

ErrCode DynamicIconManagerHostImpl::GetDynamicIcon(
    const std::string &bundleName, std::string &dynamicIconKey)
{
    if (bundleName.empty()) {
        APP_LOGE("fail to GetDynamicIcon due to param is empty.");
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_PARAM_ERROR;
    }
    if (!BundlePermissionMgr::VerifyCallingPermissionForAll(Constants::PERMISSION_ACCESS_DYNAMIC_ICON)) {
        APP_LOGE("verify permission failed");
        return ERR_APPEXECFWK_PERMISSION_DENIED;
    }

    InnerBundleInfo info;
    if (!GetInnerBundleInfo(bundleName, info)) {
        APP_LOGE("GetInnerBundleInfo failed %{public}s.", bundleName.c_str());
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_BUNDLE_NOT_EXIST;
    }

    DynamicIconInfo dynamicIconInfo = info.GetDynamicIconInfo();
    if (dynamicIconInfo.dynamicIconKey.empty()) {
        APP_LOGE("dynamicIconKey is not exist %{public}s.", bundleName.c_str());
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_NOT_EXIST;
    }

    dynamicIconKey = dynamicIconInfo.dynamicIconKey;
    return ERR_OK;
}

ErrCode DynamicIconManagerHostImpl::CreateFd(const std::string &fileName, int32_t &fd, std::string &path)
{
    if (fileName.empty()) {
        APP_LOGE("fail to CreateFd due to param is empty.");
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_PARAM_ERROR;
    }
    if (!BundlePermissionMgr::VerifyCallingPermissionForAll(Constants::PERMISSION_ACCESS_DYNAMIC_ICON)) {
        APP_LOGE("verify permission failed");
        return ERR_APPEXECFWK_PERMISSION_DENIED;
    }
    if (!BundleUtil::CheckFileType(fileName, Constants::DYNAMIC_ICON_FILE_SUFFIX)) {
        APP_LOGE("not hsp file.");
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_PARAM_ERROR;
    }
    if (!IsFileNameValid(fileName)) {
        APP_LOGE("invalid fileName");
        return ERR_BUNDLE_MANAGER_DYNAMIC_ICON_PARAM_ERROR;
    }
    std::string tmpDir = BundleUtil::CreateInstallTempDir(++id_, DirType::DYNAMIC_ICON_FILE_DIR);
    if (tmpDir.empty()) {
        APP_LOGE("create tmp dir failed.");
        return ERR_BUNDLE_MANAGER_ENABLE_DYNAMIC_ICON_CREATE_TARGET_DIR_FAILED;
    }
    path = tmpDir + fileName;
    if ((fd = BundleUtil::CreateFileDescriptor(path, 0)) < 0) {
        APP_LOGE("create file descriptor failed.");
        BundleUtil::DeleteDir(tmpDir);
        return ERR_BUNDLE_MANAGER_ENABLE_DYNAMIC_ICON_CREATE_FD_FAILED;
    }
    return ERR_OK;
}
} // AppExecFwk
} // namespace OHOS
