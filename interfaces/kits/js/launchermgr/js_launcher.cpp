/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "app_log_wrapper.h"
#include "bundle_status_callback.h"
#include "js_launcher_mgr.h"
#include "js_runtime_utils.h"
#include "launcher_service.h"
#include "napi/native_api.h"
#include "napi/native_node_api.h"

using namespace OHOS;
using namespace OHOS::AppExecFwk;
using namespace OHOS::AbilityRuntime;
namespace {
const std::string REGISTERCALLBACK = "BundleStatusChange";
const std::string UNREGISTERCALLBACK = "BundleStatusChange";
constexpr size_t ARGS_SIZE_ONE = 1;
constexpr size_t ARGS_SIZE_THREE = 3;
constexpr int32_t NAPI_RETURN_ZERO = 0;
constexpr int32_t OPERATION_SUCESS = 0;
constexpr int32_t OPERATION_FAILED = 1;
constexpr int32_t OPERATION_TYPE_MIAMATCH = 2;
constexpr int32_t INDEX_ONE = 1;
constexpr int32_t INDEX_TWO = 2;
constexpr int32_t INDEX_THREE = 3;
constexpr int32_t NAPI_RETURN_ONE = 1;
}

struct AsyncHandleBundleContext {
    napi_env env = nullptr;
    napi_async_work asyncWork = nullptr;
    napi_deferred deferred = nullptr;
    napi_ref callbackRef = 0;
    OHOS::sptr<BundleStatusCallback> bundleStatusCallback = nullptr;
    std::vector<OHOS::AppExecFwk::LauncherAbilityInfo> launcherAbilityInfos;
    std::vector<OHOS::AppExecFwk::ShortcutInfo> shortcutInfos;
    std::string bundleName;
    int32_t userId = 0;
    bool ret = false;
    uint32_t err = 0;
    std::string message;
};

class JsLauncher {
public:
    JsLauncher() = default;
    ~JsLauncher() = default;

    static void Finalizer(NativeEngine *engine, void *data, void *hint);

    static NativeValue* CreateModuleInfo(NativeEngine &engine, const ModuleInfo &modInfo);
    static NativeValue* CreateModuleInfos(NativeEngine &engine, const std::vector<ModuleInfo> &moduleInfos);
    static NativeValue* CreateApplicationInfo(NativeEngine &engine, const ApplicationInfo &appInfo);
    static NativeValue* CreateElementName(NativeEngine &engine, const ElementName &elementName);
    static NativeValue* CreateLauncherAbilityInfo(NativeEngine &engine, const LauncherAbilityInfo &info);
    static NativeValue* CreateLauncherAbilityInfos(NativeEngine &engine,
        const std::vector<LauncherAbilityInfo> &infos);
    static NativeValue* CreateShortcutIntent(NativeEngine &engine, const ShortcutIntent &intent);
    static NativeValue* CreateShortcutIntentArray(NativeEngine &engine,
        const std::vector<ShortcutIntent> &intents);
    static NativeValue* CreateShortcutInfo(NativeEngine &engine, const ShortcutInfo &info);
    static NativeValue* CreateShortcutInfoArray(NativeEngine &engine,
        const std::vector<ShortcutInfo> &infos);
    static NativeValue* GetShortcutInfos(NativeEngine *engine, NativeCallbackInfo *info);
    static NativeValue* GetAllLauncherAbilityInfos(NativeEngine *engine, NativeCallbackInfo *info);

private:
    NativeValue* OnGetShortcutInfos(NativeEngine &engine, NativeCallbackInfo &info);
    NativeValue* OnGetAllLauncherAbilityInfos(NativeEngine &engine, NativeCallbackInfo &info);
};

void JsLauncher::Finalizer(NativeEngine *engine, void *data, void *hint)
{
    APP_LOGI("JsLauncher::Finalizer is called");
    std::unique_ptr<JsLauncher>(static_cast<JsLauncher*>(data));
}

NativeValue* JsLauncher::CreateShortcutIntent(NativeEngine &engine, const ShortcutIntent &intent)
{
    APP_LOGD("called CreateShortcutIntent");
    auto objContext = engine.CreateObject();
    if (objContext == nullptr) {
        APP_LOGE("CreateObject failed");
        return engine.CreateUndefined();
    }
    auto object = ConvertNativeValueTo<NativeObject>(objContext);
    if (object == nullptr) {
        APP_LOGE("ConvertNativeValueTo object failed");
        return engine.CreateUndefined();
    }

    object->SetProperty("targetBundle", CreateJsValue(engine, intent.targetBundle));
    object->SetProperty("targetModule", CreateJsValue(engine, intent.targetModule));
    object->SetProperty("targetClass", CreateJsValue(engine, intent.targetClass));

    return objContext;
}

NativeValue* JsLauncher::CreateShortcutIntentArray(NativeEngine &engine,
    const std::vector<ShortcutIntent> &intents)
{
    APP_LOGE("call CreateShortcutIntentArray");
    NativeValue* arrayValue = engine.CreateArray(intents.size());
    NativeArray* array = ConvertNativeValueTo<NativeArray>(arrayValue);
    uint32_t index = 0;
    for (const auto &intent : intents) {
        array->SetElement(index++, CreateShortcutIntent(engine, intent));
    }
    return arrayValue;
}

NativeValue* JsLauncher::CreateShortcutInfo(NativeEngine &engine, const ShortcutInfo &info)
{
    APP_LOGD("called CreateShorcutInfo");
    auto objContext = engine.CreateObject();
    if (objContext == nullptr) {
        APP_LOGE("CreateObject failed");
        return engine.CreateUndefined();
    }
    auto object = ConvertNativeValueTo<NativeObject>(objContext);
    if (object == nullptr) {
        APP_LOGE("ConvertNativeValueTo object failed");
        return engine.CreateUndefined();
    }

    object->SetProperty("id", CreateJsValue(engine, info.id));
    object->SetProperty("bundleName", CreateJsValue(engine, info.bundleName));
    object->SetProperty("moduleName", CreateJsValue(engine, info.moduleName));
    object->SetProperty("hostAbility", CreateJsValue(engine, info.hostAbility));
    object->SetProperty("icon", CreateJsValue(engine, info.icon));
    object->SetProperty("iconId", CreateJsValue(engine, info.iconId));
    object->SetProperty("label", CreateJsValue(engine, info.label));
    object->SetProperty("labelId", CreateJsValue(engine, info.labelId));
    object->SetProperty("disableMessage", CreateJsValue(engine, info.disableMessage));
    object->SetProperty("wants", CreateShortcutIntentArray(engine, info.intents));
    object->SetProperty("isStatic", CreateJsValue(engine, info.isStatic));
    object->SetProperty("isHomeShortcut", CreateJsValue(engine, info.isHomeShortcut));
    object->SetProperty("isEnabled", CreateJsValue(engine, info.isEnables));

    return objContext;
}

