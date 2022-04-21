/*
 * Copyright (c) 2022-2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_EVENT_REPORT_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_EVENT_REPORT_H

#include <string>

#include "appexecfwk_errors.h"
#include "bundle_constants.h"

namespace OHOS {
namespace AppExecFwk {
enum class BMSEventType {
    UNKNOW = 0,
    /***********fault event**************/
    BUNDLE_INSTALL_EXCEPTION,
    BUNDLE_UNINSTALL_EXCEPTION,
    BUNDLE_UPDATE_EXCEPTION,
    PRE_BUNDLE_RECOVER_EXCEPTION,
    BUNDLE_DISABLE_ENABLE_EXCEPTION,
    BUNDLE_CLEAN_CACHE_EXCEPTION,
    FREE_BUNDLE_INSTALL_EXCEPTION,
    FREE_BUNDLE_UPDATE_EXCEPTION,
    AGING_UNINSTALL_EXCEPTION,
    /***********behavior event***********/
    // boot sacn
    BOOT_SCAN_START,
    BOOT_SCAN_END,
    // Bundle version management
    BUNDLE_INSTALL,
    BUNDLE_UNINSTALL,
    BUNDLE_UPDATE,
    // Prebundle version management
    PRE_BUNDLE_INSTALL,
    PRE_BUNDLE_UNINSTALL,
    PRE_BUNDLE_UPDATE,
    PRE_BUNDLE_RECOVER,
    // Bundle state management
    BUNDLE_DISABLE,
    BUNDLE_ENABLE,
    BUNDLE_CLEAN_CACHE,
    // Atomized installation free service
    FREE_BUNDLE_INSTALL,
    FREE_BUNDLE_UPDATE,
    AGING_UNINSTALL,
};

enum class BundleEventType {
    UNKNOW = 0,
    INSTALL,
    UNINSTALL,
    UPDATE,
    RECOVER,
};

enum class PreBundlePeriod {
    UNKNOW = 0,
    BOOT,
    REBOOT,
    CREATE_USER,
    REMOVE_USER,
};

struct EventInfo {
    int32_t userId = Constants::INVALID_USERID;
    int32_t uid = Constants::INVALID_UID;
    std::string bundleName;
    std::string moduleName;
    std::string abilityName;
    int64_t timeStamp = 0;

    // indicate install bundle event type
    BundleEventType bundleEventType = BundleEventType::UNKNOW;

    // olny used in bundle update
    uint32_t curVersionCode = 0;
    uint32_t oldVersionCode = 0;

    // olny used for preBundle
    bool isPreInstallApp = false;
    PreBundlePeriod preBundlePeriod = PreBundlePeriod::UNKNOW;

    // olny used for clean cache
    bool isCleanCache = true;

    // olny used for free install
    bool isFreeInstallMode = false;

    // olny used in fault event
    ErrCode errCode = ERR_OK;

    void Reset()
    {
        userId = Constants::INVALID_USERID;
        uid = Constants::INVALID_UID;
        bundleName.clear();
        moduleName.clear();
        abilityName.clear();
        bundleEventType = BundleEventType::UNKNOW;
        curVersionCode = 0;
        oldVersionCode = 0;
        timeStamp = 0;
        preBundlePeriod = PreBundlePeriod::UNKNOW;
        isCleanCache = false;
        isPreInstallApp = false;
        isFreeInstallMode = false;
        errCode = ERR_OK;
    }
};

enum HiSysEventType {
    FAULT     = 1,    // system fault event
    STATISTIC = 2,    // system statistic event
    SECURITY  = 3,    // system security event
    BEHAVIOR  = 4     // system behavior event
};

class EventReport {
public:
    /**
     * @brief Send system events.
     * @param eventType Indicates the bms eventInfo.
     * @param eventInfo Indicates the eventInfo.
     */
    static void SendSystemEvent(BMSEventType eventType, const EventInfo& eventInfo);

private:
    // fault event
    static void InnerSendBundleInstallExceptionEvent(const EventInfo& eventInfo);
    static void InnerSendBundleUninstallExceptionEvent(const EventInfo& eventInfo);
    static void InnerSendBundleUpdateExceptionEvent(const EventInfo& eventInfo);
    static void InnerSendPreBundleRecoverExceptionEvent(const EventInfo& eventInfo);
    static void InnerSendBundleDisableEnableExceptionEvent(const EventInfo& eventInfo);
    static void InnerSendBundleCleanCacheExceptionEvent(const EventInfo& eventInfo);
    static void InnerSendFreeBundleInstallExceptionEvent(const EventInfo& eventInfo);
    static void InnerSendFreeBundleUpdateExceptionEvent(const EventInfo& eventInfo);
    static void InnerSendAgingUninstallExceptionEvent(const EventInfo& eventInfo);

    // behavior event
    static void InnerSendBootScanStartEvent(const EventInfo& eventInfo);
    static void InnerSendBootScanEndEvent(const EventInfo& eventInfo);
    static void InnerSendBundleInstallEvent(const EventInfo& eventInfo);
    static void InnerSendBundleUninstallEvent(const EventInfo& eventInfo);
    static void InnerSendBundleUpdateEvent(const EventInfo& eventInfo);
    static void InnerSendPreBundleInstallEvent(const EventInfo& eventInfo);
    static void InnerSendPreBundleUninstallEvent(const EventInfo& eventInfo);
    static void InnerSendPreBundleUpdateEvent(const EventInfo& eventInfo);
    static void InnerSendPreBundleRecoverEvent(const EventInfo& eventInfo);
    static void InnerSendBundleDisableEvent(const EventInfo& eventInfo);
    static void InnerSendBundleEnableEvent(const EventInfo& eventInfo);
    static void InnerSendBundleCleanCacheEvent(const EventInfo& eventInfo);
    static void InnerSendFreeBundleInstallEvent(const EventInfo& eventInfo);
    static void InnerSendFreeBundleUpdateEvent(const EventInfo& eventInfo);
    static void InnerSendAgingUninstallEvent(const EventInfo& eventInfo);

    template<typename... Types>
    static void InnerEventWrite(const std::string &eventName,
        HiSysEventType type, Types... keyValues);
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_EVENT_REPORT_H
