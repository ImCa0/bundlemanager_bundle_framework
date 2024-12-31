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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_TEST_MOCK_INCLUDE_MOCK_APP_CONTROL_MANAGER_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_TEST_MOCK_INCLUDE_MOCK_APP_CONTROL_MANAGER_H

#include "app_control_manager_db_interface.h"
#include "app_jump_interceptor_manager_db_interface.h"


namespace OHOS {
namespace AppExecFwk {
class MockAppControlManager: public IAppControlManagerDb {
public:
    MockAppControlManager() = default;
    virtual ~MockAppControlManager() = default;

    virtual ErrCode DeleteAppRunningControlRule(const std::string &callingName, int32_t userId) override;
    virtual ErrCode AddAppInstallControlRule(const std::string &callingName, const std::vector<std::string> &appIds,
        const std::string &controlRuleType, int32_t userId) override;
    virtual ErrCode DeleteAppInstallControlRule(const std::string &callingName, const std::string &controlRuleType,
        const std::vector<std::string> &appIds, int32_t userId) override;
    virtual ErrCode DeleteAppInstallControlRule(const std::string &callingName, const std::string &controlRuleType,
        int32_t userId) override;
    virtual ErrCode GetAppInstallControlRule(const std::string &callingName,
        const std::string &controlRuleType, int32_t userId, std::vector<std::string> &appIds) override;
    virtual ErrCode AddAppRunningControlRule(const std::string &callingName,
        const std::vector<AppRunningControlRule> &controlRules, int32_t userId) override;
    virtual ErrCode DeleteAppRunningControlRule(const std::string &callingName,
        const std::vector<AppRunningControlRule> &controlRules, int32_t userId) override;
    virtual ErrCode GetAppRunningControlRule(const std::string &callingName,
        int32_t userId, std::vector<std::string> &appIds) override;
    virtual ErrCode GetAppRunningControlRule(const std::string &appId,
        int32_t userId, AppRunningControlRuleResult &controlRuleResult) override;
    virtual ErrCode SetDisposedStatus(const std::string &callingName,
        const std::string &appId, const Want& want, int32_t userId) override;
    virtual ErrCode DeleteDisposedStatus(const std::string &callingName,
        const std::string &appId, int32_t userId) override;
    virtual ErrCode GetDisposedStatus(const std::string &callingName,
        const std::string &appId, Want& want, int32_t userId) override;
    virtual ErrCode SetDisposedRule(const std::string &callingName,
        const std::string &appId, const DisposedRule& rule, int32_t appIndex, int32_t userId) override;
    virtual ErrCode GetDisposedRule(const std::string &callingName,
        const std::string &appId, DisposedRule& rule, int32_t appIndex, int32_t userId) override;
    virtual ErrCode DeleteDisposedRule(const std::string &callingName,
        const std::string &appId, int32_t appIndex, int32_t userId) override;
    virtual ErrCode DeleteAllDisposedRuleByBundle(const std::string &appId, int32_t appIndex, int32_t userId) override;
    virtual ErrCode GetAbilityRunningControlRule(const std::string &bundleName, int32_t appIndex, int32_t userId,
        std::vector<DisposedRule>& disposedRules) override;
    virtual ErrCode SetUninstallDisposedRule(const std::string &callingName, const std::string &appIdentifier,
        const UninstallDisposedRule &rule, int32_t appIndex, int32_t userId) override;
    virtual ErrCode DeleteUninstallDisposedRule(const std::string &callingName, const std::string &appIdentifier,
        int32_t appIndex, int32_t userId) override;
    virtual ErrCode GetUninstallDisposedRule(const std::string &appIdentifier, int32_t appIndex,
        int32_t userId, UninstallDisposedRule &rule) override;
};

class MockJumpInterceptorlManager: public IAppJumpInterceptorlManagerDb {
public:
    MockJumpInterceptorlManager() = default;
    virtual ~MockJumpInterceptorlManager() = default;

    virtual ErrCode ConfirmAppJumpControlRule(const std::string &callerBundleName,
        const std::string &targetBundleName, int32_t userId) override;
    virtual ErrCode AddAppJumpControlRule(const std::vector<AppJumpControlRule> &controlRules, int32_t userId) override;
    virtual ErrCode DeleteAppJumpControlRule(const std::vector<AppJumpControlRule> &controlRules,
        int32_t userId) override;
    virtual ErrCode DeleteRuleByCallerBundleName(const std::string &callerBundleName, int32_t userId) override;
    virtual ErrCode DeleteRuleByTargetBundleName(const std::string &targetBundleName, int32_t userId) override;
    virtual ErrCode GetAppJumpControlRule(const std::string &callerBundleName, const std::string &targetBundleName,
        int32_t userId, AppJumpControlRule &controlRule) override;
    virtual bool SubscribeCommonEvent() override;
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_TEST_MOCK_INCLUDE_MOCK_APP_CONTROL_MANAGER_H