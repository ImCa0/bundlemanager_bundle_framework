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

#include "bms_param.h"

#include "app_log_wrapper.h"
#include "bundle_constants.h"
#include "bundle_util.h"
#include "installd_client.h"
#include "json_serializer.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
bool BmsParam::Init()
{
    APP_LOGI("BmsParam init start");
    auto paramFilePath = Constants::BUNDLE_MANAGER_SERVICE_PATH
        +  Constants::PATH_SEPARATOR + Constants::BMS_PARAM_FILE;
    if (BundleUtil::IsExistFile(paramFilePath)) {
        APP_LOGI("ParamFile exist");
        return true;
    }

    APP_LOGI("Param file not exist, and create it");
    auto file = fopen(paramFilePath, "at++");
    if (file == nullptr) {
        APP_LOGE("Create file failed");
        return false;
    }

    auto ret = fclose(file);
    if (ret != 0) {
        APP_LOGE("Ret: %{public}d", ret);
        return false;
    }

    return true;
}

bool BmsParam::GetParam(const std::string &key, std::string &value)
{
    APP_LOGD("GetParam key(%{public}s)", key.c_str());
    if (key.empty()) {
        APP_LOGE("GetParam failed due to key invalid.");
        return false;
    }

    std::lock_guard<std::mutex> lock(paramMutex_);
    auto paramFilePath = Constants::BUNDLE_MANAGER_SERVICE_PATH
        +  Constants::PATH_SEPARATOR + Constants::BMS_PARAM_FILE;
    std::fstream f(paramFilePath);
    if (!f.is_open()) {
        APP_LOGE("Failed to open param file");
        return false;
    }

    i.seekg(0, std::ios::end);
    int len = static_cast<int>(i.tellg());
    if (len == 0) {
        i.close();
        APP_LOGE("File(%{public}s) is empty", paramFilePath.c_str());
        return true;
    }

    f.seekg(0, std::ios::beg);
    nlohmann::json jsonFile;
    f >> jsonFile;
    if (jsonFile.is_discarded()) {
        f.close();
        APP_LOGE("Get failed due to data is discarded");
        return false;
    }

    if (jsonFile.find(key) == jsonFile.end()) {
        APP_LOGD("GetParam failed due to key(%{public}s) not exist", key.c_str());
        f.close();
        return false;
    } 

    value = jsonFile[key];
    f.close();
    return true;
}

bool BmsParam::SaveParam(const std::string &key, const std::string &value)
{
    APP_LOGI("SaveParam key(%{public}s) value%{public}s)", key.c_str(), value.c_str());
    if (key.empty()) {
        APP_LOGE("SaveParam failed due to key invalid.");
        return false;
    }

    std::lock_guard<std::mutex> lock(paramMutex_);
    auto paramFilePath = Constants::BUNDLE_MANAGER_SERVICE_PATH
        +  Constants::PATH_SEPARATOR + Constants::BMS_PARAM_FILE;
    std::fstream f(paramFilePath);
    if (!f.is_open()) {
        APP_LOGE("Failed to open param file");
        return false;
    }

    f.seekg(0, std::ios::end);
    int len = static_cast<int>(f.tellg());
    if (len == 0) {
        nlohmann::json appRoot;
        appRoot[key] = value;
        f << std::setw(Constants::DUMP_INDENT) << appRoot << std::endl;
    } else {
        f.seekg(0, std::ios::beg);
        nlohmann::json jsonFile;
        f >> jsonFile;
        jsonFile[key] = value;
        f.seekp(0, std::ios::beg);
        f << std::setw(Constants::DUMP_INDENT) << jsonFile << std::endl;
    }

    f.close();
    return true;
}

bool BmsParam::DeleteParam(const std::string &key)
{
    APP_LOGD("DeleteParam key(%{public}s)", key.c_str());
    if (key.empty()) {
        APP_LOGE("DeleteParam failed due to key invalid.");
        return false;
    }

    std::lock_guard<std::mutex> lock(paramMutex_);
    bool isEmpty = false;
    auto paramFilePath = Constants::BUNDLE_MANAGER_SERVICE_PATH
        +  Constants::PATH_SEPARATOR + Constants::BMS_PARAM_FILE;
    std::ifstream i(paramFilePath);
    nlohmann::json jParse;
    if (!i.is_open()) {
        APP_LOGE("Failed to open param file");
        return false;
    }

    i.seekg(0, std::ios::end);
    int len = static_cast<int>(i.tellg());
    if (len == 0) {
        i.close();
        APP_LOGE("File(%{public}s) is empty", paramFilePath.c_str());
        return true;
    }

    i.seekg(0, std::ios::beg);
    i >> jParse;
    if (jParse.find(key) == jParse.end()) {
        i.close();
        APP_LOGD("Not find key = %{public}s", key.c_str());
        return true;
    }

    jParse.erase(key);
    isEmpty = (jParse.size() == 0) ? true : false;
    i.close();
    std::ofstream o(paramFilePath);
    if (!o.is_open()) {
        APP_LOGE("Failed to open param file");
        return false;
    }

    if (!isEmpty) {
        o << std::setw(Constants::DUMP_INDENT) << jParse;
    }

    o.close();
    return true;
}
}  // namespace AppExecFwk
}  // namespace OHOS