NativeValue* JsLauncher::CreateShortcutInfoArray(NativeEngine &engine,
    const std::vector<ShortcutInfo> &infos)
{
    APP_LOGD("call CreateShortcutInfoArray");
    NativeValue* arrayValue = engine.CreateArray(infos.size());
    NativeArray* array = ConvertNativeValueTo<NativeArray>(arrayValue);
    uint32_t index = 0;
    for (const auto &info : infos) {
        array->SetElement(index++, CreateShortcutInfo(engine, info));
    }
    return arrayValue;
}

NativeValue* JsLauncher::CreateModuleInfo(NativeEngine &engine, const ModuleInfo &modInfo)
{
    auto objContext = engine.CreateObject();
    if (objContext == nullptr) {
        APP_LOGE("CreateObject failed");
        return engine.CreateUndefined();
    }
    auto object = ConvertNativeValueTo<NativeObject>(objContext);
    if (object == nullptr) {
        APP_LOGE("ConvertNativeValueTo object failed");
        return engine.CreateUndefined();
    }
    object->SetProperty("moduleName", CreateJsValue(engine, modInfo.moduleName));
    object->SetProperty("moduleSourceDir", CreateJsValue(engine, modInfo.moduleSourceDir));
    return objContext;
}

NativeValue* JsLauncher::CreateModuleInfos(NativeEngine &engine, const std::vector<ModuleInfo> &moduleInfos)
{
    NativeValue *arrayValue = engine.CreateArray(moduleInfos.size());
    NativeArray *array = ConvertNativeValueTo<NativeArray>(arrayValue);
    for (uint32_t i = 0; i < moduleInfos.size(); i++) {
        array->SetElement(i, CreateModuleInfo(engine, moduleInfos.at(i)));
    }
    return arrayValue;
}

NativeValue* JsLauncher::CreateApplicationInfo(NativeEngine &engine, const ApplicationInfo &appInfo)
{
    APP_LOGD("called CreateApplicationInfo");
    auto objContext = engine.CreateObject();
    if (objContext == nullptr) {
        APP_LOGE("CreateObject failed");
        return engine.CreateUndefined();
    }
    auto object = ConvertNativeValueTo<NativeObject>(objContext);
    if (object == nullptr) {
        APP_LOGE("ConvertNativeValueTo object failed");
        return engine.CreateUndefined();
    }
    object->SetProperty("name", CreateJsValue(engine, appInfo.name));
    object->SetProperty("description", CreateJsValue(engine, appInfo.description));
    object->SetProperty("descriptionId", CreateJsValue(engine, appInfo.descriptionId));
    object->SetProperty("systemApp", CreateJsValue(engine, appInfo.isSystemApp));
    object->SetProperty("enabled", CreateJsValue(engine, appInfo.enabled));
    object->SetProperty("removable", CreateJsValue(engine, appInfo.removable));
    object->SetProperty("label", CreateJsValue(engine, appInfo.label));
    object->SetProperty("labelId", CreateJsValue(engine, appInfo.labelId));
    object->SetProperty("icon", CreateJsValue(engine, appInfo.iconPath));
    object->SetProperty("iconId", CreateJsValue(engine, appInfo.iconId));
    object->SetProperty("supportedModes", CreateJsValue(engine, appInfo.supportedModes));
    object->SetProperty("process", CreateJsValue(engine, appInfo.process));
    object->SetProperty("icon", CreateJsValue(engine, appInfo.iconPath));
    object->SetProperty("moduleSourceDirs", CreateNativeArray(engine, appInfo.moduleSourceDirs));
    object->SetProperty("permissions", CreateNativeArray(engine, appInfo.permissions));
    object->SetProperty("moduleInfos", CreateModuleInfos(engine, appInfo.moduleInfos));
    object->SetProperty("entryDir", CreateJsValue(engine, appInfo.entryDir));
    object->SetProperty("flags", CreateJsValue(engine, appInfo.flags));
    return objContext;
}

NativeValue* JsLauncher::CreateElementName(NativeEngine &engine,
    const ElementName &elementName)
{
    APP_LOGD("called CreateElementName");
    auto objContext = engine.CreateObject();
    if (objContext == nullptr) {
        APP_LOGE("CreateObject failed");
        return engine.CreateUndefined();
    }
    auto object = ConvertNativeValueTo<NativeObject>(objContext);
    if (object == nullptr) {
        APP_LOGE("ConvertNativeValueTo object failed");
        return engine.CreateUndefined();
    }
    object->SetProperty("deviceId", CreateJsValue(engine, elementName.GetDeviceID()));
    object->SetProperty("bundleName", CreateJsValue(engine, elementName.GetBundleName()));
    object->SetProperty("moduleName", CreateJsValue(engine, elementName.GetModuleName()));
    object->SetProperty("abilityName", CreateJsValue(engine, elementName.GetAbilityName()));
    return objContext;
}

