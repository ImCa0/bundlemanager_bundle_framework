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

#define private public
#include <fstream>
#include <gtest/gtest.h>
#include <set>
#include <sstream>
#include <string>

#include "bundle_installer_host.h"
#include "bundle_mgr_service.h"
#include "bundle_mgr_proxy.h"
#include "bundle_permission_mgr.h"
#include "bundle_verify_mgr.h"
#include "inner_bundle_info.h"
#include "installd/installd_service.h"
#include "installd_client.h"
#include "mock_status_receiver.h"
#include "permission_define.h"

using namespace testing::ext;
using namespace std::chrono_literals;
using namespace OHOS;
using namespace OHOS::AppExecFwk;
using namespace OHOS::Security;

namespace OHOS {
namespace {
const std::string NORMAL_BUNDLE_PATH = "/data/test/resource/bms/proxy_data_bundle/proxyDataNormal.hap";
const std::string SYSTEM_BUNDLE_PATH = "/data/test/resource/bms/proxy_data_bundle/proxyDataSystem.hap";
const std::string NORMAL_BUNDLE_NAME = "com.test.proxyDataNormal";
const std::string SYSTEM_BUNDLE_NAME = "com.test.proxyDataSystem";
const std::string MODULE_NAME = "module01";
const int32_t USER_ID = 100;
const int32_t WAIT_TIME = 5; // init mocked bms
}  // namespace

class BmsBundleProxyDataTest : public testing::Test {
public:
    BmsBundleProxyDataTest();
    ~BmsBundleProxyDataTest();
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
    ErrCode InstallBundle(const std::string &bundlePath) const;
    ErrCode UnInstallBundle(const std::string &bundleName) const;
    void StartInstalldService() const;
    void StartBundleService();
private:
    static sptr<BundleMgrProxy> GetBundleMgrProxy();
    std::shared_ptr<InstalldService> installdService_ = std::make_shared<InstalldService>();
    std::shared_ptr<BundleMgrService> bundleMgrService_ = DelayedSingleton<BundleMgrService>::GetInstance();
};

BmsBundleProxyDataTest::BmsBundleProxyDataTest()
{}

BmsBundleProxyDataTest::~BmsBundleProxyDataTest()
{}

void BmsBundleProxyDataTest::SetUpTestCase()
{}

void BmsBundleProxyDataTest::TearDownTestCase()
{}

void BmsBundleProxyDataTest::SetUp()
{
    StartBundleService();
    StartInstalldService();
    InstallBundle(SYSTEM_BUNDLE_PATH);
}

void BmsBundleProxyDataTest::TearDown()
{
    UnInstallBundle(NORMAL_BUNDLE_PATH);
    UnInstallBundle(SYSTEM_BUNDLE_PATH);
}

ErrCode BmsBundleProxyDataTest::InstallBundle(const std::string &bundlePath) const
{
    if (!bundleMgrService_) {
        return ERR_APPEXECFWK_INSTALL_INTERNAL_ERROR;
    }
    auto installer = bundleMgrService_->GetBundleInstaller();
    if (!installer) {
        EXPECT_FALSE(true) << "the installer is nullptr";
        return ERR_APPEXECFWK_INSTALL_INTERNAL_ERROR;
    }
    sptr<MockStatusReceiver> receiver = new (std::nothrow) MockStatusReceiver();
    if (!receiver) {
        EXPECT_FALSE(true) << "the receiver is nullptr";
        return ERR_APPEXECFWK_INSTALL_INTERNAL_ERROR;
    }
    InstallParam installParam;
    installParam.installFlag = InstallFlag::REPLACE_EXISTING;
    installParam.userId = USER_ID;
    bool result = installer->Install(bundlePath, installParam, receiver);
    EXPECT_TRUE(result);
    return receiver->GetResultCode();
}

ErrCode BmsBundleProxyDataTest::UnInstallBundle(const std::string &bundleName) const
{
    if (!bundleMgrService_) {
        return ERR_APPEXECFWK_UNINSTALL_BUNDLE_MGR_SERVICE_ERROR;
    }
    auto installer = bundleMgrService_->GetBundleInstaller();
    if (!installer) {
        EXPECT_FALSE(true) << "the installer is nullptr";
        return ERR_APPEXECFWK_INSTALL_INTERNAL_ERROR;
    }
    sptr<MockStatusReceiver> receiver = new (std::nothrow) MockStatusReceiver();
    if (!receiver) {
        EXPECT_FALSE(true) << "the receiver is nullptr";
        return ERR_APPEXECFWK_INSTALL_INTERNAL_ERROR;
    }
    InstallParam installParam;
    installParam.installFlag = InstallFlag::NORMAL;
    installParam.userId = USER_ID;
    bool result = installer->Uninstall(bundleName, installParam, receiver);
    EXPECT_TRUE(result);
    return receiver->GetResultCode();
}

void BmsBundleProxyDataTest::StartInstalldService() const
{
    if (!installdService_->IsServiceReady()) {
        installdService_->Start();
    }
}

void BmsBundleProxyDataTest::StartBundleService()
{
    if (!bundleMgrService_->IsServiceReady()) {
        bundleMgrService_->OnStart();
        std::this_thread::sleep_for(std::chrono::seconds(WAIT_TIME));
    }
}

sptr<BundleMgrProxy> BmsBundleProxyDataTest::GetBundleMgrProxy()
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
    return iface_cast<BundleMgrProxy>(remoteObject);
}

