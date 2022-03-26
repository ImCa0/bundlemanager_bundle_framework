/*
 * Copyright (c) 2022 Huawei Device Co., Ltd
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

#include <cinttypes>

#include "aging/aging_handler.h"
#include "app_log_wrapper.h"
#include "bundle_data_mgr.h"
#include "bundle_mgr_service.h"
#include "install_param.h"
#include "status_receiver_host.h"

namespace OHOS {
namespace AppExecFwk {
class AgingUninstallReceiveIrmpl : public StatusReceiverHost {
public:
    AgingUninstallReceiveIrmpl() = default;
    virtual ~AgingUninstallReceiveIrmpl() override = default;

    void SetBundlePromise(const std::shared_ptr<BundlePromise>& bundlePromise)
    {
        // bundlePromise_ = bundlePromise;
    }

    void SetTotalHapNum(int32_t totalHapNum)
    {
        // totalHapNum_ = totalHapNum;
    }

    virtual void OnStatusNotify(const int progress) override {}
    virtual void OnFinished(const int32_t resultCode, const std::string &resultMsg) override
    {
        // g_installedHapNum++;
        // APP_LOGD("OnFinished::resultCode:(%{public}d) resultMsg:(%{public}s).",
        //     resultCode, resultMsg.c_str());
        // if (static_cast<int32_t>(g_installedHapNum) >= totalHapNum_ && bundlePromise_ != nullptr) {
        //     bundlePromise_->NotifyAllTasksExecuteFinished();
        // }
    }
};

bool RecentlyUnuseBundleAgingHandler::Process(AgingRequest &request) const
{
    bool needContinue = true;
    APP_LOGD("aging handler start: %{public}s, currentTotalDataBytes: %{pubic}" PRId64, GetName().c_str(),
        request.GetTotalDataBytes());
    if (!CanStart(request)) {
        APP_LOGD("finsh the whole aging task, bacause removable fa space usage meet the standard.");
        return false;
    }

    std::vector<AgingBundleInfo> &agingBundles = const_cast<std::vector <AgingBundleInfo> &>(request.GetAgingBundles());
    APP_LOGD("aging handler start: agingBundles size :%{public}d / %{public}lld",
        agingBundles.size(), request.GetTotalDataBytes());
    auto iter = agingBundles.begin();
    while (iter != agingBundles.end()) {
        if (!CheckBundle(*iter)) {
            break;
        }
        APP_LOGD("found matching bundle: %{public}s.", iter->GetBundleName().c_str());
        bool isBundleUnistalled = UnInstallBundle(iter->GetBundleName());
        if (isBundleUnistalled) {
            request.UpdateTotalDataBytesAfterUninstalled(iter->GetDataBytes());
        }
        iter = agingBundles.erase(iter);
    }
    if (!NeedContinue(request)) {
        APP_LOGD("there is no need to continue now.");
        needContinue = false;
    }
    APP_LOGD("aging handle done: %{public}s, currentTotalDataBytes: %{public}" PRId64, GetName().c_str(),
        request.GetTotalDataBytes());
    return needContinue;
}

bool RecentlyUnuseBundleAgingHandler::CanStart(const AgingRequest &request) const
{
    return true;
}

bool RecentlyUnuseBundleAgingHandler::NeedContinue(const AgingRequest &requese) const
{
    return !requese.IsReachEndAgingThreshold();
}

bool RecentlyUnuseBundleAgingHandler::UnInstallBundle(const std::string &bundlename) const
{
    auto bms = DelayedSingleton<BundleMgrService>::GetInstance();
    auto bundleInstaller = bms->GetBundleInstaller();
    auto bundleDataMgr = bms->GetDataMgr();
    if (!bundleInstaller) {
        APP_LOGD("bundleInstaller is null.");
        return false;
    }

    sptr<AgingUninstallReceiveIrmpl> userReceiverImpl(new (std::nothrow) AgingUninstallReceiveIrmpl());
    InstallParam installParam;
    installParam.userId = bundleDataMgr->GetActiveUserId();
    bundleInstaller->Uninstall(bundlename, installParam, userReceiverImpl);
    return true;
}
}  //  namespace AppExecFwk
}  //  namespace OHOS