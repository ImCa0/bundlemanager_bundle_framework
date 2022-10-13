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

#include <fstream>
#include <future>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <vector>

#include <gtest/gtest.h>

#include "app_log_wrapper.h"
#include "bundle_info.h"
#include "bundle_installer_interface.h"
#include "bundle_mgr_client.h"
#include "bundle_mgr_interface.h"
#include "common_event_manager.h"
#include "common_event_subscriber.h"
#include "common_event_support.h"
#include "datetime_ex.h"
#include "iservice_registry.h"
#include "status_receiver_host.h"
#include "system_ability_definition.h"

using namespace testing::ext;
using namespace OHOS::EventFwk;
using OHOS::AAFwk::Want;

namespace OHOS {
namespace AppExecFwk {
namespace {
std::mutex mtx_;
const std::string THIRD_PATH = "/data/test/bms_bundle/";
const std::string BUNDLE_NAME = "com.example.ohosproject.hmservice";
const std::string MSG_SUCCESS = "[SUCCESS]";
const std::string OPERATION_FAILURE = "Failure";
const std::string OPERATION_SUCCESS = "Success";
const std::string BUNDLE_DATA_DIR1 = "/data/app/el1/100/base/";
const std::string BUNDLE_DATA_DIR2 = "/data/app/el1/100/database/";
const std::string BUNDLE_DATA_DIR3 = "/data/app/el2/100/base/";
const std::string BUNDLE_DATA_DIR4 = "/data/app/el2/100/database/";
const std::string ACCESS_TOKEN_ID = "accessTokenId";
const int32_t TIMEOUT = 10;
const std::string APPID = "com.third.hiworld.example1_BNtg4JBClbl92Rgc3jm/"
    "RfcAdrHXaM8F0QOiwVEhnV5ebE5jNIYnAx+weFRT3QTyUjRNdhmc2aAzWyi+5t5CoBM=";
} // namespace

class StatusReceiverImpl : public StatusReceiverHost {
public:
    StatusReceiverImpl();
    virtual ~StatusReceiverImpl() override;
    virtual void OnStatusNotify(const int32_t progress) override;
    virtual void OnFinished(const int32_t resultCode, const std::string &resultMsg) override;
    std::string GetResultMsg() const;

private:
    mutable std::promise<std::string> resultMsgSignal_;
    int32_t iProgress_ = 0;

