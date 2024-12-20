/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "verify_util.h"

#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
using VerifyAbcFunc = bool (*)(const std::string&);

bool VerifyUtil::VerifyAbc(const std::string &abcPath)
{
#ifdef VERIFY_ABC_ENABLED
    APP_LOGD("Verify %{private}s", abcPath.c_str());
    void* handle = dlopen("system/lib64/libarkverifier.so", RTLD_NOW | RTLD_GLOBAL);
    if (!handle) {
        handle = dlopen("system/lib/libarkverifier.so", RTLD_NOW | RTLD_GLOBAL);
    }
    if (!handle) {
        APP_LOGE("get verifyAbc dlopen failed : %{public}s", dlerror());
        return false;
    }
    VerifyAbcFunc verifyAbcFunc = reinterpret_cast<VerifyAbcFunc>(dlsym(handle, "Verify"));
    if (!verifyAbcFunc) {
        APP_LOGE("get verifyAbc dlsym failed : %{public}s", dlerror());
        dlclose(handle);
        return false;
    }
    auto ret = verifyAbcFunc(abcPath);
    dlclose(handle);
    return ret;
#else
    APP_LOGI("VERIFY_ABC_ENABLED is false");
    return false;
#endif
}
} // AppExecFwk
} // namespace OHOS
