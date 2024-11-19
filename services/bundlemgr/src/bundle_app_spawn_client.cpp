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
#include "bundle_app_spawn_client.h"

#include <unordered_set>

#include "hitrace_meter.h"
#include "app_log_tag_wrapper.h"
#include "parameters.h"
#include "securec.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
constexpr char DEVELOPER_MODE_STATE[] = "const.security.developermode.state";
constexpr int16_t INITIAL_SANDBOX_APP_INDEX = 1000;
}

BundleAppSpawnClient::BundleAppSpawnClient(const char* serviceName)
{
    LOG_D(BMS_TAG_INSTALLER, "call");
    std::string serviceName__ = serviceName;
    if (serviceName__ == APPSPAWN_SERVER_NAME) {
        serviceName_ = APPSPAWN_SERVER_NAME;
    } else if (serviceName__ == CJAPPSPAWN_SERVER_NAME) {
        serviceName_ = CJAPPSPAWN_SERVER_NAME;
    } else if (serviceName__ == NWEBSPAWN_SERVER_NAME) {
        serviceName_ = NWEBSPAWN_SERVER_NAME;
    } else if (serviceName__ == NATIVESPAWN_SERVER_NAME) {
        serviceName_ = NATIVESPAWN_SERVER_NAME;
    } else {
        LOG_E(BMS_TAG_INSTALLER, "unknown service name");
        serviceName_ = NWEBSPAWN_SERVER_NAME;
    }
    state_ = SpawnConnectionState::STATE_NOT_CONNECT;
}

BundleAppSpawnClient::~BundleAppSpawnClient()
{
    CloseConnection();
}

ErrCode BundleAppSpawnClient::OpenConnection()
{
    HITRACE_METER_NAME(HITRACE_TAG_APP, __PRETTY_FUNCTION__);
    if (state_ == SpawnConnectionState::STATE_CONNECTED) {
        return 0;
    }
    LOG_I(BMS_TAG_INSTALLER, "call");
    AppSpawnClientHandle handle = nullptr;
    ErrCode ret = 0;
    ret = AppSpawnClientInit(serviceName_.c_str(), &handle);

    if (FAILED(ret)) {
        LOG_I(BMS_TAG_INSTALLER, "AppSpawnClientInit failed");
        state_ = SpawnConnectionState::STATE_CONNECT_FAILED;
        return ret;
    }
    handle_ = handle;
    state_ = SpawnConnectionState::STATE_CONNECTED;

    return ret;
}

void BundleAppSpawnClient::CloseConnection()
{
    LOG_D(BMS_TAG_INSTALLER, "call");
    if (state_ == SpawnConnectionState::STATE_CONNECTED) {
        AppSpawnClientDestroy(handle_);
    }
    state_ = SpawnConnectionState::STATE_NOT_CONNECT;
}

SpawnConnectionState BundleAppSpawnClient::QueryConnectionState() const
{
    return state_;
}

AppSpawnClientHandle BundleAppSpawnClient::GetAppSpawnClientHandle() const
{
    if (state_ == SpawnConnectionState::STATE_CONNECTED) {
        return handle_;
    }
    return nullptr;
}

bool BundleAppSpawnClient::CheckDebugAppInDeveloperMode(bool isDebugApp)
{
    if (!isDebugApp || !OHOS::system::GetBoolParameter(DEVELOPER_MODE_STATE, false)) {
        LOG_E(BMS_TAG_INSTALLER, "Not Debugging application or developer mode.");
        return false;
    }
    return true;
}

int32_t BundleAppSpawnClient::AppspawnCreateDefaultMsg(const AppSpawnstopMsg &stopMsg, AppSpawnReqMsgHandle reqHandle)
{
    LOG_D(BMS_TAG_INSTALLER, "call");
    int32_t ret = 0;
    ret = AppSpawnReqMsgSetBundleInfo(reqHandle, stopMsg.bundleIndex, stopMsg.bundleName.c_str());
    if (ret) {
        LOG_E(BMS_TAG_INSTALLER, "fail, ret: %{public}d", ret);
        LOG_E(BMS_TAG_INSTALLER, "AppSpawnReqMsgFree");
        AppSpawnReqMsgFree(reqHandle);
    }
    return ret;
}

bool BundleAppSpawnClient::VerifyMsg(const AppSpawnstopMsg &stopMsg)
{
    LOG_D(BMS_TAG_INSTALLER, "VerifyMsg");
    if (stopMsg.code == MSG_APP_SPAWN ||//?
        stopMsg.code == MSG_SPAWN_NATIVE_PROCESS) {
        if (stopMsg.bundleName.empty() || stopMsg.bundleName.size() >= MAX_PROC_NAME_LEN) {
            LOG_E(BMS_TAG_INSTALLER,  "invalid bundleName");
            return false;
        }
        if (stopMsg.procName.empty() || stopMsg.procName.size() >= MAX_PROC_NAME_LEN) {
            LOG_E(BMS_TAG_INSTALLER,  "invalid procName");
            return false;
        }
        if (stopMsg.bundleIndex < 0 || stopMsg.bundleIndex > INITIAL_SANDBOX_APP_INDEX) {
                LOG_E(BMS_TAG_INSTALLER,  "invalid bundleIndex");
                return false;
        }
    }
    return true;
}

int32_t BundleAppSpawnClient::StopProcess(const AppSpawnstopMsg &stopMsg)
{
    LOG_D(BMS_TAG_INSTALLER, "StopProcess");
    HITRACE_METER_NAME(HITRACE_TAG_APP, __PRETTY_FUNCTION__);
    if (!VerifyMsg(stopMsg)) {
        LOG_E(BMS_TAG_INSTALLER, "invalid msg");
        return ERR_INVALID_VALUE;
    }

    int32_t ret = 0;
    AppSpawnReqMsgHandle reqHandle = nullptr;

    ret = OpenConnection();
    if (ret != 0) {
        return ret;
    }

    ret = AppSpawnReqMsgCreate(static_cast<AppSpawnMsgType>(stopMsg.code), stopMsg.procName.c_str(), &reqHandle);
    if (ret != 0) {
        LOG_I(BMS_TAG_INSTALLER, "AppSpawnReqMsgCreate fail");
        return ret;
    }

    ret = AppspawnCreateDefaultMsg(stopMsg, reqHandle);
    if (ret != 0) {
        return ret; // create msg failed
    }

    LOG_I(BMS_TAG_INSTALLER, "AppSpawnClientSendMsg");
    AppSpawnResult result = {0};
    ret = AppSpawnClientSendMsg(handle_, reqHandle, &result);

    if (ret != 0) {
        LOG_I(BMS_TAG_INSTALLER, "BundleAppSpawnClient appspawn send msg fail");
        AppSpawnReqMsgFree(reqHandle);
    }
    return ret;
}
}  // namespace AppExecFwk
}  // namespace OHOS
