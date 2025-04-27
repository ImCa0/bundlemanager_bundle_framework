/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_ON_DEMAND_INSTALL_DATA_STORAGE_RDB_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_ON_DEMAND_INSTALL_DATA_STORAGE_RDB_H

#include "pre_install_bundle_info.h"
#include "rdb_data_manager.h"

namespace OHOS {
namespace AppExecFwk {
class OnDemandInstallDataStorageRdb : public std::enable_shared_from_this<OnDemandInstallDataStorageRdb>  {
public:
    OnDemandInstallDataStorageRdb();
    ~OnDemandInstallDataStorageRdb();

    /**
     * @brief Save the preInstall bundle data corresponding to the device Id of the bundle name to KvStore.
     * @param preInstallBundleInfo Indicates the PreInstallBundleInfo object to be save.
     * @return Returns true if the data is successfully saved; returns false otherwise.
     */
    bool SaveOnDemandInstallBundleInfo(const PreInstallBundleInfo &preInstallBundleInfo);
    /**
     * @brief Delete the bundle data corresponding to the device Id of the bundle name to KvStore.
     * @param preInstallBundleInfo Indicates the InnerBundleInfo object to be Delete.
     * @return Returns true if the data is successfully deleted; returns false otherwise.
     */
    bool DeleteOnDemandInstallBundleInfo(const PreInstallBundleInfo &preInstallBundleInfo);
    /**
     * @brief Obtains the PreInstallBundleInfo objects provided by bundleName.
     * @param preInstallBundleInfo Indicates information about the PreInstallBundleInfo.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool GetOnDemandInstallBundleInfo(const std::string &bundleName,
        PreInstallBundleInfo &preInstallBundleInfo);
    /**
     * @brief Obtains the PreInstallBundleInfos.
     * @param preInstallBundleInfos Indicates information about the PreInstallBundleInfo.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool GetAllOnDemandInstallBundleInfos(std::vector<PreInstallBundleInfo> &preInstallBundleInfos);

private:
    void TransformStrToInfo(
        const std::map<std::string, std::string> &datas,
        std::vector<PreInstallBundleInfo> &preInstallBundleInfos);
    void UpdateDataBase(std::map<std::string, PreInstallBundleInfo> &infos);

    std::shared_ptr<RdbDataManager> rdbDataManager_ = nullptr;
};
} // namespace AppExecFwk
} // namespace OHOS
#endif // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_ON_DEMAND_INSTALL_DATA_STORAGE_RDB_H
 