NativeValue* JsLauncher::CreateLauncherAbilityInfo(NativeEngine &engine, const LauncherAbilityInfo &info)
{
    APP_LOGD("called CreateLauncherAbilityInfo");
    auto objContext = engine.CreateObject();
    if (objContext == nullptr) {
        APP_LOGE("CreateObject failed");
        return engine.CreateUndefined();
    }
    auto object = ConvertNativeValueTo<NativeObject>(objContext);
    if (object == nullptr) {
        APP_LOGE("ConvertNativeValueTo object failed");
        return engine.CreateUndefined();
    }
    object->SetProperty("labelId", CreateJsValue(engine, info.labelId));
    object->SetProperty("iconId", CreateJsValue(engine, info.iconId));
    object->SetProperty("userId", CreateJsValue(engine, info.userId));
    object->SetProperty("installTime", CreateJsValue(engine, info.installTime));
    object->SetProperty("elementName", CreateElementName(engine, info.elementName));
    object->SetProperty("applicationInfo", CreateApplicationInfo(engine, info.applicationInfo));
    return objContext;
}

NativeValue* JsLauncher::CreateLauncherAbilityInfos(NativeEngine &engine,
    const std::vector<LauncherAbilityInfo> &infos)
{
    APP_LOGE("call CreateLauncherAbilityInfos");
    NativeValue* arrayValue = engine.CreateArray(infos.size());
    NativeArray* array = ConvertNativeValueTo<NativeArray>(arrayValue);
    uint32_t index = 0;
    for (const auto &info : infos) {
        array->SetElement(index++, CreateLauncherAbilityInfo(engine, info));
    }
    return arrayValue;
}


static OHOS::sptr<OHOS::AppExecFwk::LauncherService> GetLauncherService()
{
    return OHOS::AppExecFwk::JSLauncherMgr::GetLauncherService();
}

static void ParseString(napi_env env, napi_value value, std::string& result)
{
    size_t size = 0;

    if (napi_get_value_string_utf8(env, value, nullptr, NAPI_RETURN_ZERO, &size) != napi_ok) {
        APP_LOGE("can not get string size");
        return;
    }

    result.reserve(size + NAPI_RETURN_ONE);
    result.resize(size);
    if (napi_get_value_string_utf8(env, value, result.data(), (size + NAPI_RETURN_ONE), &size) != napi_ok) {
        APP_LOGE("can not get string value");
        return;
    }
}

static bool ParseBundleStatusCallback(napi_env env,
    OHOS::sptr<BundleStatusCallback>& bundleStatusCallback, napi_value args)
{
    APP_LOGD("parse bundleStatusCallback begin");
    napi_status status;
    napi_valuetype valueType;
    NAPI_CALL_BASE(env, napi_typeof(env, args, &valueType), false);
    if (valueType != napi_object) {
        APP_LOGE("param type mismatch!");
        return false;
    }

    // parse added callback
    napi_ref addCallback = nullptr;
    napi_value addValue = nullptr;
    status = napi_get_named_property(env, args, "add", &addValue);
    NAPI_ASSERT_BASE(env, status == napi_ok, "property name incorrect!", false);
    napi_typeof(env, addValue, &valueType);
    if (valueType != napi_function) {
        APP_LOGE("add param type mismatch!");
        return false;
    }
    napi_create_reference(env, addValue, NAPI_RETURN_ONE, &addCallback);

    // parse updated callback
    napi_ref updateCallback = nullptr;
    napi_value updateValue = nullptr;
    status = napi_get_named_property(env, args, "update", &updateValue);
    NAPI_ASSERT_BASE(env, status == napi_ok, "property name incorrect!", false);
    napi_typeof(env, updateValue, &valueType);
    if (valueType != napi_function) {
        APP_LOGE("update param type mismatch!");
        return false;
    }
    napi_create_reference(env, updateValue, NAPI_RETURN_ONE, &updateCallback);

    // parse remove callback
    napi_ref removeCallback = nullptr;
    napi_value removeValue = nullptr;
    status = napi_get_named_property(env, args, "remove", &removeValue);
    NAPI_ASSERT_BASE(env, status == napi_ok, "property name incorrect!", false);
    napi_typeof(env, removeValue, &valueType);
    if (valueType != napi_function) {
        APP_LOGE("remove param type mismatch!");
        return false;
    }
    napi_create_reference(env, removeValue, NAPI_RETURN_ONE, &removeCallback);

    bundleStatusCallback = new BundleStatusCallback(env, addCallback, updateCallback, removeCallback);
    APP_LOGD("parse bundleStatusCallback end");
    return true;
}

