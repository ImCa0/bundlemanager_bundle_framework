/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "js_application_info.h"

#include "app_log_wrapper.h"
namespace OHOS {
namespace AppExecFwk {
JsApplicationInfo::JsApplicationInfo(std::shared_ptr<ApplicationInfo> applicationInfo)
{
    if (applicationInfo == nullptr) {
        return;
    }
    applicationInfo_ = applicationInfo;
}

napi_value JsApplicationInfo::NewInstance(napi_env env, std::shared_ptr<ApplicationInfo> applicationInfo)
{
    APP_LOGI("NewInstance");
    napi_value cons = GetConstructor(env);
    if (cons == nullptr) {
        APP_LOGE("NewInstance GetConstructor is nullptr");
        return nullptr;
    }
    napi_value instance;
    napi_status status = napi_new_instance(env, cons, 0, nullptr, &instance);
    if (status != napi_ok) {
        APP_LOGE("NewInstance napi_new_instance failed! code:%{public}d!", status);
        return nullptr;
    }

    JsApplicationInfo *proxy = nullptr;
    status = napi_unwrap(env, instance, reinterpret_cast<void **>(&proxy));
    if (proxy == nullptr) {
        APP_LOGE("NewInstance native instance is nullptr! code:%{public}d!", status);
        return instance;
    }

    *proxy = std::move(applicationInfo);
    return instance;
}

napi_value JsApplicationInfo::GetConstructor(napi_env env)
{
    APP_LOGI("NewInstance");
    napi_value cons;
    napi_property_descriptor properties[] = {
        DECLARE_NAPI_GETTER("name", JsName),
        DECLARE_NAPI_GETTER("description", JsDescription),
    };
    NAPI_CALL(env, napi_define_class(env, "JsApplicationInfo", NAPI_AUTO_LENGTH, Initialize, nullptr,
        sizeof(properties) / sizeof(napi_property_descriptor), properties, &cons));
    return cons;
}

napi_value JsApplicationInfo::Initialize(napi_env env, napi_callback_info info)
{
    APP_LOGI("Initialize");
    napi_value self = nullptr;
    NAPI_CALL(env, napi_get_cb_info(env, info, nullptr, nullptr, &self, nullptr));
    auto *proxy = new JsApplicationInfo();
    auto finalize = [](napi_env env, void *data, void *hint) {
        JsApplicationInfo *proxy = reinterpret_cast<JsApplicationInfo *>(data);
        if (proxy != nullptr) {
            delete proxy;
        }
    };
    napi_status status = napi_wrap(env, self, proxy, finalize, nullptr, nullptr);
    if (status != napi_ok) {
        APP_LOGE("JsApplicationInfo napi_wrap failed! code:%{public}d!", status);
        finalize(env, proxy, nullptr);
        return nullptr;
    }
    return self;
}

std::shared_ptr<ApplicationInfo> &JsApplicationInfo::GetInnerApplicationInfo(napi_env env, napi_callback_info info)
{
    APP_LOGI("GetInnerApplicationInfo");
    JsApplicationInfo *jsApplicationInfo = nullptr;
    napi_value self = nullptr;
    napi_get_cb_info(env, info, nullptr, nullptr, &self, nullptr);
    napi_unwrap(env, self, reinterpret_cast<void **>(&jsApplicationInfo));
    return jsApplicationInfo->applicationInfo_;
}

napi_value JsApplicationInfo::JsName(napi_env env, napi_callback_info info)
{
    APP_LOGI("JsName");
    napi_value nName;
    std::string name = GetInnerApplicationInfo(env, info)->name;
    APP_LOGI("JsApplicationInfo name:%{public}s", name.c_str());
    NAPI_CALL(env, napi_create_string_utf8(env, name.c_str(), NAPI_AUTO_LENGTH, &nName));
    return nName;
}

napi_value JsApplicationInfo::JsDescription(napi_env env, napi_callback_info info)
{
    APP_LOGI("JsDescription");
    napi_value nDescription;
    std::string description = GetInnerApplicationInfo(env, info)->description;
    APP_LOGI("JsApplicationInfo description:%{public}s", description.c_str());
    NAPI_CALL(env, napi_create_string_utf8(env, description.c_str(), NAPI_AUTO_LENGTH, &nDescription));
    return nDescription;
}
}
}