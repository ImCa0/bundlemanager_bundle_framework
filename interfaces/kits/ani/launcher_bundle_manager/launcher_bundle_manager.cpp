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


#include <string>

#include "ability_manager_client.h"
#include "ani.h"
#include "app_log_wrapper.h"
#include "common_fun_ani.h"
#include "js_launcher_service.h"
#include "launcher_ability_info.h"
#include "shortcut_info.h"
#include "start_options.h"
#include "ipc_skeleton.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
constexpr int32_t EMPTY_USER_ID = -500;
}
static void startShortcutSync([[maybe_unused]] ani_env *env, ani_object aniShortcutInfo)
{
    ShortcutInfo shortcutInfo;
    if (!CommonFunAni::ParseShortcutInfo(env, aniShortcutInfo, shortcutInfo)) {
        APP_LOGE("ParseShortcutInfo error");
        return;
    }

    AAFwk::StartOptions startOptions;
    AAFwk::Want want;
    ElementName element;
    if (!shortcutInfo.intents.empty()) {
        element.SetBundleName(shortcutInfo.intents[0].targetBundle);
        element.SetModuleName(shortcutInfo.intents[0].targetModule);
        element.SetAbilityName(shortcutInfo.intents[0].targetClass);
    }
    want.SetElement(element);
    if (!shortcutInfo.intents.empty() && !shortcutInfo.intents[0].parameters.empty()) {
        std::for_each(shortcutInfo.intents[0].parameters.begin(), shortcutInfo.intents[0].parameters.end(),
            [&want](const auto &item) { want.SetParam(item.first, item.second); });
    }
    want.SetParam(AAFwk::Want::PARAM_APP_CLONE_INDEX_KEY, shortcutInfo.appIndex);
    auto abilityManagerClient = AAFwk::AbilityManagerClient::GetInstance();
    if (abilityManagerClient == nullptr) {
        APP_LOGI("abilityManagerClient is nullptr");
        return;
    }
    auto result = abilityManagerClient->StartShortcut(want, startOptions);
    APP_LOGD("StartShortcut result : %{public}d", result);
}

static ani_object getShortcutInfoSync([[maybe_unused]] ani_env *env, ani_string aniBundleName, ani_int userId)
{
    std::string bundleName = CommonFunAni::AniStrToString(env, aniBundleName);
    if (bundleName.empty()) {
        APP_LOGE("BundleName is empty");
        return nullptr;
    }
    if (userId == EMPTY_USER_ID) {
        userId = IPCSkeleton::GetCallingUid() / Constants::BASE_USER_RANGE;
    }
    auto launcherService = JSLauncherService::GetLauncherService();
    if (launcherService == nullptr) {
        APP_LOGE("launcherService is nullptr");
        return nullptr;
    }
    std::vector<ShortcutInfo> shortcutInfos;
    ErrCode ret = launcherService->GetShortcutInfoV9(bundleName, shortcutInfos, userId);
    if (ret != ERR_OK) {
        APP_LOGE("failed, ret %{public}d", ret);
        return nullptr;
    }
    APP_LOGD("get short cut info size: %{public}d", static_cast<int32_t>(shortcutInfos.size()));
    ani_object arrayShortcutInfos =
        CommonFunAni::ConvertAniArray(env, shortcutInfos, CommonFunAni::ConvertShortcutInfo);
    if (arrayShortcutInfos == nullptr) {
        APP_LOGE("ConvertAniArray failed");
        return nullptr;
    }
    return arrayShortcutInfos;
}

extern "C" {
ANI_EXPORT ani_status ANI_Constructor(ani_vm* vm, uint32_t* result)
{
    APP_LOGI("ANI_Constructor called");
    ani_env* env;
    if (vm->GetEnv(ANI_VERSION_1, &env) != ANI_OK) {
        APP_LOGE("Unsupported ANI_VERSION_1");
        return (ani_status)9;
    }

    static const char* nsName = "L@ohos/bundle/launcherBundleManager/launcherBundleManager;";
    ani_namespace kitNs;
    if (env->FindNamespace(nsName, &kitNs) != ANI_OK) {
        APP_LOGE("Not found nameSpace name: %{public}s", nsName);
        return (ani_status)2;
    }

    std::array methods = {
        ani_native_function {
            "startShortcutSync",
            "LShortcutInfo/ShortcutInfo;:V",
            reinterpret_cast<void*>(startShortcutSync)
        },
        ani_native_function {
            "getShortcutInfoSync",
            "Lstd/core/String;I:Lescompat/Array;",
            reinterpret_cast<void*>(getShortcutInfoSync)
        },
    };

    if (env->Namespace_BindNativeFunctions(kitNs, methods.data(), methods.size()) != ANI_OK) {
        APP_LOGE("Cannot bind native methods to %{public}s", nsName);
        return (ani_status)3;
    };

    *result = ANI_VERSION_1;
    APP_LOGI("ANI_Constructor finished");
    return ANI_OK;
}
} // extern "C"
} // namespace AppExecFwk
} // namespace OHOS