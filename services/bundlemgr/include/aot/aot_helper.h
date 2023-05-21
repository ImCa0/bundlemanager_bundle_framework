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

#ifndef FOUNDATION_BUNDLE_FRAMEWORK_AOT_AOT_HELPER
#define FOUNDATION_BUNDLE_FRAMEWORK_AOT_AOT_HELPER

#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

#include "appexecfwk_errors.h"
#include "aot/aot_args.h"
#include "nocopyable.h"
#include "inner_bundle_info.h"

namespace OHOS {
namespace AppExecFwk {
class AOTHelper final {
public:
    static AOTHelper& GetInstance();

    void HandleAOT(const std::unordered_map<std::string, InnerBundleInfo> &infos) const;


    void ExecuteAOT(const AOTArgs &aotArgs, ErrCode &ret) const;
private:
    AOTHelper() = default;
    ~AOTHelper() = default;
    DISALLOW_COPY_AND_MOVE(AOTHelper);

    bool IsSupportARM64() const;
    std::string GetArkProfilePath(const std::string &bundleName, const std::string &moduleName) const;
    std::optional<AOTArgs> BuildAOTArgs(const InnerBundleInfo &info, const std::string &compileMode) const;
    void HandleAOT(const InnerBundleInfo &info, const std::string &compileMode) const;


    bool CheckArgs(const AOTArgs &aotArgs) const;
    ErrCode PrepareArgs(const AOTArgs &aotArgs, AOTArgs &completeArgs) const;
    bool GetAbcFileInfo(const std::string &hapPath, uint32_t &offset, uint32_t &length) const;
    void ExecuteInChildProcess(const AOTArgs &aotArgs) const;
    void ExecuteInParentProcess(pid_t childPid, ErrCode &ret) const;
private:
    mutable std::mutex mutex_;
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_BUNDLE_FRAMEWORK_AOT_AOT_HELPER
