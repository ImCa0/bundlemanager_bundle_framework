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

#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <string>
#include <unistd.h>
#include <unordered_map>
#include <vector>

#include "app_log_wrapper.h"
#include "bundle_errors.h"
#include "bundle_mgr_client.h"
#include "bundle_mgr_interface.h"
#include "bundle_mgr_proxy.h"
#include "business_error_ani.h"
#include "common_fun_ani.h"
#include "common_func.h"
#include "ipc_skeleton.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const char* RESOURCE_NAME_OF_GET_BUNDLE_INSTALLER_SYNC = "GetBundleInstallerSync";
constexpr const char* INSTALL_PERMISSION =
    "ohos.permission.INSTALL_BUNDLE or "
    "ohos.permission.INSTALL_ENTERPRISE_BUNDLE or "
    "ohos.permission.INSTALL_ENTERPRISE_MDM_BUNDLE or "
    "ohos.permission.INSTALL_ENTERPRISE_NORMAL_BUNDLE or "
    "ohos.permission.INSTALL_INTERNALTESTING_BUNDLE";
constexpr uint8_t INSTALLER_METHOD_COUNTS = 11;
} // namespace
static bool g_isSystemApp = false;

static void Install([[maybe_unused]] ani_env* env, ani_object arrayObj, ani_object aniInstParam)
{
    APP_LOGI("Install");
}

static void Uninstall([[maybe_unused]] ani_env* env, ani_string bundleName, ani_object aniInstParam)
{
    APP_LOGI("Uninstall");
}

static void Recover([[maybe_unused]] ani_env* env, ani_string bundleName, ani_object aniInstParam)
{
    APP_LOGI("Recover");
}

static void UninstallByUninstallParam([[maybe_unused]] ani_env* env, ani_object aniUnInstParam)
{
    APP_LOGI("UninstallByUninstallParam");
}

static void UpdateBundleForSelf([[maybe_unused]] ani_env* env, ani_object arrayObj, ani_object aniInstParam)
{
    APP_LOGI("UpdateBundleForSelf");
}

static void UninstallUpdates([[maybe_unused]] ani_env* env, ani_string bundleName, ani_object aniInstParam)
{
    APP_LOGI("UninstallUpdates");
}

static void AddExtResource([[maybe_unused]] ani_env* env, ani_string bundleName, ani_object filePaths)
{
    APP_LOGI("AddExtResource");
}

static void RemoveExtResource([[maybe_unused]] ani_env* env, ani_string bundleName, ani_object moduleNames)
{
    APP_LOGI("RemoveExtResource");
}

static ani_double CreateAppClone([[maybe_unused]] ani_env* env, ani_string bundleName, ani_object aniCrtAppCloneParam)
{
    APP_LOGI("CreateAppClone");
    return (ani_double)0;
}

static void DestroyAppClone([[maybe_unused]] ani_env* env, ani_string bundleName, ani_double appIndex,
    ani_double userId)
{
    APP_LOGI("DestroyAppClone");
}

static void InstallPreexistingApp([[maybe_unused]] ani_env* env, ani_string bundleName, ani_double userId)
{
    APP_LOGI("InstallPreexistingApp");
}

static ani_object GetBundleInstallerSync([[maybe_unused]] ani_env* env)
{
    APP_LOGI("GetBundleInstallerSync");
    auto iBundleMgr = CommonFunc::GetBundleMgr();
    if (iBundleMgr == nullptr) {
        APP_LOGE("can not get iBundleMgr");
        return nullptr;
    }
    if (!g_isSystemApp && !iBundleMgr->VerifySystemApi(Constants::INVALID_API_VERSION)) {
        APP_LOGE("non-system app calling system api");
        BusinessErrorAni::ThrowParameterTypeError(env, ERROR_NOT_SYSTEM_APP,
            RESOURCE_NAME_OF_GET_BUNDLE_INSTALLER_SYNC, INSTALL_PERMISSION);
        return nullptr;
    }
    g_isSystemApp = true;
    ani_class installerClz = CommonFunAni::CreateClassByName(env,
        "L@ohos/bundle/installer/installer/BundleInstallerInner;");
    RETURN_NULL_IF_NULL(installerClz);
    return CommonFunAni::CreateNewObjectByClass(env, installerClz);
}
 
