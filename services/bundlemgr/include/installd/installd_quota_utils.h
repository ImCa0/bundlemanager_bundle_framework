/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_INSTALLD_QUOTA_UTILS_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_INSTALLD_QUOTA_UTILS_H

#include "appexecfwk_errors.h"
#include <string>


namespace OHOS {
namespace AppExecFwk {
class InstalldQuotaUtils {
public:
    static ErrCode PrepareBundleDirQuota(const std::string &bundleName, int uid, const std::string &dataPath);
    static ErrCode PrepareBundleDirQuota(const std::string &bundleName, int uid, const std::string &dataPath, int64_t limitSizeMb);

private:
    static void InitAtomicserviceDatasizeThreshold();
    static std::string FindQuotaDeviceForPath(const std::string &dataDirPath);
    static ErrCode InitialiseQuotaMounts();

    
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_INSTALLD_QUOTA_UTILS_H