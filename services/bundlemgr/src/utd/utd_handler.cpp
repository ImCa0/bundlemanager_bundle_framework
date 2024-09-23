/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "utd_handler.h"

#include <sstream>

#include "app_log_tag_wrapper.h"
#include "bundle_extractor.h"
#include "bundle_mgr_service.h"
#ifdef BUNDLE_FRAMEWORK_UDMF_ENABLED
#include "utd_client.h"
#endif

namespace OHOS {
namespace AppExecFwk {
namespace {
constexpr const char* UTD_PROFILE_PATH = "resources/rawfile/arkdata/utd/utd.json5";
}

void UtdHandler::InstallUtdAsync(const std::string &bundleName, const int32_t userId)
{
#ifdef BUNDLE_FRAMEWORK_UDMF_ENABLED
    auto installUtdTask = [bundleName, userId]() {
        auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
        if (dataMgr == nullptr) {
            LOG_W(BMS_TAG_INSTALLER, "dataMgr is null");
            return;
        }
        BundleInfo bundleInfo;
        int32_t flags = static_cast<int32_t>(GetBundleInfoFlag::GET_BUNDLE_INFO_WITH_HAP_MODULE);
        ErrCode ret = dataMgr->GetBundleInfoV9(bundleName, flags, bundleInfo, userId);
        if (ret != ERR_OK) {
            LOG_W(BMS_TAG_INSTALLER, "getBundleInfo failed,%{public}s,%{public}d", bundleName.c_str(), userId);
            return;
        }
        std::string entryHapPath;
        for (const auto &hapInfo : bundleInfo.hapModuleInfos) {
            if (hapInfo.moduleType == ModuleType::ENTRY) {
                entryHapPath = hapInfo.hapPath;
                break;
            }
        }
        if (entryHapPath.empty()) {
            LOG_I(BMS_TAG_INSTALLER, "no entry,skip");
            return;
        }
        BundleExtractor bundleExtractor(entryHapPath);
        if (!bundleExtractor.Init()) {
            LOG_W(BMS_TAG_INSTALLER, "extractor init failed");
            return;
        }
        if (!bundleExtractor.HasEntry(UTD_PROFILE_PATH)) {
            LOG_I(BMS_TAG_INSTALLER, "no utd profile,skip");
            return;
        }
        std::ostringstream utdJsonStream;
        if (!bundleExtractor.ExtractByName(UTD_PROFILE_PATH, utdJsonStream)) {
            LOG_W(BMS_TAG_INSTALLER, "extract utd profile failed");
            return;
        }
        std::string utdJson = utdJsonStream.str();
        LOG_I(BMS_TAG_INSTALLER, "install utd,%{public}s,%{public}d,%{public}zu",
            bundleName.c_str(), userId, utdJson.size());
        // UDMF::UtdClient::GetInstance().Install(bundleName, userId, utdJson);
    };
    ffrt::submit(installUtdTask);
#endif
}

void UtdHandler::UninstallUtdAsync(const std::string &bundleName, const int32_t userId)
{
#ifdef BUNDLE_FRAMEWORK_UDMF_ENABLED
    auto uninstallUtdTask = [bundleName, userId]() {
        LOG_I(BMS_TAG_INSTALLER, "uninstall utd,%{public}s,%{public}d", bundleName.c_str(), userId);
        // UDMF::UtdClient::GetInstance().Uninstall(bundleName, userId);
    };
    ffrt::submit(uninstallUtdTask);
#endif
}
}  // namespace AppExecFwk
}  // namespace OHOS