static void GetInstallerMethods(std::array<ani_native_function, INSTALLER_METHOD_COUNTS> &installerMethods)
{
    installerMethods = {
        ani_native_function { "installNative",
            "Lescompat/Array;L@ohos/bundle/installer/installer/InstallParam;:V",
            reinterpret_cast<void*>(Install) },
        ani_native_function { "uninstallNative",
            "Lstd/core/String;L@ohos/bundle/installer/installer/InstallParam;:V",
            reinterpret_cast<void*>(Uninstall) },
        ani_native_function { "recoverNative",
            "Lstd/core/String;L@ohos/bundle/installer/installer/InstallParam;:V",
            reinterpret_cast<void*>(Recover) },
        ani_native_function { "uninstallByOwnParam",
            "L@ohos/bundle/installer/installer/UninstallParam;:V",
            reinterpret_cast<void*>(UninstallByUninstallParam) },
        ani_native_function { "updateBundleForSelfNative",
            "Lescompat/Array;L@ohos/bundle/installer/installer/InstallParam;:V",
            reinterpret_cast<void*>(UpdateBundleForSelf) },
        ani_native_function { "uninstallUpdatesNative",
            "Lstd/core/String;L@ohos/bundle/installer/installer/InstallParam;:V",
            reinterpret_cast<void*>(UninstallUpdates) },
        ani_native_function { "addExtResourceNative",
            "Lstd/core/String;Lescompat/Array;:V",
            reinterpret_cast<void*>(AddExtResource) },
        ani_native_function { "removeExtResourceNative",
            "Lstd/core/String;Lescompat/Array;:V",
            reinterpret_cast<void*>(RemoveExtResource) },
        ani_native_function { "createAppCloneNative",
            "Lstd/core/String;L@ohos/bundle/installer/installer/CreateAppCloneParam;:D",
            reinterpret_cast<void*>(CreateAppClone) },
        ani_native_function { "destroyAppCloneNative",
            "Lstd/core/String;DD:V",
            reinterpret_cast<void*>(DestroyAppClone) },
        ani_native_function { "installPreexistingAppNative",
            "Lstd/core/String;D:V",
            reinterpret_cast<void*>(InstallPreexistingApp) },
    };
}
 
extern "C" {
ANI_EXPORT ani_status ANI_Constructor(ani_vm* vm, uint32_t* result)
{
    APP_LOGI("bundle_installer ANI_Constructor called");
    ani_env* env;
    ani_status res = vm->GetEnv(ANI_VERSION_1, &env);
    RETURN_ANI_STATUS_IF_NOT_OK(res, "Unsupported ANI_VERSION_1");
    static const char* nsName = "L@ohos/bundle/installer/installer;";
    ani_namespace kitNs;
    res = env->FindNamespace(nsName, &kitNs);
    RETURN_ANI_STATUS_IF_NOT_OK(res, "Not found nameSpace L@ohos/bundle/installer/installer;");
    std::array methods = {
        ani_native_function { "getBundleInstallerSync", ":L@ohos/bundle/installer/installer/BundleInstaller;",
            reinterpret_cast<void*>(GetBundleInstallerSync) },
    };
    res = env->Namespace_BindNativeFunctions(kitNs, methods.data(), methods.size());
    RETURN_ANI_STATUS_IF_NOT_OK(res, "Cannot bind native methods");
    APP_LOGI("BundleInstaller class binding..");
    static const char* clsName = "L@ohos/bundle/installer/installer/BundleInstallerInner;";
    ani_class installerClz;
    res = env->FindClass(clsName, &installerClz);
    RETURN_ANI_STATUS_IF_NOT_OK(res, "Not found clsName");
    std::array<ani_native_function, INSTALLER_METHOD_COUNTS> installerMethods;
    GetInstallerMethods(installerMethods);
    res = env->Class_BindNativeMethods(installerClz, installerMethods.data(), installerMethods.size());
    RETURN_ANI_STATUS_IF_NOT_OK(res, "Cannot bind native methods to clsName");
    *result = ANI_VERSION_1;
    APP_LOGI("bundle_installer ANI_Constructor finished");
    return ANI_OK;
}
}

} // namespace AppExecFwk
} // namespace OHOS
 