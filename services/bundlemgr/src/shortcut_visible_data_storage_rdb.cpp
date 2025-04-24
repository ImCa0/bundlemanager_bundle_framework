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

#include "shortcut_visible_data_storage_rdb.h"

#include "app_log_wrapper.h"
#include "scope_guard.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string BUNDLE_NAME = "BUNDLE_NAME";
const std::string SHORTCUT_ID = "SHORTCUT_ID";
const std::string USER_ID = "USER_ID";
const std::string APP_INDEX = "APP_INDEX";
const std::string VISIBLE = "VISIBLE";
const std::string SHORTCUT_VISIBLE_RDB_TABLE_NAME = "shortcut_visible";
const std::string SHORTCUT_VISIBLE_TRUE = "TRUE";
const std::string SHORTCUT_VISIBLE_FALSE = "FAlSE";
const int32_t SHORTCUT_VISIBLE_INDEX = 5;
}
ShortcutVisibleDataStorageRdb::ShortcutVisibleDataStorageRdb()
{
    APP_LOGI("ShortcutVisibleDataStorageRdb instance is created");
    BmsRdbConfig bmsRdbConfig;
    bmsRdbConfig.dbName = ServiceConstants::BUNDLE_RDB_NAME;
    bmsRdbConfig.tableName = SHORTCUT_VISIBLE_RDB_TABLE_NAME;
    bmsRdbConfig.createTableSql = std::string(
        "CREATE TABLE IF NOT EXISTS "
        + SHORTCUT_VISIBLE_RDB_TABLE_NAME
        + "(ID INTEGER PRIMARY KEY AUTOINCREMENT, BUNDLE_NAME TEXT NOT NULL, "
        + "SHORTCUT_ID TEXT NOT NULL, USER_ID INTEGER, "
        + "APP_INDEX INTEGER, VISIBLE TEXT NOT NULL);");
    rdbDataManager_ = std::make_shared<RdbDataManager>(bmsRdbConfig);
    rdbDataManager_->CreateTable();
}

ShortcutVisibleDataStorageRdb::~ShortcutVisibleDataStorageRdb()
{
    APP_LOGI("ShortcutVisibleDataStorageRdb instance is destroyed");
}

bool ShortcutVisibleDataStorageRdb::IsShortcutVisibleInfoExist(
    const std::string &bundleName, const std::string &id, int32_t appIndex, int32_t userId)
{
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }
    NativeRdb::AbsRdbPredicates absRdbPredicates(SHORTCUT_VISIBLE_RDB_TABLE_NAME);
    absRdbPredicates.EqualTo(BUNDLE_NAME, bundleName);
    absRdbPredicates.EqualTo(SHORTCUT_ID, id);
    absRdbPredicates.EqualTo(APP_INDEX, appIndex);
    absRdbPredicates.EqualTo(USER_ID, userId);
    auto absSharedResultSet = rdbDataManager_->QueryData(absRdbPredicates);
    if (absSharedResultSet == nullptr) {
        APP_LOGE("absSharedResultSet is null.");
        return false;
    }
    if (absSharedResultSet->GoToFirstRow() == NativeRdb::E_OK) {
        return true;
    } else {
        APP_LOGE("absSharedResultSet GoToFirstRow is null.");
        return false;
    }
    return true;
}

bool ShortcutVisibleDataStorageRdb::UpdateShortcutIsVisible(
    const std::string &bundleName, const std::string &id, int32_t appIndex, int32_t userId, bool visible)
{
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager_ is null");
        return false;
    }
    NativeRdb::AbsRdbPredicates absRdbPredicates(SHORTCUT_VISIBLE_RDB_TABLE_NAME);
    absRdbPredicates.EqualTo(SHORTCUT_ID, id);
    absRdbPredicates.EqualTo(APP_INDEX, appIndex);
    absRdbPredicates.EqualTo(BUNDLE_NAME, bundleName);
    absRdbPredicates.EqualTo(USER_ID, userId);
    auto absSharedResultSet = rdbDataManager_->QueryData(absRdbPredicates);
    if (absSharedResultSet->GoToFirstRow() == NativeRdb::E_OK) {
        NativeRdb::ValuesBucket updateValues;
        updateValues.PutString(VISIBLE, BoolToString(visible));
        return rdbDataManager_->UpdateData(updateValues, absRdbPredicates);
    } else {
        APP_LOGE("GoToFirstRow failed, ret: %{public}d", absSharedResultSet->GoToFirstRow());
        return false;
    }
}