static void ConvertApplicationInfo(napi_env env, napi_value objAppInfo,
    const OHOS::AppExecFwk::ApplicationInfo &appInfo)
{
    napi_value nName;
    NAPI_CALL_RETURN_VOID(env, napi_create_string_utf8(env, appInfo.name.c_str(), NAPI_AUTO_LENGTH, &nName));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "name", nName));

    napi_value nDescription;
    NAPI_CALL_RETURN_VOID(
        env, napi_create_string_utf8(env, appInfo.description.c_str(), NAPI_AUTO_LENGTH, &nDescription));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "description", nDescription));

    napi_value nDescriptionId;
    NAPI_CALL_RETURN_VOID(env, napi_create_int32(env, appInfo.descriptionId, &nDescriptionId));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "descriptionId", nDescriptionId));

    napi_value nIsSystemApp;
    NAPI_CALL_RETURN_VOID(env, napi_get_boolean(env, appInfo.isSystemApp, &nIsSystemApp));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "systemApp", nIsSystemApp));

    napi_value nEnabled;
    NAPI_CALL_RETURN_VOID(env, napi_get_boolean(env, appInfo.enabled, &nEnabled));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "enabled", nEnabled));

    napi_value nRemovable;
    NAPI_CALL_RETURN_VOID(env, napi_get_boolean(env, appInfo.removable, &nRemovable));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "removable", nRemovable));

    napi_value nLabel;
    NAPI_CALL_RETURN_VOID(env, napi_create_string_utf8(env, appInfo.label.c_str(), NAPI_AUTO_LENGTH, &nLabel));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "label", nLabel));

    napi_value nLabelId;
    NAPI_CALL_RETURN_VOID(env, napi_create_int32(env, appInfo.labelId, &nLabelId));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "labelId", nLabelId));

    napi_value nIconPath;
    NAPI_CALL_RETURN_VOID(env, napi_create_string_utf8(env, appInfo.iconPath.c_str(), NAPI_AUTO_LENGTH, &nIconPath));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "icon", nIconPath));

    napi_value nIconId;
    NAPI_CALL_RETURN_VOID(env, napi_create_int32(env, appInfo.iconId, &nIconId));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "iconId", nIconId));

    napi_value nSupportedModes;
    NAPI_CALL_RETURN_VOID(env, napi_create_int32(env, appInfo.supportedModes, &nSupportedModes));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "supportedModes", nSupportedModes));

    napi_value nProcess;
    NAPI_CALL_RETURN_VOID(env, napi_create_string_utf8(env, appInfo.process.c_str(), NAPI_AUTO_LENGTH, &nProcess));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "process", nProcess));

    napi_value nModuleSourceDirs;
    NAPI_CALL_RETURN_VOID(env, napi_create_array(env, &nModuleSourceDirs));
    for (size_t idx = 0; idx < appInfo.moduleSourceDirs.size(); idx++) {
        napi_value nModuleSourceDir;
        NAPI_CALL_RETURN_VOID(env,
            napi_create_string_utf8(env, appInfo.moduleSourceDirs[idx].c_str(),
                                    NAPI_AUTO_LENGTH, &nModuleSourceDir));
        NAPI_CALL_RETURN_VOID(env, napi_set_element(env, nModuleSourceDirs, idx, nModuleSourceDir));
    }
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "moduleSourceDirs", nModuleSourceDirs));

    napi_value nPermissions;
    NAPI_CALL_RETURN_VOID(env, napi_create_array(env, &nPermissions));
    for (size_t idx = 0; idx < appInfo.permissions.size(); idx++) {
        napi_value nPermission;
        NAPI_CALL_RETURN_VOID(
            env, napi_create_string_utf8(env, appInfo.permissions[idx].c_str(), NAPI_AUTO_LENGTH, &nPermission));
        NAPI_CALL_RETURN_VOID(env, napi_set_element(env, nPermissions, idx, nPermission));
    }
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "permissions", nPermissions));

    napi_value nModuleInfos;
    NAPI_CALL_RETURN_VOID(env, napi_create_array(env, &nModuleInfos));
    for (size_t idx = 0; idx < appInfo.moduleInfos.size(); idx++) {
        napi_value objModuleInfos;
        NAPI_CALL_RETURN_VOID(env, napi_create_object(env, &objModuleInfos));

        napi_value nModuleName;
        NAPI_CALL_RETURN_VOID(
            env, napi_create_string_utf8(env,
                                         appInfo.moduleInfos[idx].moduleName.c_str(),
                                         NAPI_AUTO_LENGTH, &nModuleName));
        NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objModuleInfos, "moduleName", nModuleName));

        napi_value nModuleSourceDir;
        NAPI_CALL_RETURN_VOID(
            env, napi_create_string_utf8(env,
                                         appInfo.moduleInfos[idx].moduleSourceDir.c_str(),
                                         NAPI_AUTO_LENGTH, &nModuleSourceDir));
        NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objModuleInfos, "moduleSourceDir", nModuleSourceDir));

        NAPI_CALL_RETURN_VOID(env, napi_set_element(env, nModuleInfos, idx, objModuleInfos));
    }
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "moduleInfos", nModuleInfos));

    napi_value nEntryDir;
    NAPI_CALL_RETURN_VOID(
        env, napi_create_string_utf8(env, appInfo.entryDir.c_str(), NAPI_AUTO_LENGTH, &nEntryDir));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "entryDir", nEntryDir));

    napi_value nFlags;
    NAPI_CALL_RETURN_VOID(env, napi_create_int32(env, appInfo.flags, &nFlags));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAppInfo, "flags", nFlags));

    APP_LOGI("ConvertApplicationInfo entryDir=%{public}s.", appInfo.entryDir.c_str());
}

static void ConvertElementName(napi_env env, napi_value elementInfo, const OHOS::AppExecFwk::ElementName &elementName)
{
    // wrap deviceId
    napi_value deviceId;
    NAPI_CALL_RETURN_VOID(
        env, napi_create_string_utf8(env, elementName.GetDeviceID().c_str(), NAPI_AUTO_LENGTH, &deviceId));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, elementInfo, "deviceId", deviceId));

    // wrap bundleName
    napi_value bundleName;
    NAPI_CALL_RETURN_VOID(
        env, napi_create_string_utf8(env, elementName.GetBundleName().c_str(), NAPI_AUTO_LENGTH, &bundleName));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, elementInfo, "bundleName", bundleName));

    // wrap moduleName
    napi_value moduleName;
    NAPI_CALL_RETURN_VOID(
        env, napi_create_string_utf8(env, elementName.GetModuleName().c_str(), NAPI_AUTO_LENGTH, &moduleName));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, elementInfo, "moduleName", moduleName));

    // wrap abilityName
    napi_value abilityName;
    NAPI_CALL_RETURN_VOID(
        env, napi_create_string_utf8(env, elementName.GetAbilityName().c_str(), NAPI_AUTO_LENGTH, &abilityName));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, elementInfo, "abilityName", abilityName));
}

static void ConvertLauncherAbilityInfo(napi_env env, napi_value objAbilityInfo,
    const OHOS::AppExecFwk::LauncherAbilityInfo &launcherAbilityInfo)
{
    // wrap labelId
    napi_value labelId;
    NAPI_CALL_RETURN_VOID(env, napi_create_int32(env, launcherAbilityInfo.labelId, &labelId));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAbilityInfo, "labelId", labelId));

    // wrap iconId
    napi_value iconId;
    NAPI_CALL_RETURN_VOID(env, napi_create_int32(env, launcherAbilityInfo.iconId, &iconId));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAbilityInfo, "iconId", iconId));

    // wrap userId
    napi_value userId;
    NAPI_CALL_RETURN_VOID(env, napi_create_int32(env, launcherAbilityInfo.userId, &userId));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAbilityInfo, "userId", userId));

    // wrap installTime
    napi_value installTime;
    NAPI_CALL_RETURN_VOID(env, napi_create_int64(env, launcherAbilityInfo.installTime, &installTime));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAbilityInfo, "installTime", installTime));

    // wrap elementName
    napi_value elementName;
    NAPI_CALL_RETURN_VOID(env, napi_create_object(env, &elementName));
    ConvertElementName(env, elementName, launcherAbilityInfo.elementName);
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAbilityInfo, "elementName", elementName));

    // wrap application
    napi_value appInfo;
    NAPI_CALL_RETURN_VOID(env, napi_create_object(env, &appInfo));
    ConvertApplicationInfo(env, appInfo, launcherAbilityInfo.applicationInfo);
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objAbilityInfo, "applicationInfo", appInfo));
}

