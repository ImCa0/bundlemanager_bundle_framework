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

#include "event_report.h"

#include <unordered_map>

#include "app_log_wrapper.h"
#ifdef HISYSEVENT_ENABLE
#include "hisysevent.h"
#endif

namespace OHOS {
namespace AppExecFwk {
namespace {
// event type
const std::string BUNDLE_INSTALL_EXCEPTION = "BUNDLE_INSTALL_EXCEPTION";
const std::string BUNDLE_UNINSTALL_EXCEPTION = "BUNDLE_UNINSTALL_EXCEPTION";
const std::string BUNDLE_UPDATE_EXCEPTION = "BUNDLE_UPDATE_EXCEPTION";
const std::string PRE_BUNDLE_RECOVER_EXCEPTION = "PRE_BUNDLE_RECOVER_EXCEPTION";
const std::string BUNDLE_DISABLE_ENABLE_EXCEPTION = "BUNDLE_DISABLE_ENABLE_EXCEPTION";
const std::string BUNDLE_CLEAN_CACHE_EXCEPTION = "BUNDLE_CLEAN_CACHE_EXCEPTION";
const std::string FREE_BUNDLE_INSTALL_EXCEPTION = "FREE_BUNDLE_INSTALL_EXCEPTION";
const std::string FREE_BUNDLE_UPDATE_EXCEPTION = "FREE_BUNDLE_UPDATE_EXCEPTION";
const std::string AGING_UNINSTALL_EXCEPTION = "AGING_UNINSTALL_EXCEPTION";

const std::string BOOT_SCAN_START = "BOOT_SCAN_START";
const std::string BOOT_SCAN_END = "BOOT_SCAN_END";
const std::string BUNDLE_INSTALL = "BUNDLE_INSTALL";
const std::string BUNDLE_UNINSTALL = "BUNDLE_UNINSTALL";
const std::string BUNDLE_UPDATE = "BUNDLE_UPDATE";
const std::string PRE_BUNDLE_INSTALL = "PRE_BUNDLE_INSTALL";
const std::string PRE_BUNDLE_UNINSTALL = "PRE_BUNDLE_UNINSTALL";
const std::string PRE_BUNDLE_UPDATE = "PRE_BUNDLE_UPDATE";
const std::string PRE_BUNDLE_RECOVER = "PRE_BUNDLE_RECOVER";
const std::string BUNDLE_DISABLE = "BUNDLE_DISABLE";
const std::string BUNDLE_ENABLE = "BUNDLE_ENABLE";
const std::string BUNDLE_CLEAN_CACHE = "BUNDLE_CLEAN_CACHE";
const std::string FREE_BUNDLE_INSTALL = "FREE_BUNDLE_INSTALL";
const std::string FREE_BUNDLE_UPDATE = "FREE_BUNDLE_UPDATE";
const std::string AGING_UNINSTALL = "AGING_UNINSTALL";

// event params
const std::string EVENT_PARAM_USERID = "USERID";
const std::string EVENT_PARAM_UID = "UID";
const std::string EVENT_PARAM_BUNDLE_NAME = "BUNDLE_NAME";
const std::string EVENT_PARAM_MODULE_NAME = "MODULE_NAME";
const std::string EVENT_PARAM_ERROR_CODE = "ERROR_CODE";
const std::string EVENT_PARAM_EVENT_TYPE = "EVENT_TYPE";
const std::string EVENT_PARAM_IS_FREE_INSTALL = "IS_FREE_INSTALL";
const std::string EVENT_PARAM_ABILITY_NAME = "ABILITY_NAME";
const std::string EVENT_PARAM_STATE = "STATE";
const std::string EVENT_PARAM_TIME = "TIME";
const std::string EVENT_SCAN_TYPE = "SCAN_TYPE";
const std::string EVENT_PARAM_VERSION = "VERSION";
const std::string EVENT_PARAM_OLD_VERSION = "OLD_VERSION";
const std::string EVENT_PARAM_NEW_VERSION = "NEW_VERSION";
const std::string EVENT_PARAM_PERIOD = "PERIOD";
const std::string EVENT_PARAM_CLEAN_TYPE = "CLEAN_TYPE";
}

void EventReport::SendSystemEvent(BMSEventType bmsEventType, const EventInfo& eventInfo)
{
    switch (bmsEventType) {
        case BMSEventType::BUNDLE_INSTALL_EXCEPTION: {
            InnerSendBundleInstallExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_UNINSTALL_EXCEPTION: {
            InnerSendBundleUninstallExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_UPDATE_EXCEPTION: {
            InnerSendBundleUpdateExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::PRE_BUNDLE_RECOVER_EXCEPTION: {
            InnerSendPreBundleRecoverExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_DISABLE_ENABLE_EXCEPTION: {
            InnerSendBundleDisableEnableExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_CLEAN_CACHE_EXCEPTION: {
            InnerSendBundleCleanCacheExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::FREE_BUNDLE_INSTALL_EXCEPTION: {
            InnerSendFreeBundleInstallExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::FREE_BUNDLE_UPDATE_EXCEPTION: {
            InnerSendFreeBundleUpdateExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::AGING_UNINSTALL_EXCEPTION: {
            InnerSendAgingUninstallExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::BOOT_SCAN_START: {
            InnerSendBootScanStartEvent(eventInfo);
            break;
        }
        case BMSEventType::BOOT_SCAN_END: {
            InnerSendBootScanEndEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_INSTALL: {
            InnerSendBundleInstallEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_UNINSTALL: {
            InnerSendBundleUninstallEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_UPDATE: {
            InnerSendBundleUpdateEvent(eventInfo);
            break;
        }
        case BMSEventType::PRE_BUNDLE_INSTALL: {
            InnerSendPreBundleInstallEvent(eventInfo);
            break;
        }
        case BMSEventType::PRE_BUNDLE_UNINSTALL: {
            InnerSendPreBundleUninstallEvent(eventInfo);
            break;
        }
        case BMSEventType::PRE_BUNDLE_UPDATE: {
            InnerSendPreBundleUpdateEvent(eventInfo);
            break;
        }
        case BMSEventType::PRE_BUNDLE_RECOVER: {
            InnerSendPreBundleRecoverEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_DISABLE: {
            InnerSendBundleDisableEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_ENABLE: {
            InnerSendBundleEnableEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_CLEAN_CACHE: {
            InnerSendBundleCleanCacheEvent(eventInfo);
            break;
        }
        case BMSEventType::FREE_BUNDLE_INSTALL: {
            InnerSendFreeBundleInstallEvent(eventInfo);
            break;
        }
        case BMSEventType::FREE_BUNDLE_UPDATE: {
            InnerSendFreeBundleUpdateEvent(eventInfo);
            break;
        }
        case BMSEventType::AGING_UNINSTALL: {
            InnerSendAgingUninstallEvent(eventInfo);
            break;
        }
        default: {
            APP_LOGE("Illegal event");
        }
    }
}

void EventReport::InnerSendBundleInstallExceptionEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BUNDLE_INSTALL_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ERROR_CODE, eventInfo.errCode);
}

void EventReport::InnerSendBundleUninstallExceptionEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BUNDLE_UNINSTALL_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ERROR_CODE, eventInfo.errCode);
}

void EventReport::InnerSendBundleUpdateExceptionEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BUNDLE_UPDATE_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ERROR_CODE, eventInfo.errCode);
}

void EventReport::InnerSendPreBundleRecoverExceptionEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        PRE_BUNDLE_RECOVER_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ERROR_CODE, eventInfo.errCode);
}

void EventReport::InnerSendBundleDisableEnableExceptionEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BUNDLE_DISABLE_ENABLE_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ABILITY_NAME, eventInfo.abilityName);
}

void EventReport::InnerSendBundleCleanCacheExceptionEvent(const EventInfo& eventInfo)
{
    std::string cleanType = eventInfo.isCleanCache ? "cleanCache" : "cleanData";
    InnerEventWrite(
        BUNDLE_CLEAN_CACHE_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_CLEAN_TYPE, cleanType);
}

void EventReport::InnerSendFreeBundleInstallExceptionEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        FREE_BUNDLE_INSTALL_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_MODULE_NAME, eventInfo.moduleName,
        EVENT_PARAM_ABILITY_NAME, eventInfo.abilityName,
        EVENT_PARAM_ERROR_CODE, eventInfo.errCode);
}

void EventReport::InnerSendFreeBundleUpdateExceptionEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        FREE_BUNDLE_UPDATE_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ERROR_CODE, eventInfo.errCode);
}

void EventReport::InnerSendAgingUninstallExceptionEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        AGING_UNINSTALL_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ERROR_CODE, eventInfo.errCode);
}

void EventReport::InnerSendBootScanStartEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BOOT_SCAN_START,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_TIME, eventInfo.timeStamp);
}