bool ShortcutVisibleDataStorageRdb::SaveStorageShortcutVisibleInfo(
    const std::string &bundleName, const std::string &id, int32_t appIndex, int32_t userId, bool visible)
{
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }
    NativeRdb::ValuesBucket valuesBucket;
    valuesBucket.PutString(BUNDLE_NAME, bundleName);
    valuesBucket.PutString(SHORTCUT_ID, id);
    valuesBucket.PutInt(USER_ID, userId);
    valuesBucket.PutInt(APP_INDEX, appIndex);
    valuesBucket.PutString(VISIBLE, BoolToString(visible));
    bool ret = rdbDataManager_->InsertData(valuesBucket);
    APP_LOGD("SaveStorageShortcutVisibleInfo %{public}d", ret);
    return ret;
}

bool ShortcutVisibleDataStorageRdb::DeleteShortcutVisibleInfo(
    const std::string &bundleName, int32_t userId, int32_t appIndex)
{
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return false;
    }
    NativeRdb::AbsRdbPredicates absRdbPredicates(SHORTCUT_VISIBLE_RDB_TABLE_NAME);
    absRdbPredicates.EqualTo(BUNDLE_NAME, bundleName);
    absRdbPredicates.EqualTo(USER_ID, userId);
    absRdbPredicates.EqualTo(APP_INDEX, appIndex);
    bool ret = rdbDataManager_->DeleteData(absRdbPredicates);
    APP_LOGD("DeleteShortcutVisibleInfo %{public}d", ret);
    return ret;
}

std::optional<bool> ShortcutVisibleDataStorageRdb::GetShortcutVisibleStatus(
    const std::string &bundleName, const std::string &shortcutId, int32_t userId, int32_t appIndex) const
{
    if (bundleName.empty() || shortcutId.empty()) {
        APP_LOGE("bundleName or shortcutId is empty");
        return std::nullopt;
    }
    if (rdbDataManager_ == nullptr) {
        APP_LOGE("rdbDataManager is null");
        return std::nullopt;
    }
    NativeRdb::AbsRdbPredicates absRdbPredicates(SHORTCUT_VISIBLE_RDB_TABLE_NAME);
    absRdbPredicates.EqualTo(BUNDLE_NAME, bundleName);
    absRdbPredicates.EqualTo(SHORTCUT_ID, shortcutId);
    absRdbPredicates.EqualTo(USER_ID, std::to_string(userId));
    absRdbPredicates.EqualTo(APP_INDEX, std::to_string(appIndex));
    auto absSharedResultSet = rdbDataManager_->QueryData(absRdbPredicates);
    if (absSharedResultSet == nullptr) {
        APP_LOGE("absSharedResultSet is null");
        return std::nullopt;
    }
    ScopeGuard stateGuard([absSharedResultSet] { absSharedResultSet->Close(); });
    auto ret = absSharedResultSet->GoToFirstRow();
    if (ret != NativeRdb::E_OK) {
        APP_LOGE("GoToFirstRow failed, ret: %{public}d", ret);
        return std::nullopt;;
    }
    std::string value;
    ret = absSharedResultSet->GetString(SHORTCUT_VISIBLE_INDEX, value);
    if (ret != NativeRdb::E_OK) {
        APP_LOGE("GetString shortcutInfo failed, ret: %{public}d", ret);
        return std::nullopt;
    }
    return std::make_optional(StringToBool(value));
}

bool ShortcutVisibleDataStorageRdb::StringToBool(const std::string &value) const
{
    if (value == SHORTCUT_VISIBLE_TRUE) {
        return true;
    } else if (value == SHORTCUT_VISIBLE_FALSE) {
        return false;
    } else {
        return false;
    }
}

std::string ShortcutVisibleDataStorageRdb::BoolToString(bool value) const
{
    return value ? SHORTCUT_VISIBLE_TRUE : SHORTCUT_VISIBLE_FALSE;
}
}
}