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

#include "xcollie_helper.h"

#include "app_log_wrapper.h"
#ifdef HICOLLIE_ENABLE
#include "xcollie/xcollie.h"
#include "xcollie/xcollie_define.h"
#endif

namespace OHOS {
namespace AppExecFwk {
const int64_t EXTRA_TIME = 5 * 1000; //five sec
const int32_t TIME_OUT_CODE = -2;
const int32_t HICOLLIE_ENABLE = -1;
int XCollieHelper::SetTimer(const std::string &name, unsigned int timeout, std::function<void(void *)> func, void *arg)
{
#ifdef HICOLLIE_ENABLE
    return HiviewDFX::XCollie::GetInstance().SetTimer(name, timeout, func, arg, HiviewDFX::XCOLLIE_FLAG_LOG);
#else
    APP_LOGI("HICOLLIE_ENABLE is false");
    // HICOLLIE_ENABLE is false, do nothing and return -1.
    return -1;
#endif
}

int32_t XCollieHelper::SetRecoveryTimer(const std::string &methodName, unsigned int timeout)
{
#ifdef HICOLLIE_ENABLE
    std::mutex mtx = GetMethodMutex(methodName);
    std::lock_guard lock {mtx};
    auto it = methodTimeMap_.find(methodName);
    int64_t timeStamp = BundleUtil::GetCurrentTime();
    if (it != methodTimeMap_.end() && methodTimeMap_[methodName] > timeStamp) {
        APP_LOGW("in time out");
        return TIME_OUT_CODE;
    }
    return HiviewDFX::XCollie::GetInstance().SetTimer(methodName, timeout, callback, methodName,
        HiviewDFX::XCOLLIE_FLAG_LOG);
#else
    APP_LOGI("HICOLLIE_ENABLE is false");
    // HICOLLIE_ENABLE is false, do nothing and return -1.
    return HICOLLIE_ENABLE;
#endif
}

void XCollieHelper::CancelTimer(const std::string &methodName, int32_t id)
{
#ifdef HICOLLIE_ENABLE
    std::mutex mtx = GetMethodMutex(methodName);
    std::lock_guard lock {mtx};
    methodTimeMap_.erase(methodName);
    HiviewDFX::XCollie::GetInstance().CancelTimer(id);
#endif
}

std::mutex &XCollieHelper::GetMethodMutex(const std::string &methodName)
{
    methodMutex_.lock_shared();
    auto it = methodMutexMap_.find(methodName);
    if (it == methodMutexMap_.end()) {
        methodMutex_.unlock_shared();
        std::unique_lock lock {methodMutex_};
        return methodMutexMap_[methodName];
    }
    methodMutex_.unlock_shared();
    return it->second;
}

// callback of time out
void XCollieHelper::callback(const std::string &methodName)
{
    std::mutex mtx = GetMethodMutex(methodName);
    std::lock_guard lock {mtx};
    int64_t timeStamp = BundleUtil::GetCurrentTime();
    methodTimeMap_[methodName] = timeStamp + EXTRA_TIME;
}
}  // namespace AppExecFwk
}  // namespace OHOS
