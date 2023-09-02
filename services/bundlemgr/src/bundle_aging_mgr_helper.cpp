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

#include "bundle_aging_mgr_helper.h"

#include <dlfcn.h>
#include <string>
#include <unistd.h>


namespace OHOS {
namespace AppExecFwk {
static const char LIB_BUNDLE_AGING_MGR_SO_PATH[] = "system/lib/libbundle_aging_mgr_helper.z.so";
static const char LIB64_BUNDLE_AGING_MGR_SO_PATH[] = "system/lib64/libbundle_aging_mgr_helper.z.so";
static const char START_FUNCTION_NAME[] = "Start";
static const char INIT_AGING_TIMER_FUNCTION_NAME[] = "InitAgingtTimer";
using Start = void (*)(int32_t);
using InitAgingTimer = void (*)();

void BundleAgingMgrHelper::Start(AgingTriggertype type)
{
    void *handle;
    if (!OpenHandle(&handle)) {
        return;
    }
    auto start = reinterpret_cast<Start>(dlsym(handle, START_FUNCTION_NAME));
    if (start == nullptr) {
        APP_LOGE("BundleAgingMgrHelper failed to get Start err:%{public}s", dlerror());
        CloseHandle(&handle);
        return;
    }
    start(static_cast<int32_t>(type));
    CloseHandle(&handle);
}

void BundleAgingMgrHelper::InitAgingTimer()
{
    void *handle;
    if (!OpenHandle(&handle)) {
        return;
    }
    auto initAgingTimer = reinterpret_cast<Start>(dlsym(handle, INIT_AGING_TIMER_FUNCTION_NAME));
    if (initAgingTimer == nullptr) {
        APP_LOGE("BundleAgingMgrHelper failed to get InitAgingTimer err:%{public}s", dlerror());
        CloseHandle(&handle);
        return;
    }
    initAgingTimer();
    CloseHandle(&handle);
}

bool BundleAgingMgrHelper::OpenHandle(void **handle)
{
    APP_LOGI("BundleAgingMgrHelper::OpenHandle start");
    if (handle == nullptr) {
        APP_LOGE("BundleAgingMgrHelper::OpenHandle error handle is nullptr.");
        return false;
    }
    *handle = dlopen(LIB64_BUNDLE_AGING_MGR_SO_PATH, RTLD_NOW | RTLD_GLOBAL);
    if (*handle == nullptr) {
        APP_LOGW("BundleAgingMgrHelper Start: failed to open libbundle_aging_mgr_helper.z.so, err:%{public}s",
            dlerror());
        *handle = dlopen(LIB_BUNDLE_AGING_MGR_SO_PATH, RTLD_NOW | RTLD_GLOBAL);
    }
    if (*handle == nullptr) {
        APP_LOGE("BundleAgingMgrHelper Start: failed to open libbundle_aging_mgr_helper.z.so, err:%{public}s",
            dlerror());
        return false;
    }
    APP_LOGI("BundleAgingMgrHelper::OpenHandle end");
    return true;
}

void BundleAgingMgrHelper::CloseHandle(void **handle)
{
    APP_LOGI("BundleAgingMgrHelper::CloseHandle start");
    if ((handle != nullptr) && (*handle != nullptr)) {
        dlclose(*handle);
        APP_LOGD("BundleAgingMgrHelper::CloseHandle, err:%{public}s", dlerror());
        *handle = nullptr;
    }
    APP_LOGI("BundleAgingMgrHelper::CloseHandle end");
}
} // AppExecFwk
} // OHOS
