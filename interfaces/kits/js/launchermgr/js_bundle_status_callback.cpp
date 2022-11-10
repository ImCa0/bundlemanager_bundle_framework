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

#include "app_log_wrapper.h"
#include "js_bundle_status_callback.h"
#include "js_runtime_utils.h"
#include "napi/native_common.h"

using namespace OHOS::AbilityRuntime;
namespace {
constexpr size_t ARGS_SIZE_TWO = 2;
}

JsBundleStatusCallback::JsBundleStatusCallback(NativeEngine *engine,
                                               NativeReference *addedCallback,
                                               NativeReference *updatedCallback,
                                               NativeReference *removeCallback)
    : engine_(engine), addedCallback_(addedCallback),
      updatedCallback_(updatedCallback), removeCallback_(removeCallback) {}

JsBundleStatusCallback::~JsBundleStatusCallback()
{
    APP_LOGD("~JsBundleStatusCallback begin");
    uv_loop_t *loop = nullptr;
    loop = engine_->GetUVLoop();

    if (loop == nullptr) {
        APP_LOGE("loop instance is nullptr");
        return;
    }

    uv_work_t* work = new uv_work_t;
    JsDelRefCallbackInfo* delRefCallbackInfo = new JsDelRefCallbackInfo {
        .addedCallback = addedCallback_,
        .updatedCallback = updatedCallback_,
        .removeCallback = removeCallback_,
    };
    if (work == nullptr || delRefCallbackInfo == nullptr) {
        return;
    }
    work->data = (void*)delRefCallbackInfo;
    int ret = uv_queue_work(
        loop, work, [](uv_work_t* work) {},
        [](uv_work_t* work, int status) {
            // JS Thread
            APP_LOGD("~JsBundleStatusCallback work thread begin");
            JsDelRefCallbackInfo* delRefCallbackInfo = reinterpret_cast<JsDelRefCallbackInfo*>(work->data);
            if (delRefCallbackInfo == nullptr) {
                return;
            }
            if (delRefCallbackInfo->addedCallback != nullptr) {
                delete delRefCallbackInfo->addedCallback;
                delRefCallbackInfo->addedCallback = nullptr;
            }
            if (delRefCallbackInfo->updatedCallback != nullptr) {
                delete delRefCallbackInfo->updatedCallback;
                delRefCallbackInfo->updatedCallback = nullptr;
            }
            if (delRefCallbackInfo->removeCallback != nullptr) {
                delete delRefCallbackInfo->removeCallback;
                delRefCallbackInfo->removeCallback = nullptr;
            }
            if (delRefCallbackInfo != nullptr) {
                delete delRefCallbackInfo;
                delRefCallbackInfo = nullptr;
            }
            if (work != nullptr) {
                delete work;
                work = nullptr;
            }
        });
    if (ret != 0) {
        if (delRefCallbackInfo != nullptr) {
            delete delRefCallbackInfo;
        }
        if (work != nullptr) {
            delete work;
        }
    }
}

void JsBundleStatusCallback::OnBundleAdded(const std::string& bundleName, const int userId)
{
    APP_LOGD("OnBundleAdded begin");
    uv_loop_t *loop = nullptr;
    loop = engine_->GetUVLoop();

    if (loop == nullptr) {
        APP_LOGE("loop instance is nullptr");
        return;
    }
    uv_work_t* work = new uv_work_t;
    JsAsyncCallbackInfo* asyncCallbackInfo = new JsAsyncCallbackInfo {
        .engine = engine_,
        .callback = addedCallback_,
        .bundleName = bundleName,
        .userId = userId,
    };
    if (work == nullptr || asyncCallbackInfo == nullptr) {
        return;
    }
    work->data = (void*)asyncCallbackInfo;
    int ret = uv_queue_work(
        loop, work, [](uv_work_t* work) {},
        [](uv_work_t* work, int status) {
            // JS Thread
            APP_LOGD("OnBundleAdded work thread begin");
            JsAsyncCallbackInfo* asyncCallbackInfo =  reinterpret_cast<JsAsyncCallbackInfo*>(work->data);
            if (asyncCallbackInfo == nullptr) {
                return;
            }

            NativeValue *args[] = {
                CreateJsValue(*(asyncCallbackInfo->engine), asyncCallbackInfo->bundleName),
                CreateJsValue(*(asyncCallbackInfo->engine), asyncCallbackInfo->userId)
            };
            NativeValue *value = asyncCallbackInfo->callback->Get();
            NativeValue *callback = asyncCallbackInfo->callback->Get();
            (*asyncCallbackInfo->engine).CallFunction(value, callback, args, ARGS_SIZE_TWO);


            if (asyncCallbackInfo != nullptr) {
                delete asyncCallbackInfo;
                asyncCallbackInfo = nullptr;
            }
            if (work != nullptr) {
                delete work;
                work = nullptr;
            }
        });
    if (ret != 0) {
        if (asyncCallbackInfo != nullptr) {
            delete asyncCallbackInfo;
        }
        if (work != nullptr) {
            delete work;
        }
    }
}