void EventReport::InnerSendBootScanEndEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BOOT_SCAN_END,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_TIME, eventInfo.timeStamp);
}

void EventReport::InnerSendBundleInstallEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BUNDLE_INSTALL,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_VERSION, eventInfo.curVersionCode,
        EVENT_PARAM_UID, eventInfo.uid);
}

void EventReport::InnerSendBundleUninstallEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BUNDLE_UNINSTALL,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_VERSION, eventInfo.curVersionCode,
        EVENT_PARAM_UID, eventInfo.uid);
}

void EventReport::InnerSendBundleUpdateEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BUNDLE_UPDATE,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_OLD_VERSION, eventInfo.oldVersionCode,
        EVENT_PARAM_NEW_VERSION, eventInfo.curVersionCode,
        EVENT_PARAM_UID, eventInfo.uid);
}

void EventReport::InnerSendPreBundleInstallEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        PRE_BUNDLE_INSTALL,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_PERIOD, static_cast<int32_t>(eventInfo.preBundlePeriod),
        EVENT_PARAM_UID, eventInfo.uid);
}

void EventReport::InnerSendPreBundleUninstallEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        PRE_BUNDLE_UNINSTALL,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_VERSION, eventInfo.curVersionCode,
        EVENT_PARAM_UID, eventInfo.uid);
}

void EventReport::InnerSendPreBundleUpdateEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        PRE_BUNDLE_UPDATE,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_OLD_VERSION, eventInfo.oldVersionCode,
        EVENT_PARAM_NEW_VERSION, eventInfo.curVersionCode,
        EVENT_PARAM_UID, eventInfo.uid);
}

void EventReport::InnerSendPreBundleRecoverEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        PRE_BUNDLE_RECOVER,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_VERSION, eventInfo.curVersionCode,
        EVENT_PARAM_UID, eventInfo.uid);
}

void EventReport::InnerSendBundleDisableEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BUNDLE_DISABLE,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ABILITY_NAME, eventInfo.abilityName);
}

void EventReport::InnerSendBundleEnableEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        BUNDLE_ENABLE,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ABILITY_NAME, eventInfo.abilityName);
}

void EventReport::InnerSendBundleCleanCacheEvent(const EventInfo& eventInfo)
{
    std::string cleanType = eventInfo.isCleanCache ? "cleanCache" : "cleanData";
    InnerEventWrite(
        BUNDLE_CLEAN_CACHE,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_CLEAN_TYPE, cleanType);
}

void EventReport::InnerSendFreeBundleInstallEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        FREE_BUNDLE_INSTALL,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_MODULE_NAME, eventInfo.moduleName);
}

void EventReport::InnerSendFreeBundleUpdateEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        FREE_BUNDLE_UPDATE,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_MODULE_NAME, eventInfo.moduleName);
}

void EventReport::InnerSendAgingUninstallEvent(const EventInfo& eventInfo)
{
    InnerEventWrite(
        AGING_UNINSTALL,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName);
}

template<typename... Types>
void EventReport::InnerEventWrite(
    const std::string &eventName,
    HiSysEventType type,
    Types... keyValues)
{
#ifdef HISYSEVENT_ENABLE
    OHOS::HiviewDFX::HiSysEvent::Write(
        OHOS::HiviewDFX::HiSysEvent::Domain::APPEXECFWK,
        eventName,
        static_cast<OHOS::HiviewDFX::HiSysEvent::EventType>(type),
        keyValues...);
#endif
}
}  // namespace AppExecFwk
}  // namespace OHOS