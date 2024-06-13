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
#ifdef VERIFY_ABC_ENABLED
#include "aot_compiler_client.h"
#endif

namespace OHOS {
namespace AppExecFwk {
bool VerifyUtil::VerifyAbc(const std::string &abcPath)
{
#ifdef VERIFY_ABC_ENABLED
    APP_LOGD("Verify %{private}s", abcPath.c_str());
    bool ret = false;
    int32_t saRet = ArkCompiler::AotCompilerClient::GetInstance().VerifyAbc(abcPath, ret);
    APP_LOGI("SA of saRet: %{public}d", saRet);
    if (saRet != ERR_OK) {
        APP_LOGE("SA of VerifyAbc communication error");
    }
    APP_LOGI("SA of VerifyAbc ret: %{public}d", ret);
    return ret;
#else
    APP_LOGI("VERIFY_ABC_ENABLED is false");
    return false;
#endif
}
} // AppExecFwk
} // namespace OHOS