static bool ParseLauncherAbilityInfo(
    napi_env env, napi_value result,
    const std::vector<OHOS::AppExecFwk::LauncherAbilityInfo> &launcherAbilityInfos)
{
    if (launcherAbilityInfos.empty()) {
        return false;
    }
    size_t index = 0;
    for (const auto& abilityInfo : launcherAbilityInfos) {
        napi_value objAbilityInfo = nullptr;
        napi_create_object(env, &objAbilityInfo);
        ConvertLauncherAbilityInfo(env, objAbilityInfo, abilityInfo);
        napi_set_element(env, result, index, objAbilityInfo);
        index++;
    }
    return true;
}

static bool InnerJSLauncherServiceOn(napi_env env, OHOS::sptr<BundleStatusCallback> callbackRef)
{
    if (callbackRef == nullptr) {
        APP_LOGE("Input null BundleStatusCallback");
    }
    auto launcher = GetLauncherService();
    if (launcher == nullptr) {
        APP_LOGE("can not get launcher");
        return false;
    }

    auto result = launcher->RegisterCallback(callbackRef);
    if (!result) {
        APP_LOGE("RegisterBundleStatusCallback call error");
        return false;
    }
    return true;
}

static napi_value JSLauncherServiceOn(napi_env env, napi_callback_info info)
{
    size_t requireArgc = 2;
    size_t argc = 3;
    napi_value argv[3] = { 0 };
    napi_value thisArg = nullptr;
    void *data = nullptr;

    NAPI_CALL(env, napi_get_cb_info(env, info, &argc, argv, &thisArg, &data));
    NAPI_ASSERT(env, argc >= requireArgc, "requires 2 parameter");
    std::string command;

    AsyncHandleBundleContext *asyncCallbackInfo = new AsyncHandleBundleContext();
    if (asyncCallbackInfo == nullptr) {
        return nullptr;
    }
    asyncCallbackInfo->env = env;
    for (size_t i = 0; i < argc; ++i) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, argv[i], &valueType);
        if ((i == 0) && (valueType == napi_string)) {
            ParseString(env, argv[i], command);
        } else if ((i == INDEX_ONE) && (valueType == napi_object)) {
            bool res = ParseBundleStatusCallback(env, asyncCallbackInfo->bundleStatusCallback, argv[i]);
            if (!res) {
                asyncCallbackInfo->err = OPERATION_TYPE_MIAMATCH;
                asyncCallbackInfo->message = "type mismatch";
            }
        } else if ((i == INDEX_TWO) && (valueType == napi_function))  {
            napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callbackRef);
            break;
        } else {
            asyncCallbackInfo->err = OPERATION_TYPE_MIAMATCH;
            asyncCallbackInfo->message = "type mismatch";
        }
    }

    napi_value promise = nullptr;
    if (command != REGISTERCALLBACK) {
        APP_LOGE("Input wrong command");
        delete asyncCallbackInfo;
        asyncCallbackInfo = nullptr;
        return promise;
    }

    if (asyncCallbackInfo->callbackRef == nullptr) {
        napi_create_promise(env, &asyncCallbackInfo->deferred, &promise);
    } else {
        napi_get_undefined(env,  &promise);
    }

    napi_value resource = nullptr;
    napi_create_string_utf8(env, "JSLauncherServiceOn", NAPI_AUTO_LENGTH, &resource);

    napi_create_async_work(
        env, nullptr, resource,
        [](napi_env env, void* data) {
        },
        [](napi_env env, napi_status status, void* data) {
            AsyncHandleBundleContext *asyncCallbackInfo = reinterpret_cast<AsyncHandleBundleContext *>(data);
            if (!asyncCallbackInfo->err) {
                asyncCallbackInfo->ret = InnerJSLauncherServiceOn(env, asyncCallbackInfo->bundleStatusCallback);
            }
            napi_value result[2] = { 0 };
            // wrap result
            if (asyncCallbackInfo->err) {
                napi_create_uint32(env, asyncCallbackInfo->err, &result[0]);
                napi_create_string_utf8(env, asyncCallbackInfo->message.c_str(), NAPI_AUTO_LENGTH, &result[1]);
            } else {
                if (asyncCallbackInfo->ret) {
                    napi_create_uint32(env, OPERATION_SUCESS, &result[0]);
                    napi_create_string_utf8(env, "register success", NAPI_AUTO_LENGTH, &result[1]);
                } else {
                    napi_create_uint32(env, OPERATION_FAILED, &result[0]);
                    napi_create_string_utf8(env, "register failed", NAPI_AUTO_LENGTH, &result[1]);
                }
            }
            // callback or promise return
            if (asyncCallbackInfo->deferred) {
                if (asyncCallbackInfo->ret) {
                    napi_resolve_deferred(env, asyncCallbackInfo->deferred, result[1]);
                } else {
                    napi_reject_deferred(env, asyncCallbackInfo->deferred, result[0]);
                }
            } else {
                napi_value callback = nullptr;
                napi_value placeHolder = nullptr;
                napi_get_reference_value(env, asyncCallbackInfo->callbackRef, &callback);
                napi_call_function(env, nullptr, callback, sizeof(result) / sizeof(result[0]), result, &placeHolder);
                napi_delete_reference(env, asyncCallbackInfo->callbackRef);
            }
            napi_delete_async_work(env, asyncCallbackInfo->asyncWork);
            delete asyncCallbackInfo;
            asyncCallbackInfo = nullptr;
        },
        reinterpret_cast<void*>(asyncCallbackInfo), &asyncCallbackInfo->asyncWork);
    napi_queue_async_work(env, asyncCallbackInfo->asyncWork);

    return promise;
}

