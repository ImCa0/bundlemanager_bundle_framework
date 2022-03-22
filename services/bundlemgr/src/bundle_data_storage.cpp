/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "bundle_data_storage.h"

#include <cstdlib>
#include <fstream>
#include <iomanip>

#include "app_log_wrapper.h"
#include "bundle_constants.h"
#include "bundle_profile.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
bool BundleDataStorage::KeyToDeviceAndName(const std::string &key, std::string &deviceId, std::string &bundleName) const
{
    bool ret = false;
    std::vector<std::string> splitStrs;
    const std::string::size_type EXPECT_SPLIT_SIZE = 2;
    OHOS::SplitStr(key, Constants::FILE_UNDERLINE, splitStrs);
    // the expect split size should be 2.
    // key rule is <deviceId>_<bundleName>
    if (splitStrs.size() == EXPECT_SPLIT_SIZE) {
        deviceId = splitStrs[0];
        bundleName = splitStrs[1];
        ret = true;
    }
    APP_LOGD("bundleName = %{public}s", bundleName.c_str());
    return ret;
}

void BundleDataStorage::DeviceAndNameToKey(
    const std::string &deviceId, const std::string &bundleName, std::string &key) const
{
    key.append(deviceId);
    key.append(Constants::FILE_UNDERLINE);
    key.append(bundleName);
    APP_LOGD("bundleName = %{public}s", bundleName.c_str());
}

bool BundleDataStorage::LoadAllData(std::map<std::string, std::map<std::string, InnerBundleInfo>> &infos)
{
    APP_LOGI("load all installed bundle data to map");
    return DataStorage<InnerBundleInfo>::LoadAllData(infos);
}

bool BundleDataStorage::SaveStorageBundleInfo(const std::string &deviceId, const InnerBundleInfo &innerBundleInfo)
{
    APP_LOGI("save bundle data");
    return DataStorage::SaveData(deviceId, innerBundleInfo.GetApplicationName(), innerBundleInfo);
}

bool BundleDataStorage::DeleteStorageBundleInfo(const std::string &deviceId, const InnerBundleInfo &innerBundleInfo)
{
    APP_LOGI("delete bundle data");
    return DataStorage::DeleteData(deviceId, innerBundleInfo.GetApplicationName());
}
}  // namespace AppExecFwk
}  // namespace OHOS
