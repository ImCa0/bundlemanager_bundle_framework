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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_APP_SPAWN_CLIENT_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_APP_SPAWN_CLIENT_H

#include <array>
#include <memory>
#include <string>
#include <unistd.h>

#include "appexecfwk_errors.h"
#include "appspawn.h"

namespace OHOS {
namespace AppExecFwk {
enum class SpawnConnectionState { STATE_NOT_CONNECT, STATE_CONNECTED, STATE_CONNECT_FAILED };
const int32_t MAX_PROC_NAME_LEN = 256;
struct AppSpawnstopMsg {
    std::string procName;
    std::string bundleName;
    int32_t code = 0; // 0: default, MSG_APP_SPAWN; 1: MSG_SPAWN_NATIVE_PROCESS; 2: MSG_GET_RENDER_TERMINATION_STATUS
    int32_t bundleIndex;   // when dlp launch another app used, default is 0
};

class BundleAppSpawnClient {
public:
    /**
     * Constructor by service name
     */
    explicit BundleAppSpawnClient(const char* serviceName);

    /**
     * Destructor
     */
    virtual ~BundleAppSpawnClient();

    /**
     * Try connect to appSpawn.
     */
    ErrCode OpenConnection();

    /**
     * Close the connect of appspawn.
     */
    void CloseConnection();
    
    /**
     * Return the connect state.
     */
    SpawnConnectionState QueryConnectionState() const;

    /**
     * Return the client handle.
     */
    AppSpawnClientHandle GetAppSpawnClientHandle() const;
    /**
     * Check if the application is in debug mode and if the device is in developer mode.
     */

    bool CheckDebugAppInDeveloperMode(bool isDebugApp);

    /**
     * Create default appspawn msg.
     *
     * @param startMsg, request message.
     * @param reqHandle, handle for request message
     */
    int32_t AppspawnCreateDefaultMsg(const AppSpawnstopMsg &stopMsg, AppSpawnReqMsgHandle reqHandle);

    /**
     * Verify startMsg.
     *
     * @param startMsg, request message.
     */
    bool VerifyMsg(const AppSpawnstopMsg &stopMsg);

    /**
     * BundleAppSpawnClient core function, Start request to appSpawn.
     *
     * @param startMsg, request message.
     */
    virtual int32_t StopProcess(const AppSpawnstopMsg &stopMsg);

private:
    std::string serviceName_ = APPSPAWN_SERVER_NAME;
    AppSpawnClientHandle handle_ = nullptr;
    SpawnConnectionState state_ = SpawnConnectionState::STATE_NOT_CONNECT;
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_APP_SPAWN_CLIENT_H