static bool InnerJSLauncherServiceOff()
{
    auto launcher = GetLauncherService();
    if (launcher == nullptr) {
        APP_LOGE("can not get launcher");
        return false;
    }

    auto result = launcher->UnRegisterCallback();
    if (!result) {
        APP_LOGE("RegisterBundleStatusCallback call error");
        return false;
    }
    return true;
}

static void LauncherServiceOffComplete(napi_env env, napi_status status, void* data)
{
    AsyncHandleBundleContext *asyncCallbackInfo = reinterpret_cast<AsyncHandleBundleContext*>(data);
    if (!asyncCallbackInfo->err) {
        asyncCallbackInfo->ret = InnerJSLauncherServiceOff();
    }
    napi_value result[INDEX_TWO] = { 0 };
    if (asyncCallbackInfo->ret) {
        napi_create_uint32(env, 0, &result[0]);
        napi_create_string_utf8(env, "unregister success", NAPI_AUTO_LENGTH, &result[INDEX_ONE]);
    } else {
        napi_create_uint32(env, INDEX_ONE, &result[0]);
        napi_create_string_utf8(env, "unregister failed", NAPI_AUTO_LENGTH, &result[INDEX_ONE]);
    }
    if (asyncCallbackInfo->deferred) {
        if (asyncCallbackInfo->ret) {
            napi_resolve_deferred(env, asyncCallbackInfo->deferred, result[INDEX_ONE]);
        } else {
            napi_reject_deferred(env, asyncCallbackInfo->deferred, result[0]);
        }
    } else {
        napi_value callback = nullptr;
        napi_value placeHolder = nullptr;
        napi_get_reference_value(env, asyncCallbackInfo->callbackRef, &callback);
        napi_call_function(env, nullptr, callback, sizeof(result) / sizeof(result[0]), result, &placeHolder);
        napi_delete_reference(env, asyncCallbackInfo->callbackRef);
    }
    napi_delete_async_work(env, asyncCallbackInfo->asyncWork);
    delete asyncCallbackInfo;
    asyncCallbackInfo = nullptr;
}

static napi_value JSLauncherServiceOff(napi_env env, napi_callback_info info)
{
    size_t requireArgc = INDEX_ONE;
    size_t argc = INDEX_TWO;
    napi_value argv[INDEX_TWO] = { 0 };
    napi_value thisArg = nullptr;
    void *data = nullptr;

    NAPI_CALL(env, napi_get_cb_info(env, info, &argc, argv, &thisArg, &data));
    NAPI_ASSERT(env, argc >= requireArgc, "requires 1 parameter");
    std::string command;
    AsyncHandleBundleContext *asyncCallbackInfo = new AsyncHandleBundleContext();
    if (asyncCallbackInfo == nullptr) {
        return nullptr;
    }
    asyncCallbackInfo->env = env;
    for (size_t i = 0; i < argc; ++i) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, argv[i], &valueType);
        if ((i == 0) && (valueType == napi_string)) {
            ParseString(env, argv[i], command);
        } else if ((i == INDEX_ONE) && (valueType == napi_function))  {
            napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callbackRef);
        } else {
            asyncCallbackInfo->err = OPERATION_TYPE_MIAMATCH;
            asyncCallbackInfo->message = "type mismatch";
        }
    }
    napi_value promise = nullptr;
    if (command != UNREGISTERCALLBACK) {
        APP_LOGE("Input wrong command");
        delete asyncCallbackInfo;
        asyncCallbackInfo = nullptr;
        return promise;
    }
    if (asyncCallbackInfo->callbackRef == nullptr) {
        napi_create_promise(env, &asyncCallbackInfo->deferred, &promise);
    } else {
        napi_get_undefined(env,  &promise);
    }
    napi_value resource = nullptr;
    napi_create_string_utf8(env, "JSLauncherServiceOn", NAPI_AUTO_LENGTH, &resource);
    napi_create_async_work(
        env, nullptr, resource, [](napi_env env, void* data) {}, LauncherServiceOffComplete,
        reinterpret_cast<void*>(asyncCallbackInfo), &asyncCallbackInfo->asyncWork);
    napi_queue_async_work(env, asyncCallbackInfo->asyncWork);
    return promise;
}

static bool InnerGetAllLauncherAbilityInfos(uint32_t userId,
    std::vector<OHOS::AppExecFwk::LauncherAbilityInfo> &launcherAbilityInfos)
{
    auto launcher = GetLauncherService();
    if (launcher == nullptr) {
        APP_LOGE("can not get launcher");
        return false;
    }

    auto result = launcher->GetAllLauncherAbilityInfos(userId, launcherAbilityInfos);
    if (!result) {
        APP_LOGE("GetAllLauncherAbilityInfos call error");
        return false;
    }
    return true;
}

static bool InnerJSGetLauncherAbilityInfos(napi_env env, std::string& bundleName,
    uint32_t userId, std::vector<OHOS::AppExecFwk::LauncherAbilityInfo>& launcherAbilityInfos)
{
    auto launcher = GetLauncherService();
    if (launcher == nullptr) {
        APP_LOGE("can not get launcher");
        return false;
    }

    auto result = launcher->GetAbilityList(bundleName, userId, launcherAbilityInfos);
    if (!result) {
        APP_LOGE("GetAbilityList call error, bundlename is %{public}s, userId is %{public}d",
            bundleName.c_str(), userId);
        return false;
    }
    return true;
}

