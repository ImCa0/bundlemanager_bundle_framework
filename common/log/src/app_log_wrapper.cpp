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

#include "app_log_wrapper.h"
#include <iostream>
#include "datetime_ex.h"

namespace OHOS {
namespace AppExecFwk {
// initial static member object
AppLogLevel AppLogWrapper::level_ = AppLogLevel::DEBUG;

bool AppLogWrapper::JudgeLevel(const AppLogLevel &level)
{
    return (AppLogWrapper::GetLogLevel() <= level);
}

std::string AppLogWrapper::GetBriefFileName(const char *str)
{
    if (!str) {
        return std::string();
    }
    std::string fullPath(str);
    size_t pos = fullPath.find_last_of("/");
    if (pos == std::string::npos) {
        return std::string();
    }
    return fullPath.substr(pos + 1);
}
std::map<std::string, std::map<std::string, uint64_t>> HitraceCalculateScoped::funcMeterMap;

uint64_t HitraceCalculateScoped::bitMaskArray[8] = {0xFF00000000000000, 0x00FF000000000000, 0x0000FF0000000000,
    0x000000FF00000000, 0x00000000FF000000, 0x0000000000FF0000, 0x000000000000FF00, 0x00000000000000FF};

HitraceCalculateScoped::HitraceCalculateScoped(uint64_t tag, const std::string &value, bool parent,
    uint64_t level) : mTag(tag), start_(0), end_(0), level_(level), parent_(parent), funcName_(value)
{
    if (level_ == 0x0100000000000000) {
        //HitraceCalculateScoped::Clear();
    }
    if (parent) {
        HitraceCalculateScoped::SetEntry(value, level);
    }
    start_ = OHOS::GetTickCount();
}

HitraceCalculateScoped::~HitraceCalculateScoped()
{
    end_ = OHOS::GetTickCount();

    if (level_ > 0x0100000000000000) {
        HitraceCalculateScoped::SetMeterPerformanceMap(funcName_, end_ - start_, level_);
    }
    if (parent_) {
        HitraceCalculateScoped::CalculatePerformance(level_, end_ - start_, funcName_);
    }
    if (level_ == 0x0100000000000000) {
        APP_LOGI("HitraceCalculateScoped before call ClearMeterMap %{public}llu",
            static_cast<unsigned long long>(mTag));
        HitraceCalculateScoped::ClearMeterMap(end_ - start_, funcName_, mTag);
    }
}

void HitraceCalculateScoped::SetMeterPerformanceMap(const std::string funcName, const uint64_t spendTm,
    uint64_t level)
{
    std::string levelSuffix = std::to_string((level>>56)-1);
    uint64_t levelNum = level>>56;
    for (uint64_t i = 1; i <= levelNum - 1; i++) {
        levelSuffix += "-" + std::to_string((level&HitraceCalculateScoped::bitMaskArray[i])>>((7-i)*8));
    }
    for (auto iter = funcMeterMap.begin(); iter != funcMeterMap.end(); iter++) {
        if (iter->first.find(levelSuffix) != std::string::npos) {
            if (iter->second.find(funcName) != iter->second.end()) {
            } else {
                iter->second.insert(std::make_pair(funcName, spendTm));
            }
        }
    }
}

void HitraceCalculateScoped::Clear()
{
    if (funcMeterMap.size() > 0) {
        funcMeterMap.clear();
    }
}

void HitraceCalculateScoped::CalculatePerformance(uint64_t level, const uint64_t spendTm,
    const std::string &funcName)
{
    std::string funcPlusLevel = funcName + "-" + std::to_string(level>>56);
    uint64_t levelNum = level>>56;
    for (uint64_t i = 1; i <= levelNum; i++) {
        funcPlusLevel += "-" + std::to_string((level&HitraceCalculateScoped::bitMaskArray[i])>>((7-i)*8));
    }

    auto funcPer = funcMeterMap.find(funcPlusLevel);
    for (auto iterFun = funcPer->second.begin(); iterFun != funcPer->second.end(); iterFun++) {
        if (spendTm != 0) {
            float  percent = ((float)iterFun->second)/spendTm;
            uint64_t occupyAndPercentage = percent*100;
            occupyAndPercentage = occupyAndPercentage << 56;
            occupyAndPercentage |= iterFun->second;
            iterFun->second = occupyAndPercentage;
        } else {
            uint64_t occupyAndPercentage = 0ULL;
            iterFun->second = occupyAndPercentage;
        }
    }
}

void HitraceCalculateScoped::SetEntry(const std::string &value, uint64_t level)
{
    std::string funcPlusLevel = value + "-" + std::to_string(level>>56);
    uint64_t levelNum = level>>56;
    for (uint64_t i = 1; i <= levelNum; i++) {
        funcPlusLevel += "-" + std::to_string((level&HitraceCalculateScoped::bitMaskArray[i])>>((7-i)*8));
    }
    if (funcMeterMap.find(funcPlusLevel) == funcMeterMap.end()) {
        std::map<std::string, uint64_t> performanceMap;

        funcMeterMap.insert(std::make_pair(funcPlusLevel, performanceMap));
    }
    APP_LOGI("HitraceMeterCalculateScoped SetEntry of %{public}s", value.c_str());
}

void HitraceCalculateScoped::ClearMeterMap(uint64_t totalSpend, const std::string &funcName, uint64_t mTag)
{
    std::string performanceSummary = funcName + " performance summary:";

    APP_LOGI("|--%{public}s performance total spend %{public}llu:", funcName.c_str(),
        static_cast<unsigned long long>(totalSpend));
    for (auto iter = funcMeterMap.begin(); iter != funcMeterMap.end(); iter++) {
        std::string subKey = iter->first.substr(iter->first.find("-")+1);
        std::string levelStr = subKey.substr(0, subKey.find("-"));
        int num = stoi(levelStr);
        std::string  paddingStr = "";
        for (int i = 0; i < num; i++) {
            paddingStr += "\t";
        }
        std::string localFunName = iter->first.substr(0, iter->first.find("-"));
        APP_LOGI("|--%{public}s %{public}s", paddingStr.c_str(), localFunName.c_str());
        for (auto iterChild = iter->second.begin(); iterChild != iter->second.end(); iterChild++) {
            uint64_t spdTm = (iterChild->second&0x00FFFFFFFFFFFFFF);
            uint64_t percent = (iterChild->second>>56);
            APP_LOGI("|----%{public}s \t %{public}s spend %{public}llu occupy %{public}llu percentage.",
                paddingStr.c_str(), iterChild->first.c_str(), static_cast<unsigned long long>(spdTm),
                static_cast<unsigned long long>(percent));
        }
    }
}
}  // namespace AppExecFwk
}  // namespace OHOS