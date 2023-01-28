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

#include "installd/installd_quota_utils.h"

#include <cstdio>
#include <fstream>
#include <map>
#include <memory>
#include <sstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <linux/quota.h>
#include <sys/quota.h>
#include <fcntl.h>
#include <sys/statvfs.h>
#include <sys/ioctl.h>
#include <linux/fs.h>
#include <linux/dqblk_xfs.h>
#include <nlohmann/json.hpp>
#include "parameter.h"
#include "app_log_wrapper.h"

//#include <linux/errno.h>

namespace OHOS {
namespace AppExecFwk {
const std::string SYSTEM_PARAM_ATOMICSERVICE_DATASIZE_THRESHOLD = "persist.sys.bms.aging.policy.atomicservice.datasize.threshold";
//static const std::string  INSTALLD_BUNDLE_QUOTA_PATH = "/system/etc/installd_bundle_quota.json";
static const int64_t THRESHOLD_VAL_LEN = 20;
static std::unordered_map<std::string, std::string> mQuotaReverseMounts;
std::recursive_mutex mMountsLock;
int64_t atomicserviceDatasizeThreshold_;
/* Map of all quota mounts from target to source */
ErrCode InstalldQuotaUtils::InitialiseQuotaMounts()
{
    std::lock_guard<std::recursive_mutex> lock(mMountsLock);
    mQuotaReverseMounts.clear();
    std::ifstream in("/proc/mounts");

    if (!in.is_open()) {
        return -1;
    }
    std::string source;
    std::string target;
    std::string ignored;

    while (!in.eof()) {
        std::getline(in, source, ' ');
        std::getline(in, target, ' ');
        std::getline(in, ignored);
        if (target.compare(0, 13, "/data_mirror/") == 0) {
            continue;
        }
        if (source.compare(0, 11, "/dev/block/") == 0) {
            struct dqblk dq;
            if (quotactl(QCMD(Q_GETQUOTA, USRQUOTA), source.c_str(), 0, reinterpret_cast<char*>(&dq)) == 0) {
                APP_LOGW("luc, Found quota mount %{public}s at %{public}s", source.c_str(), target.c_str());
                mQuotaReverseMounts[target] = source;
            }
        }
    }

    return ERR_OK;
}

std::string InstalldQuotaUtils::FindQuotaDeviceForPath(const std::string &dataDirPath)
{
    APP_LOGW("luc,002.1, FindQuotaDeviceForPath");
    std::string targetDirPath = dataDirPath.substr(0, 5);
    APP_LOGW("luc,002.2, InitialiseQuotaMounts, targetDirPath:%{public}s", targetDirPath.c_str());

    std::lock_guard<std::recursive_mutex> lock(mMountsLock);
    std::string device = mQuotaReverseMounts[targetDirPath];
    return device;
}

static bool IsAtomicserviceBundleName(const std::string &bundleName)
{
    return true;
}

void InstalldQuotaUtils::InitAtomicserviceDatasizeThreshold()
{
    char szAtomicDatasizeThresholdMb[THRESHOLD_VAL_LEN] = { 0 };
    int32_t ret = GetParameter(SYSTEM_PARAM_ATOMICSERVICE_DATASIZE_THRESHOLD.c_str(), "",
        szAtomicDatasizeThresholdMb, THRESHOLD_VAL_LEN);
    APP_LOGD("ret is %{public}d, szAtomicDatasizeThresholdMb is %{public}d", ret, atoi(szAtomicDatasizeThresholdMb));
    if (ret <= 0) {
        APP_LOGE("GetParameter failed");
        char tmp[THRESHOLD_VAL_LEN] = { '1', '0', '2', '4', '\0'};
        SetParameter(SYSTEM_PARAM_ATOMICSERVICE_DATASIZE_THRESHOLD.c_str(), tmp);
        //atomicserviceDatasizeThreshold_ = 1024;
        GetParameter(SYSTEM_PARAM_ATOMICSERVICE_DATASIZE_THRESHOLD.c_str(), "",
            szAtomicDatasizeThresholdMb, THRESHOLD_VAL_LEN);
        return;
    }

    if (strcmp(szAtomicDatasizeThresholdMb, "") != 0) {
        atomicserviceDatasizeThreshold_ = atoi(szAtomicDatasizeThresholdMb);
        APP_LOGD("InstalldQuotaUtils init atomicserviceDataThreshold mb success");
    }
}

ErrCode InstalldQuotaUtils::PrepareBundleDirQuota(const std::string &bundleName, int uid, const std::string &dataPath)
{
    if (bundleName.empty() || dataPath.empty() || uid < 0) {
        APP_LOGE("Calling the function PrepareBundleDirQuota with invalid param");
        return ERR_APPEXECFWK_INSTALLD_PARAM_ERROR;
    }

    InstalldQuotaUtils::InitAtomicserviceDatasizeThreshold();

    if (!IsAtomicserviceBundleName(bundleName)) {
        APP_LOGE("luc, BundleName[%{public}s] is not atomicservice", bundleName.c_str());
        return ERR_OK;
    }
    if (atomicserviceDatasizeThreshold_ <= 0) {
        APP_LOGW("luc, BundleName[%{public}s] no need to prepare quota", bundleName.c_str());
        return ERR_OK;
    }

    return PrepareBundleDirQuota(bundleName, uid, dataPath, atomicserviceDatasizeThreshold_);
}

ErrCode InstalldQuotaUtils::PrepareBundleDirQuota(const std::string &bundleName, int uid, const std::string &dataPath, int64_t limitSizeMb)
{
    if (bundleName.empty() || dataPath.empty() || uid < 0 || limitSizeMb <= 0) {
        APP_LOGE("Calling the function PrepareBundleDirQuota with invalid param");
        return ERR_APPEXECFWK_INSTALLD_PARAM_ERROR;
    }

    APP_LOGW("luc,001, now read limitSizeMb:%{public}lld, dataPath:%{public}s, uid=%{public}d", limitSizeMb, dataPath.c_str(), uid);

    if (InitialiseQuotaMounts() != ERR_OK) {
        APP_LOGW("luc, Failed to initialise quota mounts");
        return -1;
    }

    APP_LOGW("luc,002, InitialiseQuotaMounts ok, start to FindQuotaDeviceForPath");
    const std::string device = FindQuotaDeviceForPath(dataPath);
    if (device.empty()) {
        APP_LOGI("luc, skip when device no quotas present");
        return ERR_OK;
    }

    APP_LOGW("luc,003, device=%{public}s", device.c_str());

    struct dqblk dq;
    if (quotactl(QCMD(Q_GETQUOTA, USRQUOTA), device.c_str(), uid, reinterpret_cast<char*>(&dq)) != 0) {
        APP_LOGE("luc, errno is : %{public}d, %{public}s, ESRCH:%{public}d", errno, strerror(errno), ESRCH);
        return -1;
    }

    APP_LOGW("luc,004, get dqblk ok, dq.dqb_curspace:%{public}llu", dq.dqb_curspace);
    // dqb_bhardlimit is count of 1kB blocks, dqb_curspace is bytes

    struct statvfs stat;
    if (statvfs(dataPath.c_str(), &stat) != 0) {
        APP_LOGW("luc, Failed to statvfs");
        return -1;
    }

    dq.dqb_valid = QIF_LIMITS;
    int64_t bhardlimitMax = (((static_cast<uint64_t>(stat.f_blocks) * stat.f_frsize) / 10) * 9) / QIF_DQBLKSIZE;
    dq.dqb_bhardlimit = bhardlimitMax < (limitSizeMb * 1024LL) ? bhardlimitMax : (limitSizeMb * 1024LL);
    dq.dqb_ihardlimit = (stat.f_files / 2);
    APP_LOGW("luc,005, now start quotactl set, dq.dqb_valid:%{public}d, limitSizeMb:%{public}lld, bhardlimitMax:%{public}d, dq.dqb_bhardlimit:%{public}d, dq.dqb_ihardlimit:%{public}d", dq.dqb_valid, limitSizeMb, (int)bhardlimitMax, (int)dq.dqb_bhardlimit, (int)dq.dqb_ihardlimit);
    if (quotactl(QCMD(Q_SETQUOTA, USRQUOTA), device.c_str(), uid, reinterpret_cast<char*>(&dq)) != 0) {
        APP_LOGW("luc, Failed to set hard quota for projectId");
        APP_LOGE("luc, errno is : %{public}d, %{public}s", errno, strerror(errno));
        return -1;
    } else {
        APP_LOGW("luc,006, Applied hard quotas for projectId ok");
        return ERR_OK;
    }
    //} else {
    //    APP_LOGW("luc, Hard quotas for projectId already set");
    //    return ERR_OK;
    //}
    //return ERR_OK;
}

} // AppExecFwk
} // OHOS