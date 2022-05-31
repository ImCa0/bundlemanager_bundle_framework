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

#include "default_app_db.h"

#include <unistd.h>

#include "app_log_wrapper.h"
#include "bundle_exception_handler.h"
#include "kvstore_death_recipient_callback.h"

using namespace OHOS::DistributedKv;

namespace OHOS {
namespace AppExecFwk {
namespace {
const int32_t TRY_TIMES = 10;
const int32_t SLEEP_INTERVAL = 100 * 1000;  // 100ms
}

DefaultAppDb::DefaultAppDb()
{
    APP_LOGI("create DefaultAppDb.");
    OpenKvDb();
}

DefaultAppDb::~DefaultAppDb()
{
    APP_LOGI("destroy DefaultAppDb.");
    dataManager_.CloseKvStore(appId_, kvStorePtr_);
}

bool DefaultAppDb::OpenKvDb()
{
    APP_LOGI("begin to OpenKvDb.");
    Options options = {
        .createIfMissing = true,
        .encrypt = false,
        .autoSync = false,
        .kvStoreType = KvStoreType::SINGLE_VERSION
    };

    Status status = Status::ERROR;
    int32_t count = 1;
    while (count <= TRY_TIMES) {
        status = dataManager_.GetSingleKvStore(options, appId_, storeId_, kvStorePtr_);
        if (status == Status::SUCCESS && kvStorePtr_ != nullptr) {
            APP_LOGI("OpenKvDb success.");
            return true;
        }
        APP_LOGW("GetSingleKvStore failed, error: %{public}d, try times: %{public}d", status, count);
        usleep(SLEEP_INTERVAL);
        count++;
    }
    APP_LOGE("OpenKvDb failed, error: %{public}d", status);
    return false;
}

bool DefaultAppDb::GetDataFromDb(int32_t userId, std::map<std::string, Element>& infos)
{
    // APP_LOGI("begin to get data from db, userId : %{public}d.", userId);
    // if (kvStorePtr_ == nullptr && !OpenKvDb()) {
    //     APP_LOGE("OpenKvDb failed.");
    //     return false;
    // }

    // Key key(std::to_string(userId));
    // std::vector<Entry> entries;
    // Status status = kvStorePtr_->GetEntries(key, entries);
    // if (status != Status::SUCCESS) {
    //     APP_LOGE("get raw data from db failed, status: %{public}d", status);
    //     return false;
    // }
    // APP_LOGI("get raw data from db success.");

    // for (const auto& item : entries) {
    //     DefaultAppInfo defaultAppInfo;
    //     nlohmann::json jsonObject = nlohmann::json::parse(item.value.ToString(), nullptr, false);
    //     if (jsonObject.is_discarded() || defaultAppInfo.FromJson(jsonObject) != ERR_OK) {
    //         APP_LOGE("error key: %{private}s", item.key.ToString().c_str());
    //         kvStorePtr_->Delete(item.key);
    //         continue;
    //     }
    //     infos = defaultAppInfo.infos;
    // }

    return true;
}

bool DefaultAppDb::SaveDataToDb(int32_t userId, const std::map<std::string, Element>& infos)
{
    APP_LOGI("begin to SaveDataToDb, userId : %{public}d.", userId);
    if (kvStorePtr_ == nullptr && !OpenKvDb()) {
        APP_LOGE("OpenKvDb failed.");
        return false;
    }

    DefaultAppInfo defaultAppInfo;
    defaultAppInfo.infos = infos;
    //Value value(defaultAppInfo.ToJson());
    Value value("");
    Key key(std::to_string(userId));
    Status status = kvStorePtr_->Put(key, value);
    if (status != Status::SUCCESS) {
        APP_LOGE("put data to db failed, status: %{public}d", status);
        return false;
    }

    APP_LOGI("SaveDataToDb success.");
    return true;
}

bool DefaultAppDb::DeleteDataFromDb(int32_t userId)
{
    APP_LOGI("begin to DeleteDataFromDb, userId : %{public}d.", userId);
    if (kvStorePtr_ == nullptr && !OpenKvDb()) {
        APP_LOGE("OpenKvDb failed.");
        return false;
    }

    Key key(std::to_string(userId));
    Status status = kvStorePtr_->Delete(key);
    if (status != Status::SUCCESS) {
        APP_LOGE("DeleteDataFromDb failed, status: %{public}d", status);
        return false;
    }

    APP_LOGI("DeleteDataFromDb success.");
    return true;
}

bool DefaultAppDb::GetDefaultApplicationInfos(int32_t userId, std::map<std::string, Element>& infos)
{
    APP_LOGI("begin to GetDefaultApplicationInfos, userId : %{public}d.", userId);
    bool ret = GetDataFromDb(userId, infos);
    if (!ret) {
        APP_LOGE("get data from db failed");
        return false;
    }
    APP_LOGI("GetDefaultApplicationInfos success.");
    return true;
}

bool DefaultAppDb::GetDefaultApplicationInfo(int32_t userId, const std::string& type, Element& element)
{
    APP_LOGI("begin to GetDefaultApplicationInfo with type, userId : %{public}d, type : %{public}s.", userId, type.c_str());
    std::map<std::string, Element> infos;
    bool ret = GetDefaultApplicationInfos(userId, infos);
    if (!ret) {
        APP_LOGE("GetDefaultApplicationInfo failed");
        return false;
    }
    if (infos.find(type) == infos.end()) {
        APP_LOGI("no default app info set.");
        return false;
    }
    element = infos.find(type)->second;
    APP_LOGI("GetDefaultApplicationInfo with type success.");
    return true;
}

bool DefaultAppDb::SetDefaultApplicationInfos(int32_t userId, const std::map<std::string, Element>& infos)
{
    APP_LOGI("begin to SetDefaultApplicationInfos, userId : %{public}d.", userId);
    bool ret = SaveDataToDb(userId, infos);
    if (!ret) {
        APP_LOGE("SaveDataToDb failed.");
        return false;
    }

    APP_LOGI("SetDefaultApplicationInfos success.");
    return true;
}

bool DefaultAppDb::SetDefaultApplicationInfo(int32_t userId, const std::string& type, const Element& element)
{
    APP_LOGI("begin to SetDefaultApplicationInfo, userId : %{public}d, type : %{public}s.", userId, type.c_str());
    APP_LOGI("bundleName : %{public}s, moduleName : %{public}s, abilityName : %{public}s, extensionName : %{public}s",
        element.bundleName.c_str(), element.moduleName.c_str(), element.abilityName.c_str(), element.extensionName.c_str());
    std::map<std::string, Element> infos;
    bool ret = GetDefaultApplicationInfos(userId, infos);
    if (!ret) {
        APP_LOGE("get default applicationInfos failed.");
        return false;
    }

    if (infos.find(type) == infos.end()) {
        APP_LOGI("add default app info.");
        infos.emplace(type, element);
    } else {
        APP_LOGI("modify default app info.");
        infos[type] = element;
    }
    
    ret = SaveDataToDb(userId, infos);
    if (!ret) {
        APP_LOGE("SaveDataToDb failed.");
        return false;
    }

    APP_LOGI("SetDefaultApplicationInfo success.");
    return true;
}

bool DefaultAppDb::DeleteDefaultApplicationInfos(int32_t userId)
{
    APP_LOGI("begin to DeleteDefaultApplicationInfos, userId : %{public}d.", userId);
    bool ret = DeleteDataFromDb(userId);
    if (!ret) {
        APP_LOGE("DeleteDataFromDb failed.");
        return false;
    }

    APP_LOGI("DeleteDefaultApplicationInfos success.");
    return true;
}

bool DefaultAppDb::DeleteDefaultApplicationInfo(int32_t userId, const std::string& type)
{
    APP_LOGI("begin to delete default applicationInfo, userId : %{public}d, type : %{public}s.", userId, type.c_str());
    std::map<std::string, Element> infos;
    bool ret = GetDataFromDb(userId, infos);
    if (!ret) {
        APP_LOGE("get data from db failed.");
        return false;
    }

    if (infos.find(type) == infos.end()) {
        APP_LOGI("type doesn't exists.");
        return true;
    }

    infos.erase(type); // empty ?
    ret = SaveDataToDb(userId, infos);
    if (!ret) {
        APP_LOGE("SaveDataToDb failed.");
        return false;
    }

    APP_LOGI("delete default applicationInfo success.");
    return true;
}
}
}