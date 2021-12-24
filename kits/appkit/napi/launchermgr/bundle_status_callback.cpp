/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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
#include <uv.h>

#include "bundle_status_callback.h"

#include "hilog_wrapper.h"
#include "napi/native_common.h"

BundleStatusCallback::BundleStatusCallback(napi_env env, napi_ref addedCallback,
                                           napi_ref updatedCallback,
                                           napi_ref removeCallback)
    : env_(env), addedCallback_(addedCallback),
      updatedCallback_(updatedCallback), removeCallback_(removeCallback) {}

BundleStatusCallback::~BundleStatusCallback()
{
    napi_delete_reference(env_, addedCallback_);
    napi_delete_reference(env_, updatedCallback_);
    napi_delete_reference(env_, removeCallback_);
}

void BundleStatusCallback::OnBundleAdded(const std::string &bundleName, const int userId)
{
    napi_value callback = nullptr;
    napi_value placeHolder = nullptr;
    napi_value result[2] = { 0 };
    napi_get_reference_value(env_, addedCallback_, &callback);
    napi_create_string_utf8(env_, bundleName.c_str(), NAPI_AUTO_LENGTH, &result[0]);
    napi_create_uint32(env_, userId, &result[1]);
    napi_call_function(env_, nullptr, callback, sizeof(result) / sizeof(result[0]), result, &placeHolder);
}

void BundleStatusCallback::OnBundleUpdated(const std::string &bundleName, const int userId)
{
    napi_value callback = nullptr;
    napi_value placeHolder = nullptr;
    napi_value result[2] = { 0 };
    napi_get_undefined(env_, &result[0]);
    napi_get_reference_value(env_, updatedCallback_, &callback);
    napi_create_string_utf8(env_, bundleName.c_str(), NAPI_AUTO_LENGTH, &result[0]);
    napi_create_uint32(env_, userId, &result[1]);
    napi_call_function(env_, nullptr, callback, sizeof(result) / sizeof(result[0]), result, &placeHolder);
}

void BundleStatusCallback::OnBundleRemoved(const std::string &bundleName, const int userId)
{
    napi_value callback = nullptr;
    napi_value placeHolder = nullptr;
    napi_value result[2] = { 0 };
    napi_get_undefined(env_, &result[0]);
    napi_get_reference_value(env_, removeCallback_, &callback);
    napi_create_string_utf8(env_, bundleName.c_str(), NAPI_AUTO_LENGTH, &result[0]);
    napi_create_uint32(env_, userId, &result[1]);
    napi_call_function(env_, nullptr, callback, sizeof(result) / sizeof(result[0]), result, &placeHolder);
}