    DISALLOW_COPY_AND_MOVE(StatusReceiverImpl);
};

StatusReceiverImpl::StatusReceiverImpl()
{
    APP_LOGI("create status receiver instance");
}

StatusReceiverImpl::~StatusReceiverImpl()
{
    APP_LOGI("destroy status receiver instance");
}

void StatusReceiverImpl::OnStatusNotify(const int32_t progress)
{
    iProgress_ = progress;
    APP_LOGI("OnStatusNotify progress:%{public}d", progress);
}

void StatusReceiverImpl::OnFinished(const int32_t resultCode, const std::string &resultMsg)
{
    APP_LOGD("on finished result is %{public}d, %{public}s", resultCode, resultMsg.c_str());
    resultMsgSignal_.set_value(resultMsg);
}

std::string StatusReceiverImpl::GetResultMsg() const
{
    auto future = resultMsgSignal_.get_future();
    std::chrono::seconds timeout(TIMEOUT);
    if (future.wait_for(timeout) == std::future_status::timeout) {
        return OPERATION_FAILURE + " timeout";
    }
    std::string resultMsg = future.get();
    if (resultMsg == MSG_SUCCESS) {
        return OPERATION_SUCCESS;
    }
    return OPERATION_FAILURE + resultMsg;
}

class CommonEventSubscriberTest : public CommonEventSubscriber {
public:
    explicit CommonEventSubscriberTest(const CommonEventSubscribeInfo &subscribeInfo);
    virtual ~CommonEventSubscriberTest() {};
    virtual void OnReceiveEvent(const CommonEventData &data);
};

CommonEventSubscriberTest::CommonEventSubscriberTest(const CommonEventSubscribeInfo &subscribeInfo)
    : CommonEventSubscriber(subscribeInfo)
{}

void CommonEventSubscriberTest::OnReceiveEvent(const CommonEventData &data)
{
    return;
}

class BundleMgrAppControlTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
    static void InstallBundle(
        const std::string &bundleFilePath, const InstallFlag installFlag, std::string &installMsg,
        const int32_t userId);
    static void UninstallBundle(const std::string &bundleName, std::string &uninstallMsg, const int32_t userId);
    static void CheckPathAreExisted(const std::string &bundleName, int32_t appIndex);
    static void CheckPathAreNonExisted(const std::string &bundleName, int32_t appIndex);
    static sptr<IBundleMgr> GetBundleMgrProxy();
    static sptr<IBundleInstaller> GetInstallerProxy();
};

void BundleMgrAppControlTest::SetUpTestCase()
{}

void BundleMgrAppControlTest::TearDownTestCase()
{}

void BundleMgrAppControlTest::SetUp()
{}

void BundleMgrAppControlTest::TearDown()
{}

sptr<IBundleMgr> BundleMgrAppControlTest::GetBundleMgrProxy()
{
    sptr<ISystemAbilityManager> systemAbilityManager =
        SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (!systemAbilityManager) {
        APP_LOGE("fail to get system ability mgr.");
        return nullptr;
    }

    sptr<IRemoteObject> remoteObject = systemAbilityManager->GetSystemAbility(BUNDLE_MGR_SERVICE_SYS_ABILITY_ID);
    if (!remoteObject) {
        APP_LOGE("fail to get bundle manager proxy.");
        return nullptr;
    }

    APP_LOGI("get bundle manager proxy success.");
    return iface_cast<IBundleMgr>(remoteObject);
}

sptr<IBundleInstaller> BundleMgrAppControlTest::GetInstallerProxy()
{
    sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
    if (!bundleMgrProxy) {
        APP_LOGE("bundle mgr proxy is nullptr.");
        return nullptr;
    }

    sptr<IBundleInstaller> installerProxy = bundleMgrProxy->GetBundleInstaller();
    if (!installerProxy) {
        APP_LOGE("fail to get bundle installer proxy");
        return nullptr;
    }

    APP_LOGI("get bundle installer proxy success.");
    return installerProxy;
}

void BundleMgrAppControlTest::InstallBundle(
    const std::string &bundleFilePath, const InstallFlag installFlag, std::string &installMsg,
    const int32_t userId = Constants::ALL_USERID)
{
    sptr<IBundleInstaller> installerProxy = GetInstallerProxy();
    if (!installerProxy) {
        APP_LOGE("get bundle installer Failure.");
        installMsg = "Failure";
        return;
    }

    InstallParam installParam;
    installParam.installFlag = installFlag;
    if (userId != 0) {
        installParam.userId = userId;
    }
    sptr<StatusReceiverImpl> statusReceiver(new (std::nothrow) StatusReceiverImpl());
    EXPECT_NE(statusReceiver, nullptr);
    bool installResult = installerProxy->Install(bundleFilePath, installParam, statusReceiver);
    EXPECT_TRUE(installResult);
    installMsg = statusReceiver->GetResultMsg();
}

void BundleMgrAppControlTest::UninstallBundle(
    const std::string &bundleName, std::string &uninstallMsg, const int32_t userId = Constants::ALL_USERID)
{
    sptr<IBundleInstaller> installerProxy = GetInstallerProxy();
    if (!installerProxy) {
        APP_LOGE("get bundle installer Failure.");
        uninstallMsg = "Failure";
        return;
    }

    sptr<StatusReceiverImpl> statusReceiver(new (std::nothrow) StatusReceiverImpl());
    EXPECT_NE(statusReceiver, nullptr);
    InstallParam installParam;
    if (userId != 0) {
        installParam.userId = userId;
    }
    bool uninstallResult = installerProxy->Uninstall(bundleName, installParam, statusReceiver);
    EXPECT_TRUE(uninstallResult);
    uninstallMsg = statusReceiver->GetResultMsg();
}

void BundleMgrAppControlTest::CheckPathAreExisted(const std::string &bundleName, int32_t appIndex)
{
    auto innerBundleName = bundleName + Constants::FILE_UNDERLINE + std::to_string(appIndex);
    auto dataPath = BUNDLE_DATA_DIR1 + innerBundleName;
    int32_t ret = access(dataPath.c_str(), F_OK);
    EXPECT_EQ(ret, 0);

    dataPath = BUNDLE_DATA_DIR2 + innerBundleName;
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_EQ(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/cache";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_EQ(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/files";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_EQ(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/haps";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_EQ(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/preferences";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_EQ(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/temp";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_EQ(ret, 0);

    dataPath = BUNDLE_DATA_DIR4 + innerBundleName;
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_EQ(ret, 0);
}

void BundleMgrAppControlTest::CheckPathAreNonExisted(const std::string &bundleName, int32_t appIndex)
{
    auto innerBundleName = bundleName + Constants::FILE_UNDERLINE + std::to_string(appIndex);
    auto dataPath = BUNDLE_DATA_DIR1 + innerBundleName;
    int32_t ret = access(dataPath.c_str(), F_OK);
    EXPECT_NE(ret, 0);

    dataPath = BUNDLE_DATA_DIR2 + innerBundleName;
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_NE(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/cache";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_NE(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/el3";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_NE(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/el4";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_NE(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/haps";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_NE(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/preferences";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_NE(ret, 0);

    dataPath = BUNDLE_DATA_DIR3 + innerBundleName + "/temp";
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_NE(ret, 0);

    dataPath = BUNDLE_DATA_DIR4 + innerBundleName;
    ret = access(dataPath.c_str(), F_OK);
    EXPECT_NE(ret, 0);
}

/**
 * @tc.number: DisposedStatus_0100
 * @tc.name: test setting disposed status
 * @tc.require: issueI5MZ8C
 * @tc.desc: 1.SetDisposedStatus test
 */
HWTEST_F(BundleMgrAppControlTest, DisposedStatus_0100, Function | SmallTest | Level1)
{
    auto bundleMgrProxy = GetBundleMgrProxy();
    sptr<IAppControlMgr> appControlProxy = bundleMgrProxy->GetAppControlProxy();
    Want want;
    want.SetAction("action.system.home");
    auto res = appControlProxy->SetDisposedStatus(APPID, want);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.number: DisposedStatus_0200
 * @tc.name: test deleting disposed status
 * @tc.require: issueI5MZ8C
 * @tc.desc: 1.DeleteDisposedStatus test
 */
HWTEST_F(BundleMgrAppControlTest, DisposedStatus_0200, Function | SmallTest | Level1)
{
    auto bundleMgrProxy = GetBundleMgrProxy();
    sptr<IAppControlMgr> appControlProxy = bundleMgrProxy->GetAppControlProxy();
    auto res = appControlProxy->DeleteDisposedStatus(APPID);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.number: DisposedStatus_0300
 * @tc.name: test getting disposed status
 * @tc.require: issueI5MZ8C
 * @tc.desc: 1.GetDisposedStatus test
 */
HWTEST_F(BundleMgrAppControlTest, DisposedStatus_0300, Function | SmallTest | Level1)
{
    auto bundleMgrProxy = GetBundleMgrProxy();
    sptr<IAppControlMgr> appControlProxy = bundleMgrProxy->GetAppControlProxy();
    Want want;
    want.SetAction("action.system.home");
    auto res = appControlProxy->SetDisposedStatus(APPID, want);
    EXPECT_EQ(res, ERR_OK);
    res = appControlProxy->GetDisposedStatus(APPID, want);
    EXPECT_EQ(res, ERR_OK);
    EXPECT_EQ(want.GetAction(), "action.system.home");
}
} // AppExecFwk
} // OHOS