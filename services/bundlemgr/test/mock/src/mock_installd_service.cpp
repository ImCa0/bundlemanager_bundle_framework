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

#include "installd/installd_service.h"

#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
InstalldService::InstalldService()
{
    APP_LOGI("installd service instance is created");
}

InstalldService::~InstalldService()
{
    APP_LOGI("installd service instance is destroyed");
}

void InstalldService::OnStart()
{
    APP_LOGI("installd OnStart");
    isReady_ = true;
    APP_LOGI("installd service start successfully");
}

void InstalldService::OnStop()
{
    isReady_ = false;
    APP_LOGI("installd OnStop");
}

ErrCode InstalldService::CreateBundleDir(const std::string &bundleDir)
{
    return ERR_OK;
}

ErrCode InstalldService::ExtractModuleFiles(const std::string &srcModulePath, const std::string &targetPath,
    const std::string &targetSoPath, const std::string &cpuAbi)
{
    return ERR_OK;
}

ErrCode InstalldService::RenameModuleDir(const std::string &oldPath, const std::string &newPath)
{
    return ERR_OK;
}

ErrCode InstalldService::CreateBundleDataDir(const CreateDirParam &createDirParam)
{
    return ERR_OK;
}

ErrCode InstalldService::RemoveBundleDataDir(const std::string &bundleName, const int userid)
{
    return ERR_OK;
}

ErrCode InstalldService::RemoveModuleDataDir(const std::string &ModuleDir, const int userid)
{
    return ERR_OK;
}

ErrCode InstalldService::RemoveDir(const std::string &dir)
{
    return ERR_OK;
}

ErrCode InstalldService::CleanBundleDataDir(const std::string &dataDir)
{
    return ERR_OK;
}

std::string InstalldService::GetBundleDataDir(const std::string &el, const int userid) const
{
    return "";
}

ErrCode InstalldService::GetBundleStats(
    const std::string &bundleName, const int32_t userId, std::vector<int64_t> &bundleStats)
{
    return ERR_OK;
}

ErrCode InstalldService::SetDirApl(const std::string &dir, const std::string &bundleName, const std::string &apl,
    bool isPreInstallApp, bool debug)
{
    return ERR_OK;
}

ErrCode InstalldService::GetBundleCachePath(const std::string &dir, std::vector<std::string> &cachePath)
{
    return ERR_OK;
}

ErrCode InstalldService::ScanDir(
    const std::string &dir, ScanMode scanMode, ResultMode resultMode, std::vector<std::string> &paths)
{
    return ERR_OK;
}

ErrCode InstalldService::MoveFile(const std::string &oldPath, const std::string &newPath)
{
    return ERR_OK;
}

ErrCode InstalldService::CopyFile(const std::string &oldPath, const std::string &newPath,
    const std::string &signatureFilePath)
{
    return ERR_OK;
}

ErrCode InstalldService::Mkdir(
    const std::string &dir, const int32_t mode, const int32_t uid, const int32_t gid)
{
    return ERR_OK;
}

ErrCode InstalldService::GetFileStat(const std::string &file, FileStat &fileStat)
{
    return ERR_OK;
}

ErrCode InstalldService::ExtractDiffFiles(const std::string &filePath, const std::string &targetPath,
    const std::string &cpuAbi)
{
    return ERR_OK;
}

ErrCode InstalldService::ApplyDiffPatch(const std::string &oldSoPath, const std::string &diffFilePath,
    const std::string &newSoPath)
{
    return ERR_OK;
}

ErrCode InstalldService::IsExistDir(const std::string &dir, bool &isExist)
{
    return ERR_OK;
}

ErrCode InstalldService::IsExistFile(const std::string &path, bool &isExist)
{
    return ERR_OK;
}

ErrCode InstalldService::IsDirEmpty(const std::string &dir, bool &isDirEmpty)
{
    return ERR_OK;
}

ErrCode InstalldService::ObtainQuickFixFileDir(const std::string &dir, std::vector<std::string> &dirVec)
{
    return ERR_OK;
}

ErrCode InstalldService::CopyFiles(const std::string &sourceDir, const std::string &destinationDir)
{
    return ERR_OK;
}

ErrCode InstalldService::ExtractFiles(const ExtractParam &extractParam)
{
    return ERR_OK;
}

ErrCode InstalldService::ExecuteAOT(const AOTArgs &aotArgs)
{
    return ERR_OK;
}

ErrCode InstalldService::GetNativeLibraryFileNames(const std::string &filePath, const std::string &cpuAbi,
    std::vector<std::string> &fileNames)
{
    return ERR_OK;
}

ErrCode InstalldService::VerifyCodeSignature(const std::string &modulePath, const std::string &cpuAbi,
    const std::string &targetSoPath, const std::string &signatureFileDir)
{
    return ERR_OK;
}

ErrCode InstalldService::MoveFiles(const std::string &srcDir, const std::string &desDir)
{
    return ERR_OK;
}
}  // namespace AppExecFwk
}  // namespace OHOS