static napi_value JSGetLauncherAbilityInfos(napi_env env, napi_callback_info info)
{
    size_t argc = INDEX_THREE;
    napi_value argv[INDEX_THREE] = { 0 };
    size_t requireArgc = INDEX_TWO;
    napi_value thisArg = nullptr;
    void *data = nullptr;
    std::string bundleName;

    NAPI_CALL(env, napi_get_cb_info(env, info, &argc, argv, &thisArg, &data));
    NAPI_ASSERT(env, argc >= requireArgc, "requires 2 parameter");
    AsyncHandleBundleContext *asyncCallbackInfo = new AsyncHandleBundleContext();
    asyncCallbackInfo->env = env;

    for (size_t i = 0; i < argc; ++i) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, argv[i], &valueType);
        if ((i == 0) && (valueType == napi_string)) {
            ParseString(env, argv[i], asyncCallbackInfo->bundleName);
        } else if ((i == INDEX_ONE) && (valueType == napi_number)) {
            napi_get_value_int32(env, argv[i], &asyncCallbackInfo->userId);
        } else if ((i == INDEX_TWO) && (valueType == napi_function)) {
            napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callbackRef);
            break;
        } else {
            asyncCallbackInfo->err = OPERATION_TYPE_MIAMATCH;
            asyncCallbackInfo->message = "type mismatch";
        }
    }

    napi_value promise = nullptr;
    if (asyncCallbackInfo->callbackRef == nullptr) {
        napi_create_promise(env, &asyncCallbackInfo->deferred, &promise);
    } else {
        napi_get_undefined(env,  &promise);
    }

    napi_value resource = nullptr;
    napi_create_string_utf8(env, "JSGetLauncherAbilityInfos", NAPI_AUTO_LENGTH, &resource);
    napi_create_async_work(
        env, nullptr, resource,
        [](napi_env env, void* data) {
            AsyncHandleBundleContext* asyncCallbackInfo = reinterpret_cast<AsyncHandleBundleContext*>(data);
            if (!asyncCallbackInfo->err) {
              asyncCallbackInfo->ret = InnerJSGetLauncherAbilityInfos(asyncCallbackInfo->env,
                                                                      asyncCallbackInfo->bundleName,
                                                                      asyncCallbackInfo->userId,
                                                                      asyncCallbackInfo->launcherAbilityInfos);
            }
        },
        [](napi_env env, napi_status status, void* data) {
            AsyncHandleBundleContext* asyncCallbackInfo = reinterpret_cast<AsyncHandleBundleContext*>(data);
            napi_value result[INDEX_TWO] = { 0 };
            // wrap result
            if (asyncCallbackInfo->err) {
                napi_create_int32(env, asyncCallbackInfo->err, &result[0]);
                napi_get_undefined(env, &result[INDEX_ONE]);
            } else {
                if (asyncCallbackInfo->ret) {
                  napi_create_uint32(env, OPERATION_SUCESS, &result[0]);
                  napi_create_array(env, &result[INDEX_ONE]);
                  ParseLauncherAbilityInfo(env, result[INDEX_ONE], asyncCallbackInfo->launcherAbilityInfos);
                } else {
                  napi_create_uint32(env, OPERATION_FAILED, &result[0]);
                  napi_get_undefined(env, &result[INDEX_ONE]);
                }
            }
            // return callback or promise
            if (asyncCallbackInfo->deferred) {
              if (asyncCallbackInfo->ret) {
                  napi_resolve_deferred(env, asyncCallbackInfo->deferred, result[INDEX_ONE]);
              } else {
                  napi_reject_deferred(env, asyncCallbackInfo->deferred, result[0]);
              }
            } else {
                napi_value callback = nullptr;
                napi_value callResult = 0;
                napi_value undefined = 0;
                napi_get_reference_value(env, asyncCallbackInfo->callbackRef, &callback);
                napi_call_function(env, undefined, callback, sizeof(result) / sizeof(result[0]), result, &callResult);
                napi_delete_reference(env, asyncCallbackInfo->callbackRef);
            }
            napi_delete_async_work(env, asyncCallbackInfo->asyncWork);
            delete asyncCallbackInfo;
            asyncCallbackInfo = nullptr;
        },
        reinterpret_cast<void*>(asyncCallbackInfo), &asyncCallbackInfo->asyncWork);
    napi_queue_async_work(env, asyncCallbackInfo->asyncWork);
    return promise;
}

static bool InnerJSGetShortcutInfos(const std::string& bundleName,
    std::vector<OHOS::AppExecFwk::ShortcutInfo>& shortcutInfos)
{
    auto launcher = GetLauncherService();
    if (launcher == nullptr) {
        APP_LOGE("can not get launcher");
        return false;
    }
    auto result = launcher->GetShortcutInfos(bundleName, shortcutInfos);
    if (!result) {
        APP_LOGE("GetShortcutInfos call error");
        return false;
    }
    return true;
}

NativeValue* JsLauncher::GetAllLauncherAbilityInfos(NativeEngine *engine, NativeCallbackInfo *info)
{
    APP_LOGD("%{public}s called.", __FUNCTION__);
    JsLauncher* me = CheckParamsAndGetThis<JsLauncher>(engine, info);
    return (me != nullptr) ? me->OnGetAllLauncherAbilityInfos(*engine, *info) : nullptr;
}

NativeValue* JsLauncher::GetShortcutInfos(NativeEngine *engine, NativeCallbackInfo *info)
{
    JsLauncher *me = CheckParamsAndGetThis<JsLauncher>(engine, info);
    return (me != nullptr) ? me->OnGetShortcutInfos(*engine, *info) : nullptr;
}

