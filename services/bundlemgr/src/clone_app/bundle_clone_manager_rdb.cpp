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

#include "bundle_clone_manager_rdb.h"

#include "app_log_wrapper.h"
#include "appexecfwk_errors.h"
#include "json_serializer.h"

namespace OHOS {
namespace AppExecFwk {
CloneManagerRdb::CloneManagerRdb()
{
    APP_LOGI("create CloneManagerRdb.");
    BmsRdbConfig bmsRdbConfig;
    bmsRdbConfig.dbName = Constants::BUNDLE_RDB_NAME;
    bmsRdbConfig.tableName = Constants::CLONE_RDB_TABLE_NAME;
    rdbDataManager_ = std::make_shared<RdbDataManager>(bmsRdbConfig);
    rdbDataManager_->CreateTable();

    BmsRdbConfig bmsRdbConfig2;
    bmsRdbConfig2.dbName = Constants::BUNDLE_RDB_NAME;
    bmsRdbConfig2.tableName = "clone2"; //
    // CREATE TABLE IF NOT EXISTS clone2 (BUNDLE_NAME TEXT NOT NULL, USER_ID INTEGER NOT NULL, APP_INDEX INTEGER NOT NULL, VALUE TEXT);
    bmsRdbConfig2.createTableSql = std::string(
        "CREATE TABLE IF NOT EXISTS "
        + bmsRdbConfig2.tableName 
        + "(BUNDLE_NAME TEXT NOT NULL, "
        + "USER_ID INTEGER NOT NULL, " 
        + "APP_INDEX INTEGER NOT NULL, "
        + "VALUE TEXT);");
    rdbDataManager2_ = std::make_shared<RdbDataManager>(bmsRdbConfig2);
    rdbDataManager2_->CreateTable();
}

CloneManagerRdb::~CloneManagerRdb()
{
    APP_LOGI("destroy CloneManagerRdb.");
}

bool CloneManagerRdb::QueryAllCloneInnerBundleInfo(
    std::unordered_map<std::string, InnerBundleInfo> &innerBundleInfos)
{
    APP_LOGI("begin to QueryAllCloneInnerBundleInfo");
    bool ret = GetAllDataFromDb(innerBundleInfos);
    if (!ret) {
        APP_LOGE("GetAllDataFromDb failed.");
        return false;
    }
    return true;
}

bool CloneManagerRdb::QueryCloneInnerBundleInfo(const std::string &bundleName, InnerBundleInfo &innerBundleInfos)
{
    APP_LOGI("begin to QueryCloneInnerBundleInfo");
    bool ret = GetDataFromDb(bundleName, innerBundleInfos);
    if (!ret) {
        APP_LOGE("GetDataFromDb failed.");
        return false;
    }
    return true;
}

bool CloneManagerRdb::SaveCloneInnerBundleInfo(const std::string &bundleName,
    const InnerBundleInfo &innerBundleInfos)
{
    APP_LOGI("begin to SaveCloneInnerBundleInfo");
    bool ret = SaveDataToDb(bundleName, innerBundleInfos);
    if (!ret) {
        APP_LOGE("SaveDataToDb failed.");
        return false;
    }
    return true;
}

bool CloneManagerRdb::SaveCloneInnerBundleInfo2(const std::string &bundleName, const int32_t userId, const int32_t appIndex, const InnerBundleInfo &innerBundleInfos) {
    if (rdbDataManager2_ == nullptr) {
        APP_LOGE("rdbDataManager2_ is null");
        return false;
    }

    NativeRdb::ValuesBucket valuesBucket;
    valuesBucket.PutString("BUNDLE_NAME", bundleName);
    valuesBucket.PutInt("USER_ID", userId);
    valuesBucket.PutInt("APP_INDEX", appIndex);
    valuesBucket.PutString("VALUE", innerBundleInfos.ToString());
    bool ret = rdbDataManager_->InsertData(valuesBucket);
    if (!ret) {
        // LOG_E(BMSTag::APP_CONTROL, "SetDisposedStatus callingName:%{public}s appId:%{public}s failed.",
        //     callingName.c_str(), appId.c_str());
        return ERR_BUNDLE_MANAGER_APP_CONTROL_INTERNAL_ERROR;
    }
    return rdbDataManager2_->InsertData(valuesBucket);
}

bool CloneManagerRdb::DeleteCloneInnerBundleInfo(const std::string &bundleName)
{
    APP_LOGI("begin to DeleteCloneInnerBundleInfo");
    bool ret = DeleteDataFromDb(bundleName);
    if (!ret) {
        APP_LOGE("DeleteDataFromDb failed.");
        return false;
    }
    return true;
}

bool CloneManagerRdb::GetAllDataFromDb(std::unordered_map<std::string, InnerBundleInfo> &innerBundleInfos)
{
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }

    std::map<std::string, std::string> values;
    bool result = rdbDataManager_->QueryAllData(values);
    if (!result) {
        APP_LOGE("QueryAllData failed");
        return false;
    }
    for (auto iter = values.begin(); iter != values.end(); ++iter) {
        nlohmann::json jsonObject = nlohmann::json::parse(iter->second, nullptr, false);
        InnerBundleInfo innerBundleInfo;
        if (jsonObject.is_discarded() || (innerBundleInfo.FromJson(jsonObject) != ERR_OK)) {
            APP_LOGE("error key : %{public}s", iter->first.c_str());
            rdbDataManager_->DeleteData(iter->first);
            continue;
        }
        if (innerBundleInfos.find(iter->first) == innerBundleInfos.end()) {
            innerBundleInfos.emplace(iter->first, innerBundleInfo);
        } else {
            innerBundleInfos.at(iter->first) = innerBundleInfo;
        }
    }
    return true;
}

bool CloneManagerRdb::GetDataFromDb(const std::string &bundleName, InnerBundleInfo &innerBundleInfo)
{
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }

    std::string value;
    bool result = rdbDataManager_->QueryData(bundleName, value);
    if (!result) {
        APP_LOGE("QueryData failed by bundleName %{public}s", bundleName.c_str());
        return false;
    }

    nlohmann::json jsonObject = nlohmann::json::parse(value, nullptr, false);
    if (jsonObject.is_discarded() || (innerBundleInfo.FromJson(jsonObject) != ERR_OK)) {
        APP_LOGE("error key : %{public}s", bundleName.c_str());
        rdbDataManager_->DeleteData(bundleName);
        return false;
    }
    return true;
}

bool CloneManagerRdb::SaveDataToDb(const std::string &bundleName, const InnerBundleInfo &innerBundleInfo)
{
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }

    return rdbDataManager_->InsertData(bundleName, innerBundleInfo.ToString());
}

bool CloneManagerRdb::DeleteDataFromDb(const std::string &bundleName)
{
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }

    return rdbDataManager_->DeleteData(bundleName);
}
} // namespace AppExecFwk
} // namespace OHOS
