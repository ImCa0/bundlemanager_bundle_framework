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

#include "data_storage.h"

#include <cstdlib>
#include <fstream>
#include <iomanip>

#include "app_log_wrapper.h"
#include "bundle_constants.h"
#include "bundle_profile.h"

namespace OHOS {
namespace AppExecFwk {
template <typename T> DataStorage<T>::DataStorage(
    const std::string& dbPath) : dbPath_(dbPath)
{
    auto file = fopen(dbPath_.c_str(), "r");
    if (file == nullptr) {
        file = fopen(dbPath_.c_str(), "at+");
    }

    if (file) {
        auto ret = fclose(file);
        if (ret != 0) {
            APP_LOGD("ret: %{public}d", ret);
        }
    }
}

template <typename T> bool DataStorage<T>::LoadAllData(
    std::map<std::string, std::map<std::string, T>> &values)
{
    APP_LOGD("load all installed bundle data to map");
    std::fstream i(dbPath_);
    nlohmann::json jParse;
    if (!i.is_open()) {
        APP_LOGE("failed to open bundle database file");
        // if file not exist, should create file here
        std::ofstream o(dbPath_);
        o.close();
        return false;
    }

    APP_LOGD("open bundle database file success");
    i.seekg(0, std::ios::end);
    int len = static_cast<int>(i.tellg());
    if (len > 0) {
        i.seekg(0, std::ios::beg);
        jParse = nlohmann::json::parse(i, nullptr, false);
        if (jParse.is_discarded()) {
            APP_LOGE("bad bundle database file");
            return false;
        }

        for (auto &app : jParse.items()) {
            std::map<std::string, T> deviceMap;
            for (auto &device : app.value().items()) {
                T info;
                if (!info.FromJson(device.value())) {
                    deviceMap.try_emplace(device.key(), info);
                }
            }
            values.try_emplace(app.key(), deviceMap);
        }
    }
    i.close();
    return true;
}

template <typename T> bool DataStorage<T>::SaveData(
    const std::string &deviceId, const std::string &appName, const T &value)
{
    APP_LOGD("save data");
    std::lock_guard<std::mutex> lock(dBMutex_);
    std::fstream f(dbPath_);
    bool isExist = f.good();
    if (!isExist) {
        APP_LOGE("db file not exist");
        f.close();
        return false;
    }

    nlohmann::json innerInfo;
    value.ToJson(innerInfo);
    f.seekg(0, std::ios::end);
    int len = static_cast<int>(f.tellg());
    if (len == 0) {
        nlohmann::json appRoot;
        nlohmann::json app;
        app[deviceId] = innerInfo;
        appRoot[appName] = app;
        f << std::setw(Constants::DUMP_INDENT) << appRoot << std::endl;
        f.close();
        return true;
    } 

    f.seekg(0, std::ios::beg);
    nlohmann::json jsonFile;
    f >> jsonFile;
    if (jsonFile.find(appName) == jsonFile.end()) {
        nlohmann::json app;
        app[deviceId] = innerInfo;
        jsonFile[appName] = app;
        f.seekp(0, std::ios::beg);
        f << std::setw(Constants::DUMP_INDENT) << jsonFile << std::endl;
        f.close();
        return true;
    }

    auto it = jsonFile[appName].find(deviceId);
    if (it != jsonFile[appName].end()) {
        // appName and device id is exist
        APP_LOGD("appName = %{public}s is exist", appName.c_str());
        jsonFile[appName].erase(it);
    }

    jsonFile[appName][deviceId] = innerInfo;
    f.seekp(0, std::ios::beg);
    f << std::setw(Constants::DUMP_INDENT) << jsonFile << std::endl;
    f.close();
    return true;
}

template <typename T> bool DataStorage<T>::DeleteData(
    const std::string &deviceId, const std::string &appName)
{
    APP_LOGD("delete data");
    std::lock_guard<std::mutex> lock(dBMutex_);
    bool isEmpty = false;
    std::ifstream i(dbPath_);
    nlohmann::json jParse;
    if (!i.is_open()) {
        APP_LOGE("failed to open database file");
        return false;
    }

    i.seekg(0, std::ios::end);
    int len = static_cast<int>(i.tellg());
    if (len == 0) {
        APP_LOGE("database file is empty");
        i.close();
        return false;
    }

    i.seekg(0, std::ios::beg);
    i >> jParse;
    if (jParse.find(appName) == jParse.end()) {
        APP_LOGE("not find appName = %{public}s", appName.c_str());
        i.close();
        return false;
    }

    auto it = jParse[appName].find(deviceId);
    if (it == jParse[appName].end()) {
        APP_LOGE("not find deviceId = %{public}s in appName = %{public}s ",
            deviceId.c_str(), appName.c_str());
        i.close();
        return false;
    }

    jParse[appName].erase(it);
    if (jParse[appName].size() == 0) {
        jParse.erase(appName);
        if (jParse.size() == 0) {
            isEmpty = true;
        }
    }

    i.close();
    if (isEmpty) {
        std::ofstream o(dbPath_);
        if (!o.is_open()) {
            APP_LOGE("failed to open bundle database file");
            return false;
        }

        o << std::setw(Constants::DUMP_INDENT) << jParse;
        o.close();
    }

    return true;
}
}  // namespace AppExecFwk
}  // namespace OHOS
