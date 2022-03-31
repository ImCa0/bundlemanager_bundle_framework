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

#include "preinstall_localdb_storage.h"

#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
PreInstallLocalDbStorage::PreInstallLocalDbStorage()
{
    APP_LOGD("PreInstall instance is created");
}

PreInstallLocalDbStorage::~PreInstallLocalDbStorage()
{
    APP_LOGD("PreInstall instance is destroyed");
}

bool PreInstallLocalDbStorage::LoadAllPreInstallBundleInfos(std::vector<PreInstallBundleInfo> &preInstallBundleInfos)
{
    APP_LOGD("load all preInstallBundleInfo data to vector start.");
    std::lock_guard<std::mutex> lock(localDbMutex_);
    return true;
}

bool PreInstallLocalDbStorage::SavePreInstallStorageBundleInfo(const PreInstallBundleInfo &preInstallBundleInfo)
{
    APP_LOGD("save PreInstall bundle data.");
    std::lock_guard<std::mutex> lock(localDbMutex_);
    return true;
}

bool PreInstallLocalDbStorage::DeletePreInstallStorageBundleInfo(const PreInstallBundleInfo &preInstallBundleInfo)
{
    APP_LOGD("delete PreInstall bundle data");
    std::lock_guard<std::mutex> lock(localDbMutex_);
    return true;
}
}  // namespace AppExecFwk
}  // namespace OHOS