void JsBundleStatusCallback::OnBundleUpdated(const std::string& bundleName, const int userId)
{
    APP_LOGD("OnBundleUpdated begin");
    uv_loop_t *loop = nullptr;
    loop = engine_->GetUVLoop();

    if (loop == nullptr) {
        APP_LOGE("loop instance is nullptr");
        return;
    }
    uv_work_t* work = new uv_work_t;
    JsAsyncCallbackInfo* asyncCallbackInfo = new JsAsyncCallbackInfo {
        .engine = engine_,
        .callback = updatedCallback_,
        .bundleName = bundleName,
        .userId = userId,
    };
    if (work == nullptr || asyncCallbackInfo == nullptr) {
        return;
    }
    work->data = (void*)asyncCallbackInfo;
    int ret = uv_queue_work(
        loop, work, [](uv_work_t* work) {},
        [](uv_work_t* work, int status) {
            // JS Thread
            APP_LOGD("OnBundleUpdated work thread begin");
            JsAsyncCallbackInfo* asyncCallbackInfo = reinterpret_cast<JsAsyncCallbackInfo*>(work->data);
            if (asyncCallbackInfo == nullptr) {
                return;
            }

            NativeValue *args[] = {
                CreateJsValue(*(asyncCallbackInfo->engine), asyncCallbackInfo->bundleName),
                CreateJsValue(*(asyncCallbackInfo->engine), asyncCallbackInfo->userId)
            };
            NativeValue *value = asyncCallbackInfo->callback->Get();
            NativeValue *callback = asyncCallbackInfo->callback->Get();
            (*asyncCallbackInfo->engine).CallFunction(value, callback, args, ARGS_SIZE_TWO);

            if (asyncCallbackInfo != nullptr) {
                delete asyncCallbackInfo;
                asyncCallbackInfo = nullptr;
            }
            if (work != nullptr) {
                delete work;
                work = nullptr;
            }
        });
    if (ret != 0) {
        if (asyncCallbackInfo != nullptr) {
            delete asyncCallbackInfo;
        }
        if (work != nullptr) {
            delete work;
        }
    }
}

void JsBundleStatusCallback::OnBundleRemoved(const std::string& bundleName, const int userId)
{
    APP_LOGD("OnBundleRemoved begin");
    uv_loop_t *loop = nullptr;
    loop = engine_->GetUVLoop();

    if (loop == nullptr) {
        APP_LOGE("loop instance is nullptr");
        return;
    }
    uv_work_t* work = new uv_work_t;
    JsAsyncCallbackInfo* asyncCallbackInfo = new JsAsyncCallbackInfo {
        .engine = engine_,
        .callback = removeCallback_,
        .bundleName = bundleName,
        .userId = userId,
    };
    if (work == nullptr || asyncCallbackInfo == nullptr) {
        return;
    }
    work->data = (void*)asyncCallbackInfo;
    int ret = uv_queue_work(
        loop, work, [](uv_work_t* work) {},
        [](uv_work_t* work, int status) {
            // JS Thread
            APP_LOGD("OnBundleRemoved work thread begin");
            JsAsyncCallbackInfo* asyncCallbackInfo =  reinterpret_cast<JsAsyncCallbackInfo*>(work->data);
            if (asyncCallbackInfo == nullptr) {
                return;
            }

            NativeValue *args[] = {
                CreateJsValue(*(asyncCallbackInfo->engine), asyncCallbackInfo->bundleName),
                CreateJsValue(*(asyncCallbackInfo->engine), asyncCallbackInfo->userId)
            };
            NativeValue *value = asyncCallbackInfo->callback->Get();
            NativeValue *callback = asyncCallbackInfo->callback->Get();
            (*asyncCallbackInfo->engine).CallFunction(value, callback, args, ARGS_SIZE_TWO);

            if (asyncCallbackInfo != nullptr) {
                delete asyncCallbackInfo;
                asyncCallbackInfo = nullptr;
            }
            if (work != nullptr) {
                delete work;
                work = nullptr;
            }
        });
    if (ret != 0) {
        if (asyncCallbackInfo != nullptr) {
            delete asyncCallbackInfo;
        }
        if (work != nullptr) {
            delete work;
        }
    }
}