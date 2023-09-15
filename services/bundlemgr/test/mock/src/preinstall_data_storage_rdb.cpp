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

#include "preinstall_data_storage_rdb.h"

#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
static std::map<std::string, PreInstallBundleInfo> preInstalledBundleMap;
const std::string TEST_BUNDLE = "test.placeholder";
} // namespace

PreInstallDataStorageRdb::PreInstallDataStorageRdb()
{
    APP_LOGI("PreInstallDataStorageRdb instance is created");
    preInstalledBundleMap.emplace(TEST_BUNDLE, PreInstallBundleInfo());
}

PreInstallDataStorageRdb::~PreInstallDataStorageRdb()
{
    APP_LOGI("PreInstallDataStorageRdb instance is destroyed");
}

bool PreInstallDataStorageRdb::LoadAllPreInstallBundleInfos(
    std::vector<PreInstallBundleInfo> &preInstallBundleInfos)
{
    APP_LOGI("Load all prebundle data to vector");
    if (preInstalledBundleMap.empty()) {
        APP_LOGE("preInstalledBundleMap is empty");
        return false;
    }

    for (const auto &preInfo : preInstalledBundleMap) {
        preInstallBundleInfos.emplace_back(preInfo.second);
    }

    return !preInstallBundleInfos.empty();
}

void PreInstallDataStorageRdb::TransformStrToInfo(
    const std::map<std::string, std::string> &datas,
    std::vector<PreInstallBundleInfo> &preInstallBundleInfos)
{
    return;
}

void PreInstallDataStorageRdb::UpdateDataBase(
    std::map<std::string, PreInstallBundleInfo> &infos)
{
    APP_LOGD("Begin to update preInstall database");
    if (preInstalledBundleMap.empty()) {
        APP_LOGE("preInstalledBundleMap is empty");
        return;
    }

    for (const auto& item : infos) {
        SavePreInstallStorageBundleInfo(item.second);
    }
    APP_LOGD("Update preInstall database done");
}

bool PreInstallDataStorageRdb::SavePreInstallStorageBundleInfo(
    const PreInstallBundleInfo &preInstallBundleInfo)
{
    if (preInstalledBundleMap.empty()) {
        APP_LOGE("preInstalledBundleMap is empty");
        return false;
    }
    preInstalledBundleMap.erase(preInstallBundleInfo.GetBundleName());
    preInstalledBundleMap.emplace(preInstallBundleInfo.GetBundleName(), preInstallBundleInfo);
    return true;
}

bool PreInstallDataStorageRdb::DeletePreInstallStorageBundleInfo(
    const PreInstallBundleInfo &preInstallBundleInfo)
{
    if (preInstalledBundleMap.empty()) {
        APP_LOGE("preInstalledBundleMap is empty");
        return false;
    }

    preInstalledBundleMap.erase(preInstallBundleInfo.GetBundleName());
    return true;
}

bool PreInstallDataStorageRdb::LoadPreInstallBundleInfo(const std::string &bundleName,
    PreInstallBundleInfo &preInstallBundleInfo)
{
    if (preInstalledBundleMap.empty()) {
        APP_LOGE("preInstalledBundleMap is empty");
        return false;
    }
    if (preInstalledBundleMap.find(bundleName) == preInstalledBundleMap.end()) {
        return false;
    }
    preInstallBundleInfo = preInstalledBundleMap.at(bundleName);
    return true;
}
}  // namespace AppExecFwk
}  // namespace OHOS