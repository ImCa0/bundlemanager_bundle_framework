/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "shortcut_clone_mgr.h"

#include "app_log_wrapper.h"
#include <fcntl.h>
#include <fstream>
#include "shortcut_clone_service.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/sendfile.h>
#include <unistd.h>

namespace OHOS {
namespace AppExecFwk {

ShortcutCloneMgr::ShortcutCloneMgr() {}

ShortcutCloneMgr::~ShortcutCloneMgr() {}

ShortcutCloneMgr& ShortcutCloneMgr::GetInstance()
{
    static ShortcutCloneMgr shortcutCloneManager;
    return shortcutCloneManager;
}

int32_t ShortcutCloneMgr::OnBackup(MessageParcel& data, MessageParcel& reply)
{
    nlohmann::json backupJson = nlohmann::json::array();
    auto service = ShortcutCloneService::GetInstance();
    service.OnBackup(backupJson);
    if (SaveToFile(backupJson.dump()) != ERR_OK) {
        APP_LOGE("Save backup config failed");
        return ERR_SHORTCUT_MANAGER_INTERNAL_ERROR;
    }

    FILE* filePtr = fopen(BACKUP_FILE_PATH, "re");
    if (filePtr == nullptr) {
        APP_LOGE("Open backup file failed");
        return ERR_SHORTCUT_MANAGER_INTERNAL_ERROR;
    }
    int fd = fileno(filePtr);
    if (!reply.WriteInt32(fd)) {
        fclose(filePtr);
        APP_LOGE("Write file descriptor failed");
        return ERR_SHORTCUT_MANAGER_INTERNAL_ERROR;
    }
    return ERR_OK;
}

int32_t ShortcutCloneMgr::OnRestore(MessageParcel& data, MessageParcel& reply)
{
    int32_t fd = data.ReadInt32();
    if (fd < 0) {
        return ERR_SHORTCUT_MANAGER_INTERNAL_ERROR;
    }
    std::string config;
    if (LoadFromFile(fd, config) != ERR_OK) {
        return ERR_SHORTCUT_MANAGER_INTERNAL_ERROR;
    }

    CleanBackupFiles();
    if (config.empty() || !nlohmann::json::accept(config)) {
        APP_LOGE("Invalid JSON format");
        return ERR_SHORTCUT_MANAGER_INTERNAL_ERROR;
    }
    auto json = nlohmann::json::parse(config, nullptr, false);
    if (json.is_null()) {
        APP_LOGE("Invalid JSON structure");
        return ERR_SHORTCUT_MANAGER_INTERNAL_ERROR;
    }
    auto service = ShortcutCloneService::GetInstance();
    service.OnRestore(json);
    return ERR_OK;
}

ErrCode ShortcutCloneMgr::SaveToFile(const std::string& config)
{
    CleanBackupFiles();
    FILE* fp = fopen(BACKUP_FILE_PATH, "w");
    if (!fp) {
        APP_LOGE("Save config file: %{public}s, fopen() failed", BACKUP_FILE_PATH);
        return ERR_SHORTCUT_MANAGER_INTERNAL_ERROR;
    }
    int ret = static_cast<int>(fwrite(config.c_str(), 1, config.length(), fp));
    if (ret != (int)config.length()) {
        APP_LOGE("Save config file: %{public}s, fwrite %{public}d failed", BACKUP_FILE_PATH, ret);
    }
    fflush(fp);
    fsync(fileno(fp));
    fclose(fp);
    APP_LOGI("Save config file %{public}zu", config.size());
    return ERR_OK;
}

void ShortcutCloneMgr::CleanBackupFiles()
{
    remove(BACKUP_FILE_PATH);
}

ErrCode ShortcutCloneMgr::LoadFromFile(int32_t fd, std::string& config)
{
    struct stat statBuf;
    if (fstat(fd, &statBuf) < 0) {
        APP_LOGE("Fstat failed, errno: %{public}d", errno);
        return ERR_SHORTCUT_MANAGER_INTERNAL_ERROR;
    }
    config.resize(statBuf.st_size);
    if (read(fd, config.data(), statBuf.st_size) != statBuf.st_size) {
        APP_LOGE("Read file failed");
        return ERR_SHORTCUT_MANAGER_INTERNAL_ERROR;
    }
    return ERR_OK;
}
}  // namespace AppExecFwk
}  // namespace OHOS