/**
 * @tc.number: BmsBundleProxyData_0100
 * @tc.name: test GetProxyDataInfos
 * @tc.desc: 1. call GetProxyDataInfos, return error code
 */
HWTEST_F(BmsBundleProxyDataTest, BmsBundleProxyData_0100, Function | SmallTest | Level1)
{
    auto bundleMgr = GetBundleMgrProxy();
    EXPECT_NE(bundleMgr, nullptr);
    std::vector<ProxyData> proxyDatas;
    ErrCode ret = bundleMgr->GetProxyDataInfos(NORMAL_BUNDLE_NAME, MODULE_NAME, proxyDatas);
    EXPECT_EQ(ret, ERR_BUNDLE_MANAGER_BUNDLE_NOT_EXIST);
    ret = bundleMgr->GetProxyDataInfos(NORMAL_BUNDLE_NAME, Constants::EMPTY_STRING, proxyDatas);
    EXPECT_EQ(ret, ERR_BUNDLE_MANAGER_BUNDLE_NOT_EXIST);
}

/**
 * @tc.number: BmsBundleProxyData_0200
 * @tc.name: test GetProxyDataInfos
 * @tc.desc: 1. call GetProxyDataInfos, return ok
 */
HWTEST_F(BmsBundleProxyDataTest, BmsBundleProxyData_0200, Function | SmallTest | Level1)
{
    auto bundleMgr = GetBundleMgrProxy();
    EXPECT_NE(bundleMgr, nullptr);
    std::vector<ProxyData> proxyDatas;
    ErrCode ret = bundleMgr->GetProxyDataInfos(SYSTEM_BUNDLE_NAME, MODULE_NAME, proxyDatas);
    EXPECT_EQ(ret, ERR_OK);
    ret = bundleMgr->GetProxyDataInfos(SYSTEM_BUNDLE_NAME, Constants::EMPTY_STRING, proxyDatas);
    EXPECT_EQ(ret, ERR_OK);
}

/**
 * @tc.number: BmsBundleProxyData_0300
 * @tc.name: test GetProxyDataInfos
 * @tc.desc: 1. call GetProxyDataInfos, return ok
 */
HWTEST_F(BmsBundleProxyDataTest, BmsBundleProxyData_0300, Function | SmallTest | Level1)
{
    ErrCode ret = InstallBundle(NORMAL_BUNDLE_PATH);
    EXPECT_EQ(ret, ERR_APPEXECFWK_INSTALL_CHECK_PROXY_DATA_PERMISSION_FAILED);
}

/**
 * @tc.number: BmsBundleProxyData_0300
 * @tc.name: test GetAllProxyDataInfos
 * @tc.desc: 1. call GetProxyDataInfos, return false
 */
HWTEST_F(BmsBundleProxyDataTest, BmsBundleProxyData_0400, Function | SmallTest | Level1)
{
    auto bundleMgr = GetBundleMgrProxy();
    EXPECT_NE(bundleMgr, nullptr);
    std::vector<ProxyData> proxyDatas;
    ErrCode ret = bundleMgr->GetAllProxyDataInfos(proxyDatas);
    EXPECT_EQ(ret, ERR_OK);
}
} // OHOS