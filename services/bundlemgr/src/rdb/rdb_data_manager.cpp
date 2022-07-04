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

#include "rdb_data_manager.h"

#include "app_log_wrapper.h"
#include "bundle_util.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string BMS_KEY = "KEY";
const std::string BMS_VALUE = "VALUE";
const int32_t BMS_KEY_INDEX = 0;
const int32_t BMS_VALUE_INDEX = 1;
}

RdbDataManager::RdbDataManager(const BmsRdbConfig &bmsRdbConfig)
    : bmsRdbConfig_(bmsRdbConfig)
{
    bool init = Init();
    if (init) {
        APP_LOGI("init success");
    } else {
        APP_LOGI("init faile");
    }
}

RdbDataManager::~RdbDataManager() {}

bool RdbDataManager::Init()
{
    if (rdbStore_ == nullptr) {
        APP_LOGI("Create rdbStore");
        NativeRdb::RdbStoreConfig rdbStoreConfig(
            bmsRdbConfig_.dbPath + bmsRdbConfig_.dbName,
            NativeRdb::StorageMode::MODE_DISK,
            false,
            std::vector<uint8_t>(),
            "DELETE",
            "MODE_OFF");

        int32_t errCode = NativeRdb::E_OK;
        BmsRdbOpenCallback bmsRdbOpenCallback(bmsRdbConfig_);
        rdbStore_ = NativeRdb::RdbHelper::GetRdbStore(
            rdbStoreConfig,
            Constants::BUNDLE_RDB_VERSION,
            bmsRdbOpenCallback,
            errCode);
    }

    return rdbStore_ != nullptr;
}

bool RdbDataManager::InsertData(const std::string &key, const std::string &value)
{
    APP_LOGI("InsertData start");
    std::lock_guard<std::mutex> lock(rdbMutex_);
    if (!Init()) {
        APP_LOGE("Init failed");
        return false;
    }

    int64_t rowId = -1;
    NativeRdb::ValuesBucket valuesBucket;
    valuesBucket.PutString(BMS_KEY, key);
    valuesBucket.PutString(BMS_VALUE, value);
    auto ret = rdbStore_->InsertWithConflictResolution(
        rowId, bmsRdbConfig_.tableName, valuesBucket, NativeRdb::ConflictResolution::ON_CONFLICT_REPLACE);
    return ret == NativeRdb::E_OK;
}

bool RdbDataManager::UpdateData(const std::string &key, const std::string &value)
{
    APP_LOGI("UpdateData start");
    std::lock_guard<std::mutex> lock(rdbMutex_);
    if (!Init()) {
        APP_LOGE("Init failed");
        return false;
    }

    int32_t rowId = -1;
    NativeRdb::AbsRdbPredicates absRdbPredicates(bmsRdbConfig_.tableName);
    absRdbPredicates.EqualTo(BMS_KEY, key);
    NativeRdb::ValuesBucket valuesBucket;
    valuesBucket.PutString(BMS_KEY, key);
    valuesBucket.PutString(BMS_VALUE, value);
    auto ret = rdbStore_->Update(rowId, valuesBucket, absRdbPredicates);
    return ret == NativeRdb::E_OK;
}

bool RdbDataManager::DeleteData(const std::string &key)
{
    APP_LOGI("DeleteData start");
    std::lock_guard<std::mutex> lock(rdbMutex_);
    if (!Init()) {
        APP_LOGE("Init failed");
        return false;
    }

    int32_t rowId = -1;
    NativeRdb::AbsRdbPredicates absRdbPredicates(bmsRdbConfig_.tableName);
    absRdbPredicates.EqualTo(BMS_KEY, key);
    auto ret = rdbStore_->Delete(rowId, absRdbPredicates);
    return ret == NativeRdb::E_OK;
}

bool RdbDataManager::QueryData(const std::string &key, std::string &value)
{
    APP_LOGI("QueryData start");
    std::lock_guard<std::mutex> lock(rdbMutex_);
    if (!Init()) {
        APP_LOGE("Init failed");
        return false;
    }

    NativeRdb::AbsRdbPredicates absRdbPredicates(bmsRdbConfig_.tableName);
    absRdbPredicates.EqualTo(BMS_KEY, key);
    auto absSharedResultSet = rdbStore_->Query(absRdbPredicates, std::vector<std::string>());
    if (absSharedResultSet == nullptr || !absSharedResultSet->HasBlock()) {
        APP_LOGE("absSharedResultSet failed");
        return false;
    }

    if (absSharedResultSet->GetString(BMS_VALUE_INDEX, value) != NativeRdb::E_OK) {
        APP_LOGE("QueryData failed");
        return false;
    }

    APP_LOGE("QueryData ----dujingcheng------------%{public}s------------", value.c_str());
    return true;
}

bool RdbDataManager::QueryAllData(std::map<std::string, std::string> &datas)
{
    APP_LOGI("QueryAllData start");
    std::lock_guard<std::mutex> lock(rdbMutex_);
    if (!Init()) {
        APP_LOGE("Init failed");
        return false;
    }

    NativeRdb::AbsRdbPredicates absRdbPredicates(bmsRdbConfig_.tableName);
    auto absSharedResultSet = rdbStore_->Query(absRdbPredicates, std::vector<std::string>());
    if (absSharedResultSet == nullptr) {
        APP_LOGE("Init failed");
        return false;
    }

    if (absSharedResultSet->GoToFirstRow() != NativeRdb::E_OK) {
        APP_LOGE("GoToFirstRow failed");
        return false;
    }

    bool isAtLastRow = false;
    do {
        std::string key;
        if (absSharedResultSet->GetString(BMS_KEY_INDEX, key) != NativeRdb::E_OK) {
            APP_LOGE("GetString key failed");
            return false;
        }

        std::string value;
        if (absSharedResultSet->GetString(BMS_VALUE_INDEX, value) != NativeRdb::E_OK) {
            APP_LOGE("GetString value failed");
            return false;
        }

        datas.emplace(key, value);
        if (absSharedResultSet->GoToNextRow() != NativeRdb::E_OK) {
            APP_LOGE("GoToNextRow failed");
            return false;
        }
    } while (absSharedResultSet->IsAtLastRow(isAtLastRow) == NativeRdb::E_OK && !isAtLastRow);
    APP_LOGI("datas size    %{public}d ", static_cast<int32_t>(datas.size()));
    return true;
}
}  // namespace AppExecFwk
}  // namespace OHOS
