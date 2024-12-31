/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

#include "mock_app_control_manager.h"
#include "appexecfwk_errors.h"
#include "want.h"

using Want = OHOS::AAFwk::Want;

namespace OHOS {
namespace AppExecFwk {

ErrCode MockAppControlManager::DeleteAppRunningControlRule(const std::string &callingName, int32_t userId)
{
    return ERR_APPEXECFWK_INSTALL_EXISTED_PARAM_ERROR;
}

ErrCode MockAppControlManager::AddAppInstallControlRule(const std::string &callingName,
        const std::vector<std::string> &appIds, const std::string &controlRuleType, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::DeleteAppInstallControlRule(const std::string &callingName,
        const std::string &controlRuleType, const std::vector<std::string> &appIds, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::DeleteAppInstallControlRule(const std::string &callingName,
        const std::string &controlRuleType, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::GetAppInstallControlRule(const std::string &callingName,
        const std::string &controlRuleType, int32_t userId, std::vector<std::string> &appIds)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::AddAppRunningControlRule(const std::string &callingName,
        const std::vector<AppRunningControlRule> &controlRules, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::DeleteAppRunningControlRule(const std::string &callingName,
        const std::vector<AppRunningControlRule> &controlRules, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::GetAppRunningControlRule(const std::string &callingName,
        int32_t userId, std::vector<std::string> &appIds)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::GetAppRunningControlRule(const std::string &appId,
        int32_t userId, AppRunningControlRuleResult &controlRuleResult)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::SetDisposedStatus(const std::string &callingName,
        const std::string &appId, const Want& want, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::DeleteDisposedStatus(const std::string &callingName,
        const std::string &appId, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::GetDisposedStatus(const std::string &callingName,
        const std::string &appId, Want& want, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::SetDisposedRule(const std::string &callingName,
        const std::string &appId, const DisposedRule& rule, int32_t appIndex, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::GetDisposedRule(const std::string &callingName,
        const std::string &appId, DisposedRule& rule, int32_t appIndex, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::DeleteDisposedRule(const std::string &callingName,
        const std::string &appId, int32_t appIndex, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::DeleteAllDisposedRuleByBundle(const std::string &appId, int32_t appIndex, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::GetAbilityRunningControlRule(const std::string &bundleName, int32_t appIndex,
        int32_t userId, std::vector<DisposedRule>& disposedRules)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::SetUninstallDisposedRule(const std::string &callingName,
        const std::string &appIdentifier, const UninstallDisposedRule &rule, int32_t appIndex, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::DeleteUninstallDisposedRule(const std::string &callingName,
        const std::string &appIdentifier, int32_t appIndex, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockAppControlManager::GetUninstallDisposedRule(const std::string &appIdentifier, int32_t appIndex,
        int32_t userId, UninstallDisposedRule &rule)
{
    return ERR_OK;
}

ErrCode MockJumpInterceptorlManager::ConfirmAppJumpControlRule(const std::string &callerBundleName,
        const std::string &targetBundleName, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockJumpInterceptorlManager::AddAppJumpControlRule(const std::vector<AppJumpControlRule> &controlRules,
        int32_t userId)
{
    return ERR_OK;
}

ErrCode MockJumpInterceptorlManager::DeleteAppJumpControlRule(const std::vector<AppJumpControlRule> &controlRules,
        int32_t userId)
{
    return ERR_OK;
}

ErrCode MockJumpInterceptorlManager::DeleteRuleByCallerBundleName(const std::string &callerBundleName, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockJumpInterceptorlManager::DeleteRuleByTargetBundleName(const std::string &targetBundleName, int32_t userId)
{
    return ERR_OK;
}

ErrCode MockJumpInterceptorlManager::GetAppJumpControlRule(const std::string &callerBundleName,
        const std::string &targetBundleName, int32_t userId, AppJumpControlRule &controlRule)
{
    return ERR_OK;
}

bool MockJumpInterceptorlManager::SubscribeCommonEvent()
{
    return ERR_OK;
}
}  // namespace AppExecFwk
}  // namespace OHOS
