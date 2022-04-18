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

#include "app_log_wrapper.h"
#ifdef HISYSEVENT_ENABLE
#include "hisysevent.h"
#endif

namespace OHOS {
namespace AppExecFwk {
namespace {
// event type
const std::string BUNDLE_INSTALL_EXCEPTION = "BUNDLE_INSTALL_EXCEPTION";
const std::string BUNDLE_STATE_EXCEPTION = "BUNDLE_STATE_EXCEPTION";
const std::string BOOT_SCAN = "BOOT_SCAN";
const std::string BUNDLE_INSTALL = "BUNDLE_INSTALL";
const std::string BUNDLE_UNINSTALL = "BUNDLE_UNINSTALL";
const std::string BUNDLE_UPDATE = "BUNDLE_UPDATE";
const std::string PRE_BUNDLE_INSTALL = "PRE_BUNDLE_INSTALL";
const std::string PRE_BUNDLE_UNINSTALL = "PRE_BUNDLE_UNINSTALL";
const std::string PRE_BUNDLE_UPDATE = "PRE_BUNDLE_UPDATE";
const std::string PRE_BUNDLE_RECOVER = "PRE_BUNDLE_RECOVER";
const std::string BUNDLE_STATE = "BUNDLE_STATE";
const std::string BUNDLE_CLEAN_CACHE = "BUNDLE_CLEAN_CACHE";

// event params
const std::string EVENT_PARAM_USERID = "USERID";
const std::string EVENT_PARAM_UID = "UID";
const std::string EVENT_PARAM_BUNDLE_NAME = "BUNDLE_NAME";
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

const std::string INSTALL_VAL = "INSTALL";
const std::string UNINSTALL_VAL = "UNINSTALL";
const std::string UPDATE_VAL = "UPDATE";
const std::string RECOVER_VAL = "RECOVER";

}

void EventReport::SendSystemEvent(BMSEventType bmsEventType, const EventInfo& eventInfo)
{
    switch (bmsEventType) {
        case BMSEventType::BUNDLE_INSTALL_EXCEPTION: {
            InnerSendBundleInstallExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_STATE_EXCEPTION: {
            InnerSendBundleStateExceptionEvent(eventInfo);
            break;
        }
        case BMSEventType::BOOT_SCAN: {
            InnerSendBootScanEvent(eventInfo);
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
        case BMSEventType::BUNDLE_STATE: {
            InnerSendBundleStateEvent(eventInfo);
            break;
        }
        case BMSEventType::BUNDLE_CLEAN_CACHE: {
            InnerSendBundleCleanCacheEvent(eventInfo);
            break;
        }
        default: {
            APP_LOGE("Illegal event");
        }
    }
}

void EventReport::InnerSendBundleInstallExceptionEvent(const EventInfo& eventInfo)
{
    std::string type;
    switch (eventInfo.bundleEventType) {
        case BundleEventType::INSTALL: {
            type = INSTALL_VAL;
            break;
        }
        case BundleEventType::UNINSTALL: {
            type = UNINSTALL_VAL;
            break;
        }
        case BundleEventType::UPDATE: {
            type = UPDATE_VAL;
            break;
        }
        case BundleEventType::RECOVER: {
            type = RECOVER_VAL;
            break;
        }
        default: {
            APP_LOGE("Illegal event");
        }
    }

    InnerEventWrite(
        BUNDLE_INSTALL_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ERROR_CODE, eventInfo.errCode,
        EVENT_PARAM_EVENT_TYPE, type,
        EVENT_PARAM_IS_FREE_INSTALL, eventInfo.isFreeInstallMode);
}

void EventReport::InnerSendBundleStateExceptionEvent(const EventInfo& eventInfo)
{
    std::string state = eventInfo.disable ? "disable" : "enable";
    InnerEventWrite(
        BUNDLE_STATE_EXCEPTION,
        HiSysEventType::FAULT,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ABILITY_NAME, eventInfo.abilityName,
        EVENT_PARAM_STATE, state,
        EVENT_PARAM_ERROR_CODE, eventInfo.errCode);
}

void EventReport::InnerSendBootScanEvent(const EventInfo& eventInfo)
{
    std::string scanType = eventInfo.bootScanStart ? "scan-start" : "scan-end";
    InnerEventWrite(
        BOOT_SCAN,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_TIME, eventInfo.timeStamp,
        EVENT_SCAN_TYPE, scanType);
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
    std::string period = eventInfo.isBootPeriod ? "boot" : "reboot";
    InnerEventWrite(
        PRE_BUNDLE_INSTALL,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_PERIOD, period,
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

void EventReport::InnerSendBundleStateEvent(const EventInfo& eventInfo)
{
    std::string state = eventInfo.disable ? "disable" : "enable";
    InnerEventWrite(
        BUNDLE_STATE,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_ABILITY_NAME, eventInfo.abilityName,
        EVENT_PARAM_STATE, state,
        EVENT_PARAM_UID, eventInfo.uid);
}

void EventReport::InnerSendBundleCleanCacheEvent(const EventInfo& eventInfo)
{
    std::string cleanType = eventInfo.isCleanCache ? "cleanCache" : "cleanData";
    InnerEventWrite(
        BUNDLE_CLEAN_CACHE,
        HiSysEventType::BEHAVIOR,
        EVENT_PARAM_USERID, eventInfo.userId,
        EVENT_PARAM_BUNDLE_NAME, eventInfo.bundleName,
        EVENT_PARAM_CLEAN_TYPE, cleanType,
        EVENT_PARAM_UID, eventInfo.uid);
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