NativeValue* JsLauncher::OnGetShortcutInfos(NativeEngine &engine, NativeCallbackInfo &info)
{
    APP_LOGD("OnGetShortcutInfos is called");

    int32_t errCode = 0;
    if (info.argc > ARGS_SIZE_THREE || info.argc < ARGS_SIZE_ONE) {
        APP_LOGE("wrong number of arguments!");
        return engine.CreateUndefined();
    }

    std::string bundleName ="";
    for (size_t i = 0; i < info.argc; ++i) {
        if ((i == 0) && (info.argv[i]->TypeOf() == NATIVE_STRING)) {
            ConvertFromJsValue(engine, info.argv[i], bundleName);
        } else if ((i == 1) && (info.argv[i]->TypeOf() == NATIVE_FUNCTION)) {
            break;
        } else {
            errCode = OPERATION_TYPE_MIAMATCH;
            APP_LOGE("type mismatch");
            break;
        }
    }

    struct OnGetShortcutInfosData {
        bool result = false;
        std::vector<ShortcutInfo> infos;
    };
    std::shared_ptr<OnGetShortcutInfosData> onGetShortcutInfosData
        = std::make_shared<OnGetShortcutInfosData>();
    if (onGetShortcutInfosData == nullptr) {
        return engine.CreateUndefined();
    }

    auto execute = [errCode, bundleName, data = onGetShortcutInfosData] () {
        if (errCode != ERR_OK) {
            return;
        }
        data->result = InnerJSGetShortcutInfos(bundleName, data->infos);
    };

    AsyncTask::CompleteCallback complete = [errCode, data = onGetShortcutInfosData]
        (NativeEngine &engine, AsyncTask &task, int32_t status) {
        if (errCode != 0) {
            task.RejectWithCustomize(engine, CreateJsValue(engine, errCode), engine.CreateUndefined());
            return;
        }
        if (!data->result) {
            task.RejectWithCustomize(engine, CreateJsValue(engine, OPERATION_FAILED), engine.CreateUndefined());
            return;
        }
        task.ResolveWithCustomize(engine, CreateJsValue(engine, 0), CreateShortcutInfoArray(engine, data->infos));
    };

    NativeValue *result = nullptr;
    NativeValue *lastParam = (info.argc == 1) ? nullptr : info.argv[1];
    AsyncTask::Schedule("JsLauncher::OnGetShortcutInfos", engine,
        CreateAsyncTaskWithLastParam(engine, lastParam, std::move(execute), std::move(complete), &result));
    return result;
}

NativeValue* JsLauncher::OnGetAllLauncherAbilityInfos(NativeEngine &engine, NativeCallbackInfo &info)
{
    APP_LOGD("OnGetAllLauncherAbilityInfos is called");

    if (info.argc < INDEX_ONE || info.argc > INDEX_TWO) {
        APP_LOGE("Input params count error");
        engine.CreateUndefined();
    }

    int32_t errCode = 0;
    int32_t userId = 0;
    for (size_t i = 0; i < info.argc; ++i) {
        if ((i == 0) && (info.argv[i]->TypeOf() == NATIVE_NUMBER)) {
            ConvertFromJsValue(engine, info.argv[i], userId);
        } else if ((i == INDEX_ONE) && (info.argv[i]->TypeOf() == NATIVE_FUNCTION)) {
            break;
        } else {
            errCode = OPERATION_TYPE_MIAMATCH;
            APP_LOGE("type mismatch");
            break;
        }
    }

    struct OnGetAllLauncherAbilityInfosData {
        bool result = false;
        std::vector<LauncherAbilityInfo> infos;
    };
    std::shared_ptr<OnGetAllLauncherAbilityInfosData> onGetAllLauncherAbilityInfosData
        = std::make_shared<OnGetAllLauncherAbilityInfosData>();
    if (onGetAllLauncherAbilityInfosData == nullptr) {
        return engine.CreateUndefined();
    }

    auto execute = [errCode, userId, data = onGetAllLauncherAbilityInfosData] () {
        if (errCode != ERR_OK) {
            return;
        }
        data->result = InnerGetAllLauncherAbilityInfos(userId, data->infos);
    };


    auto complete = [errCode, data = onGetAllLauncherAbilityInfosData]
        (NativeEngine &engine, AsyncTask &task, int32_t status) {
        if (errCode != 0) {
            task.RejectWithCustomize(engine, CreateJsValue(engine, errCode), engine.CreateUndefined());
            return;
        }
        if (!data->result) {
            task.RejectWithCustomize(engine, CreateJsValue(engine, 1), engine.CreateUndefined());
            return;
        }
        task.ResolveWithCustomize(engine, CreateJsValue(engine, 0), CreateLauncherAbilityInfos(engine, data->infos));
    };

    NativeValue *lastParam = (info.argc == ARGS_SIZE_ONE) ? nullptr : info.argv[INDEX_ONE];
    NativeValue *result = nullptr;
    AsyncTask::Schedule("JsLauncher::OnGetAllLauncherAbilityInfos",
        engine, CreateAsyncTaskWithLastParam(engine, lastParam, std::move(execute), std::move(complete), &result));
    return result;
}

NativeValue* JsLauncherInit(NativeEngine *engine, NativeValue *exports)
{
    APP_LOGD("JsLauncherInit is called");
    if (engine == nullptr || exports == nullptr) {
        APP_LOGE("Invalid input parameters");
        return nullptr;
    }

    NativeObject *object = ConvertNativeValueTo<NativeObject>(exports);
    if (object == nullptr) {
        APP_LOGE("object is nullptr");
        return nullptr;
    }

    std::unique_ptr<JsLauncher> jsLauncher = std::make_unique<JsLauncher>();
    object->SetNativePointer(jsLauncher.release(), JsLauncher::Finalizer, nullptr);

    const char *moduleName = "JsLauncher";
    BindNativeFunction(*engine, *object, "getAllLauncherAbilityInfos", moduleName,
        JsLauncher::GetAllLauncherAbilityInfos);
    BindNativeFunction(*engine, *object, "getShortcutInfos", moduleName, JsLauncher::GetShortcutInfos);

    return exports;
}

static napi_value LauncherServiceExport(napi_env env, napi_value exports)
{
    static napi_property_descriptor launcherDesc[] = {
        DECLARE_NAPI_FUNCTION("on", JSLauncherServiceOn),
        DECLARE_NAPI_FUNCTION("off", JSLauncherServiceOff),
        DECLARE_NAPI_FUNCTION("getLauncherAbilityInfos", JSGetLauncherAbilityInfos),
    };

    NAPI_CALL(env, napi_define_properties(env, exports, sizeof(launcherDesc) / sizeof(launcherDesc[0]), launcherDesc));
    return reinterpret_cast<napi_value>(JsLauncherInit(reinterpret_cast<NativeEngine*>(env),
        reinterpret_cast<NativeValue*>(exports)));
}

static napi_module launcherServiceModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = LauncherServiceExport,
    .nm_modname = "bundle.innerBundleManager",
    .nm_priv = ((void*)0),
    .reserved = { 0 },
};

extern "C" __attribute__((constructor)) void LauncherServiceRegister()
{
    napi_module_register(&launcherServiceModule);
}
