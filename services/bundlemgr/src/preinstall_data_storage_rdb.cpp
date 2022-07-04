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

#include "preinstall_data_storage_rdb.h"

#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
PreInstallDataStorageRdb::PreInstallDataStorageRdb()
{
    APP_LOGI("instance:%{private}p is created", this);
    BmsRdbConfig bmsRdbConfig;
    bmsRdbConfig.dbName = Constants::BUNDLE_RDB_NAME;
    bmsRdbConfig.tableName = Constants::PRE_BUNDLE_RDB_TABLE_NAME;
    rdbDataManager_ = std::make_shared<RdbDataManager>(bmsRdbConfig);
}

PreInstallDataStorageRdb::~PreInstallDataStorageRdb()
{
    APP_LOGI("instance:%{private}p is destroyed", this);
}

bool PreInstallDataStorageRdb::LoadAllPreInstallBundleInfos(
    std::vector<PreInstallBundleInfo> &preInstallBundleInfos)
{
    APP_LOGI("load all prebundle data to vector");
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager_ is null");
        return false;
    }

    std::map<std::string, std::string> datas;
    if (!rdbDataManager_->QueryAllData(datas)) {
        APP_LOGE("QueryAllData failed");
        return false;
    }

    TransformStrToInfo(datas, preInstallBundleInfos);
    return true;
}

void PreInstallDataStorageRdb::TransformStrToInfo(
    const std::map<std::string, std::string> &datas,
    std::vector<PreInstallBundleInfo> &preInstallBundleInfos)
{
    APP_LOGI("TransformStrToInfo start");
    if (rdbDataManager_ == nullptr || datas.empty()) {
        APP_LOGE("data is null");
        return;
    }

    for (const auto &data : datas) {
        PreInstallBundleInfo preInstallBundleInfo;
        nlohmann::json jsonObject = nlohmann::json::parse(data.second, nullptr, false);
        if (jsonObject.is_discarded()) {
            APP_LOGE("error key: %{plublic}s", data.first.c_str());
            rdbDataManager_->DeleteData(data.first);
            continue;
        }

        if (preInstallBundleInfo.FromJson(jsonObject) != ERR_OK) {
            APP_LOGE("error key: %{plublic}s", data.first.c_str());
            rdbDataManager_->DeleteData(data.first);
            continue;
        }

        preInstallBundleInfos.emplace_back(preInstallBundleInfo);
    }

    APP_LOGI("TransformStrToInfo end   %{public}d ", static_cast<int32_t>(preInstallBundleInfos.size()));
}

bool PreInstallDataStorageRdb::SavePreInstallStorageBundleInfo(
    const PreInstallBundleInfo &preInstallBundleInfo)
{
    APP_LOGI("save bundle data");
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager_ is null");
        return false;
    }

    bool ret = rdbDataManager_->InsertData(
        preInstallBundleInfo.GetBundleName(), preInstallBundleInfo.ToString());
    APP_LOGI("SaveStorageBundleInfo %{public}d", ret);
    return ret;
}

bool PreInstallDataStorageRdb::DeletePreInstallStorageBundleInfo(
    const PreInstallBundleInfo &preInstallBundleInfo)
{
    APP_LOGI("save bundle data");
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager_ is null");
        return false;
    }

    bool ret = rdbDataManager_->DeleteData(preInstallBundleInfo.GetBundleName());
    APP_LOGI("SaveStorageBundleInfo %{public}d", ret);
    return ret;
}
}  // namespace AppExecFwk
}  // namespace OHOS