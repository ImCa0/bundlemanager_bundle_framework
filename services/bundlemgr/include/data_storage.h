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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_DATA_STORAGE_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_DATA_STORAGE_H

#include <map>
#include <mutex>

#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
template <typename T>
class DataStorage {
public:
    DataStorage(const std::string& dbPath);
    ~DataStorage() = default;
    /**
     * @brief Load all data from db.
     * @param values Indicates the map to save all value.
     * @return Returns true if the data is successfully loaded; returns false otherwise.
     */
    bool LoadAllData(std::map<std::string, std::map<std::string, T>> &values);
    /**
     * @brief Save the data to the db.
     * @param deviceId Indicates the deviceId.
     * @param appName Indicates the appName.
     * @param value Indicates the object to be save.
     * @return Returns true if the data is successfully saved; returns false otherwise.
     */
    bool SaveData(
        const std::string &deviceId, const std::string &appName, const T &value);
    /**
     * @brief Delete the data in the db.
     * @param deviceId Indicates the deviceId.
     * @param appName Indicates the appName.
     * @return Returns true if the data is successfully deleted; returns false otherwise.
     */
    bool DeleteData(
        const std::string &deviceId, const std::string &appName);
private:
    std::string dbPath_;
    std::mutex dBMutex_;
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_DATA_STORAGE_H
