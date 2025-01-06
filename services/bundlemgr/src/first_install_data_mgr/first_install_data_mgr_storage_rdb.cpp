/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "first_install_data_mgr_storage_rdb.h"

#include "app_log_wrapper.h"
#include "scope_guard.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const char* const FIRST_INSTALL_BUNDLE_TABLE_NAME = "first_install_bundle_info";
const char* const BUNDLENAME = "BUNDLENAME";
const char* const FIRST_INSTALL_BUNDLE_INFO = "FIRST_INSTALL_BUNDLE_INFO";
const int8_t KEY_INDEX = 0;
const int8_t BUNDLE_INFO_INDEX = 1;
}
FirstInstallDataMgrStorageRdb::FirstInstallDataMgrStorageRdb()
{
    APP_LOGI("created");
    BmsRdbConfig bmsRdbConfig;
    bmsRdbConfig.dbName = ServiceConstants::BUNDLE_RDB_NAME;
    bmsRdbConfig.tableName = FIRST_INSTALL_BUNDLE_TABLE_NAME;
    bmsRdbConfig.createTableSql = std::string(
        "CREATE TABLE IF NOT EXISTS "
        + std::string{ FIRST_INSTALL_BUNDLE_TABLE_NAME }
        + "(BUNDLENAME TEXT PRIMARY KEY NOT NULL, "
        + "FIRST_INSTALL_BUNDLE_INFO TEXT NOT NULL);");
    rdbDataManager_ = std::make_shared<RdbDataManager>(bmsRdbConfig);
    rdbDataManager_->CreateTable();
}

FirstInstallDataMgrStorageRdb::~FirstInstallDataMgrStorageRdb()
{
    APP_LOGI("~");
}

bool FirstInstallDataMgrStorageRdb::UpdateFirstInstallBundleInfo(const std::string &bundleName,
    const FirstInstallBundleInfo &firstInstallBundleInfo)
{
    APP_LOGI("update -n %{public}s", bundleName.c_str());
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }
    if (bundleName.empty()) {
        APP_LOGE("bundleName is empty");
        return false;
    }
    NativeRdb::ValuesBucket valuesBucket;
    valuesBucket.PutString(BUNDLENAME, bundleName);
    valuesBucket.PutString(FIRST_INSTALL_BUNDLE_INFO, firstInstallBundleInfo.ToString());

    return rdbDataManager_->InsertData(valuesBucket);
}

bool FirstInstallDataMgrStorageRdb::GetFirstInstallBundleInfos(
    std::map<std::string, FirstInstallBundleInfo> &firstInstallBundleInfos)
{
    APP_LOGI("Load all first installed data to map");
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }

    std::map<std::string, std::string> datas;
    if (!rdbDataManager_->QueryAllData(datas)) {
        APP_LOGE("QueryAllData failed");
        return false;
    }

    TransformStrToInfo(datas, firstInstallBundleInfos);
    return !firstInstallBundleInfos.empty();
}

void FirstInstallDataMgrStorageRdb::TransformStrToInfo(
    const std::map<std::string, std::string> &datas,
    std::map<std::string, FirstInstallBundleInfo> &firstInstallBundleInfos)
{
    APP_LOGI("TransformStrToInfo start");
    if (rdbDataManager_ == nullptr || datas.empty()) {
        APP_LOGE("data is null");
        return;
    }

    for (const auto &data : datas) {
        FirstInstallBundleInfo firstInstallBundleInfo;
        nlohmann::json jsonObject = nlohmann::json::parse(data.second, nullptr, false);
        if (jsonObject.is_discarded()) {
            APP_LOGE("Error key: %{public}s", data.first.c_str());
            rdbDataManager_->DeleteData(data.first);
            continue;
        }

        if (firstInstallBundleInfo.FromJson(jsonObject) != ERR_OK) {
            APP_LOGE("Error key: %{public}s", data.first.c_str());
            rdbDataManager_->DeleteData(data.first);
            continue;
        }

        firstInstallBundleInfos.emplace(data.first, firstInstallBundleInfo);
    }
}

bool FirstInstallDataMgrStorageRdb::GetFirstInstallBundleInfo(const std::string &bundleName,
    FirstInstallBundleInfo &firstInstallBundleInfo)
{
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }
    if (bundleName.empty()) {
        APP_LOGE("bundleName is empty");
        return false;
    }
    NativeRdb::AbsRdbPredicates absRdbPredicates(FIRST_INSTALL_BUNDLE_TABLE_NAME);
    absRdbPredicates.EqualTo(BUNDLENAME, bundleName);
    auto absSharedResultSet = rdbDataManager_->QueryData(absRdbPredicates);
    if (absSharedResultSet == nullptr) {
        return false;
    }
    ScopeGuard stateGuard([absSharedResultSet] { absSharedResultSet->Close(); });
    auto ret = absSharedResultSet->GoToFirstRow();
    if (ret != NativeRdb::E_OK) {
        APP_LOGD("GoToFirstRow failed, ret: %{public}d", ret);
        return false;
    }
    std::string value;
    ret = absSharedResultSet->GetString(BUNDLE_INFO_INDEX, value);
    if (ret != NativeRdb::E_OK) {
        APP_LOGE("GetString failed, ret: %{public}d", ret);
        return false;
    }
    nlohmann::json jsonObject = nlohmann::json::parse(value, nullptr, false);
    if (jsonObject.is_discarded()) {
        APP_LOGE("error key");
        return false;
    }
    firstInstallBundleInfo.FromJson(jsonObject);
    return true;
}

bool FirstInstallDataMgrStorageRdb::DeleteFirstInstallBundleInfo(const std::string &bundleName)
{
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }
    if (bundleName.empty()) {
        APP_LOGE("bundleName is empty");
        return false;
    }
    NativeRdb::AbsRdbPredicates absRdbPredicates(FIRST_INSTALL_BUNDLE_TABLE_NAME);
    absRdbPredicates.EqualTo(BUNDLENAME, bundleName);
    return rdbDataManager_->DeleteData(absRdbPredicates);
}
}  // namespace AppExecFwk
}  // namespace OHOS