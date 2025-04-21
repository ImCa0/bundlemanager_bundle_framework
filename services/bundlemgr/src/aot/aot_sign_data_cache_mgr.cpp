/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

#include "aot/aot_sign_data_cache_mgr.h"

#include "installd_client.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
constexpr int8_t SLEEP_TIME_FOR_WAIT_SIGN_ENABLE = 1; // 1 s
constexpr int8_t LOOP_TIMES_FOR_WAIT_SIGN_ENABLE = 5;
}

AOTSignDataCacheMgr& AOTSignDataCacheMgr::GetInstance()
{
    static AOTSignDataCacheMgr signDataCacheMgr;
    return signDataCacheMgr;
}

void AOTSignDataCacheMgr::RegisterScreenUnlockListener()
{
    EventFwk::MatchingSkills matchingSkill;
    // use COMMON_EVENT_USER_UNLOCKED if only for device with PIN
    matchingSkill.AddEvent(EventFwk::CommonEventSupport::COMMON_EVENT_SCREEN_UNLOCKED);
    EventFwk::CommonEventSubscribeInfo eventInfo(matchingSkill);
    unlockEventSubscriber_ = std::make_shared<UnlockEventSubscriber>(eventInfo);
    const bool result = EventFwk::CommonEventManager::SubscribeCommonEvent(unlockEventSubscriber_);
    if (!result) {
        APP_LOGE_NOFUNC("register screen unlock event for pending sign AOT error");
        return;
    }
    APP_LOGI_NOFUNC("AOT register screen unlock event success");
}

void AOTSignDataCacheMgr::AddSignDataForSysComp(const std::string &anFileName, const std::vector<uint8_t> &signData,
    const ErrCode ret)
{
    if (anFileName.empty() || signData.empty()) {
        APP_LOGE_NOFUNC("empty anFileName or signData");
        return;
    }
    if (!isLocked_ || ret != ERR_APPEXECFWK_INSTALLD_SIGN_AOT_DISABLE) {
        return;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    sysCompSignDataMap_[anFileName] = signData;
}

void AOTSignDataCacheMgr::AddSignDataForHap(const AOTArgs &aotArgs, const uint32_t versionCode,
    const std::vector<uint8_t> &signData, const ErrCode ret)
{
    if (aotArgs.bundleName.empty() || aotArgs.moduleName.empty() || signData.empty()) {
        APP_LOGE_NOFUNC("empty bundleName or moduleName or signData");
        return;
    }
    if (!isLocked_ || ret != ERR_APPEXECFWK_INSTALLD_SIGN_AOT_DISABLE) {
        return;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    hapSignDataVector_.emplace_back(HapSignData{versionCode, aotArgs.bundleName, aotArgs.moduleName, signData});
}

void AOTSignDataCacheMgr::UnregisterScreenUnlockEvent()
{
    const bool result = EventFwk::CommonEventManager::UnSubscribeCommonEvent(unlockEventSubscriber_);
    if (!result) {
        APP_LOGE_NOFUNC("unregister screen unlock event error");
        return;
    }
    APP_LOGI_NOFUNC("unregister screen unlock event success");
}

void AOTSignDataCacheMgr::UnlockEventSubscriber::OnReceiveEvent(const EventFwk::CommonEventData &event)
{
    const auto want = event.GetWant();
    const auto action = want.GetAction();
    if (action == EventFwk::CommonEventSupport::COMMON_EVENT_SCREEN_UNLOCKED) {
        APP_LOGI("receive screen unlock event");
        auto task = []() {
            AOTSignDataCacheMgr::GetInstance().HandleUnlockEvent();
        };
        std::thread(task).detach();
    }
}

void AOTSignDataCacheMgr::HandleUnlockEvent()
{
    APP_LOGI_NOFUNC("pending sign thread is wake up");
    UnregisterScreenUnlockEvent();

    sleep(SLEEP_TIME_FOR_WAIT_SIGN_ENABLE);
    isLocked_ = false;
    int32_t loopTimes = 0;
    while (!EnforceCodeSign()) {
        if (++loopTimes > LOOP_TIMES_FOR_WAIT_SIGN_ENABLE) {
            APP_LOGE_NOFUNC("wait for enforce sign enable time out");
            return;
        }
        sleep(SLEEP_TIME_FOR_WAIT_SIGN_ENABLE);
    }
    APP_LOGI_NOFUNC("pending enforce sign success");
}

bool AOTSignDataCacheMgr::EnforceCodeSign()
{
    return EnforceCodeSignForSysComp() && EnforceCodeSignForHap();
}

bool AOTSignDataCacheMgr::EnforceCodeSignForSysComp()
{
    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto &[anFileName, signData] : sysCompSignDataMap_) {
        ErrCode signRet = InstalldClient::GetInstance()->PendSignAOT(anFileName, signData);
        if (signRet == ERR_APPEXECFWK_INSTALLD_SIGN_AOT_DISABLE) {
            APP_LOGE_NOFUNC("sign service disabled");
            return false;
        }
    }
    std::unordered_map<std::string, std::vector<uint8_t>>().swap(sysCompSignDataMap_);
    return true;
}

bool AOTSignDataCacheMgr::EnforceCodeSignForHap()
{
    std::lock_guard<std::mutex> lock(mutex_);
    for (const HapSignData &hapSignData : hapSignDataVector_) {
        std::filesystem::path anFileName(ServiceConstants::ARK_CACHE_PATH);
        anFileName /= hapSignData.bundleName;
        anFileName /= ServiceConstants::ARM64;
        anFileName /= hapSignData.moduleName + ServiceConstants::AN_SUFFIX;
        ErrCode signRet = InstalldClient::GetInstance()->PendSignAOT(anFileName.string(), hapSignData.signData);
        if (signRet == ERR_APPEXECFWK_INSTALLD_SIGN_AOT_DISABLE) {
            APP_LOGE_NOFUNC("sign service disabled");
            return false;
        }
        if (signRet == ERR_OK) {
            auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
            if (dataMgr != nullptr) {
                dataMgr->SetAOTCompileStatus(hapSignData.bundleName, hapSignData.moduleName,
                    AOTCompileStatus::COMPILE_SUCCESS, hapSignData.versionCode);
            }
        }
    }
    hapSignDataVector_.clear();
    return true;
}
}  // namespace AppExecFwk
}  // namespace OHOS
