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
#include <cstdio>
#include <cstring>
#include <unistd.h>

#include "app_log_wrapper.h"
#include "js_runtime_utils.h"
#include "napi/native_api.h"
#include "napi/native_node_api.h"
#include "napi_zlib.h"
#include "napi_zlib_common.h"
#include "js_runtime_utils.h"

namespace OHOS {
namespace AppExecFwk {
namespace LIBZIP {

using namespace OHOS::AbilityRuntime;
static NativeValue* JsZlibInit(NativeEngine *engine, NativeValue *exports)
{
    APP_LOGE("JsZlibInit is called");
    if (engine == nullptr || exports == nullptr) {
        APP_LOGE("Invalid input parameters");
        return nullptr;
    }

    NativeObject* object = OHOS::AbilityRuntime::ConvertNativeValueTo<NativeObject>(exports);
    if (object == nullptr) {
        APP_LOGE("object is nullptr");
        return nullptr;
    }

    std::unique_ptr<JsZlib> jsZlib = std::make_unique<JsZlib>();
    object->SetNativePointer(jsZlib.release(), JsZlib::Finalizer, nullptr);

    const char *moduleName = "JsZlib";
    OHOS::AbilityRuntime::BindNativeFunction(*engine, *object, "zipFile", moduleName, JsZlib::ZipFile);
    OHOS::AbilityRuntime::BindNativeFunction(*engine, *object, "unzipFile", moduleName, JsZlib::UnzipFile);

    return exports;
}

EXTERN_C_START
/*
 * The module initialization.
 */
static napi_value Init(napi_env env, napi_value exports)
{
    FlushTypeInit(env, exports);
    CompressLevelInit(env, exports);
    CompressStrategyInit(env, exports);
    MemLevelInit(env, exports);
    ErrorCodeInit(env, exports);
    ZlibInit(env, exports);

    return reinterpret_cast<napi_value>(JsZlibInit(reinterpret_cast<NativeEngine*>(env),
        reinterpret_cast<NativeValue*>(exports)));
}
EXTERN_C_END

/*
 * The module definition.
 */
static napi_module _module = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = Init,
    .nm_modname = "zlib",
    .nm_priv = ((void *)0),
    .reserved = {0}
};

/*
 * The module registration.
 */
extern "C" __attribute__((constructor)) void RegisterModule(void)
{
    napi_module_register(&_module);
}
}  // namespace LIBZIP
}  // namespace AppExecFwk
}  // namespace OHOS
