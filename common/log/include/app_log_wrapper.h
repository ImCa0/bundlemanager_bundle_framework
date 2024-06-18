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

#ifndef FOUNDATION_APPEXECFWK_STANDARD_COMMON_LOG_INCLUDE_APP_LOG_WRAPPER_H
#define FOUNDATION_APPEXECFWK_STANDARD_COMMON_LOG_INCLUDE_APP_LOG_WRAPPER_H

#include "hilog/log.h"
#include <string>
#include <map>

namespace OHOS {
namespace AppExecFwk {
#ifndef LOG_DOMAIN
#define LOG_DOMAIN 0xD001100
#endif

#ifndef APP_LOG_TAG
#define APP_LOG_TAG "BundleMgrService"
#endif

enum class AppLogLevel { DEBUG = 0, INFO, WARN, ERROR, FATAL };

static constexpr OHOS::HiviewDFX::HiLogLabel APP_LABEL = {LOG_CORE, LOG_DOMAIN, APP_LOG_TAG};

class AppLogWrapper {
public:
    static bool JudgeLevel(const AppLogLevel &level);

    static void SetLogLevel(const AppLogLevel &level)
    {
        level_ = level;
    }

    static const AppLogLevel &GetLogLevel()
    {
        return level_;
    }

    static std::string GetBriefFileName(const char *str);

private:
    static AppLogLevel level_;
};

#define TOKENPASTE(x, y) x ## y

#define HITRACE_METER_PERF(TAG, str, parent, level) HitraceCalculateScoped \
    TOKENPASTE(str, __LINE__)(TAG, str, parent, level)

class HitraceCalculateScoped {
public:
    HitraceCalculateScoped(uint64_t tag, const std::string &value, bool parent, uint64_t level);
    ~HitraceCalculateScoped();
    static void SetMeterPerformanceMap(const std::string funcName, const uint64_t spendTm, uint64_t level);
private:
    static void SetEntry(const std::string &value, uint64_t level);
    static void ClearMeterMap(uint64_t totalSpend, const std::string &funcName, uint64_t mTag);
    static void CalculatePerformance(uint64_t level, const uint64_t spendTm, const std::string &funcName);
    static void Clear();
private:
    uint64_t mTag;
    uint64_t start_;
    uint64_t end_;
    uint64_t level_;
    bool parent_;
    std::string funcName_;

    static std::map<std::string, std::map<std::string, uint64_t>> funcMeterMap;
    static uint64_t bitMaskArray[8];
};


#define FILENAME (__builtin_strrchr(__FILE__, '/') ? __builtin_strrchr(__FILE__, '/') + 1 : __FILE__)
#define APP_LOGD(fmt, ...)            \
    ((void)HILOG_IMPL(LOG_CORE, LOG_DEBUG, LOG_DOMAIN, APP_LOG_TAG, \
    "[%{public}s(%{public}s:%{public}d)]" fmt, FILENAME, __FUNCTION__, __LINE__, ##__VA_ARGS__))
#define APP_LOGI(fmt, ...)            \
    ((void)HILOG_IMPL(LOG_CORE, LOG_INFO, LOG_DOMAIN, APP_LOG_TAG, \
    "[%{public}s(%{public}s:%{public}d)]" fmt, FILENAME, __FUNCTION__, __LINE__, ##__VA_ARGS__))
#define APP_LOGW(fmt, ...)            \
    ((void)HILOG_IMPL(LOG_CORE, LOG_WARN, LOG_DOMAIN, APP_LOG_TAG, \
    "[%{public}s(%{public}s:%{public}d)]" fmt, FILENAME, __FUNCTION__, __LINE__, ##__VA_ARGS__))
#define APP_LOGE(fmt, ...)            \
    ((void)HILOG_IMPL(LOG_CORE, LOG_ERROR, LOG_DOMAIN, APP_LOG_TAG, \
    "[%{public}s(%{public}s:%{public}d)]" fmt, FILENAME, __FUNCTION__, __LINE__, ##__VA_ARGS__))
#define APP_LOGF(fmt, ...)            \
    ((void)HILOG_IMPL(LOG_CORE, LOG_FATAL, LOG_DOMAIN, APP_LOG_TAG, \
    "[%{public}s(%{public}s:%{public}d)]" fmt, FILENAME, __FUNCTION__, __LINE__, ##__VA_ARGS__))

#define APP_LOGI_NOFUNC(fmt, ...)            \
    ((void)HILOG_IMPL(LOG_CORE, LOG_INFO, LOG_DOMAIN, APP_LOG_TAG, fmt, ##__VA_ARGS__))
#define APP_LOGW_NOFUNC(fmt, ...)            \
    ((void)HILOG_IMPL(LOG_CORE, LOG_WARN, LOG_DOMAIN, APP_LOG_TAG, fmt, ##__VA_ARGS__))
#define APP_LOGE_NOFUNC(fmt, ...)            \
    ((void)HILOG_IMPL(LOG_CORE, LOG_ERROR, LOG_DOMAIN, APP_LOG_TAG, fmt, ##__VA_ARGS__))
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_STANDARD_COMMON_LOG_INCLUDE_APP_LOG_WRAPPER_H
