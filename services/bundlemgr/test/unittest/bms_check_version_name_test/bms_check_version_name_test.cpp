/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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
#include <gtest/gtest.h>
#include <sstream>
#include <string>

#include "application_info.h"
#include "bundle_info.h"
#include "bundle_installer_host.h"
#include "bundle_mgr_service.h"
#include "bundle_permission_mgr.h"
#include "bundle_verify_mgr.h"
#include "inner_bundle_info.h"
#include "installd/installd_service.h"
#include "installd_client.h"
#include "mock_status_receiver.h"
#include "parameter.h"
#include "permission_define.h"
#include "remote_ability_info.h"
#include "scope_guard.h"

using namespace testing::ext;
using namespace std::chrono_literals;
using namespace OHOS;
using namespace OHOS::AppExecFwk;
using namespace OHOS::Security;

namespace OHOS {
namespace {
const std::string BUNDLE_NAME = "com.example.check.versionname";
const int32_t USERID = 100;
const int32_t WAIT_TIME = 5; // init mocked bms
// test hap with so
const std::string HAP_CHECK_FEATURE_VERSION_NAME_ENTRY100 =
    "/data/test/resource/bms/bundle_check_version_name/checkFeatureVersionNameEntry100.hap";
const std::string HAP_CHECK_FEATURE_VERSION_NAME_FEATURE100 =
    "/data/test/resource/bms/bundle_check_version_name/checkFeatureVersionNameFeature100.hap";
const std::string HAP_CHECK_FEATURE_VERSION_NAME_ENTRY101 =
    "/data/test/resource/bms/bundle_check_version_name/checkFeatureVersionNameEntry101.hap";
const std::string HAP_CHECK_FEATURE_VERSION_NAME_FEATURE101 =
    "/data/test/resource/bms/bundle_check_version_name/checkFeatureVersionNameFeature101.hap";
const std::string COMPRESS_NATIVE_LIBS = "persist.bms.supportCompressNativeLibs";
}  // namespace

class BmsCheckVersionNameTest : public testing::Test {
public:
    BmsCheckVersionNameTest();
    ~BmsCheckVersionNameTest();
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
    ErrCode InstallBundle(const std::string &bundlePath) const;
    ErrCode UpdateBundle(const std::string &bundlePath) const;
    ErrCode UnInstallBundle(const std::string &bundleName) const;
    const std::shared_ptr<BundleDataMgr> GetBundleDataMgr() const;
    void StartInstalldService() const;
    void StartBundleService();

private:
    static std::shared_ptr<InstalldService> installdService_;
    static std::shared_ptr<BundleMgrService> bundleMgrService_;
};

std::shared_ptr<BundleMgrService> BmsCheckVersionNameTest::bundleMgrService_ =
    DelayedSingleton<BundleMgrService>::GetInstance();

std::shared_ptr<InstalldService> BmsCheckVersionNameTest::installdService_ =
    std::make_shared<InstalldService>();

BmsCheckVersionNameTest::BmsCheckVersionNameTest()
{}

BmsCheckVersionNameTest::~BmsCheckVersionNameTest()
{}

void BmsCheckVersionNameTest::SetUpTestCase()
{}

void BmsCheckVersionNameTest::TearDownTestCase()
{
    bundleMgrService_->OnStop();
}

void BmsCheckVersionNameTest::SetUp()
{
    StartInstalldService();
    StartBundleService();
    // set "persist.bms.supportCompressNativeLibs"
    SetParameter(COMPRESS_NATIVE_LIBS.c_str(), "true");
}

void BmsCheckVersionNameTest::TearDown()
{}

ErrCode BmsCheckVersionNameTest::InstallBundle(const std::string &bundlePath) const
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
    installParam.installFlag = InstallFlag::NORMAL;
    installParam.userId = USERID;
    bool result = installer->Install(bundlePath, installParam, receiver);
    EXPECT_TRUE(result);
    return receiver->GetResultCode();
}

ErrCode BmsCheckVersionNameTest::UpdateBundle(const std::string &bundlePath) const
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
    installParam.userId = USERID;
    bool result = installer->Install(bundlePath, installParam, receiver);
    EXPECT_TRUE(result);
    return receiver->GetResultCode();
}

ErrCode BmsCheckVersionNameTest::UnInstallBundle(const std::string &bundleName) const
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
    installParam.userId = USERID;
    bool result = installer->Uninstall(bundleName, installParam, receiver);
    EXPECT_TRUE(result);
    return receiver->GetResultCode();
}

void BmsCheckVersionNameTest::StartInstalldService() const
{
    if (!installdService_->IsServiceReady()) {
        installdService_->Start();
    }
}

void BmsCheckVersionNameTest::StartBundleService()
{
    if (!bundleMgrService_->IsServiceReady()) {
        bundleMgrService_->OnStart();
        bundleMgrService_->GetDataMgr()->AddUserId(USERID);
        std::this_thread::sleep_for(std::chrono::seconds(WAIT_TIME));
    }
}

const std::shared_ptr<BundleDataMgr> BmsCheckVersionNameTest::GetBundleDataMgr() const
{
    return bundleMgrService_->GetDataMgr();
}

/**
 * @tc.number: BmsCheckVersionNameTest
 * Function: GetApplicationInfo
 * @tc.name: test can create accessTokenId
 * @tc.desc: 1. system running normally
 *           2. install a hap, update it
 *           3. test the accessTokenId
 */
HWTEST_F(BmsCheckVersionNameTest, BmsBundleAccessTokenId_0500, Function | SmallTest | Level0)
{
    ErrCode installResult = InstallBundle(HAP_CHECK_FEATURE_VERSION_NAME_ENTRY100); // system app
    EXPECT_EQ(installResult, ERR_OK);
    auto dataMgr = GetBundleDataMgr();
    EXPECT_NE(dataMgr, nullptr);
    ApplicationInfo info;
    bool result = dataMgr->GetApplicationInfo(BUNDLE_NAME, ApplicationFlag::GET_BASIC_APPLICATION_INFO, USERID, info);
    EXPECT_TRUE(result);
    ErrCode updateResult = UpdateBundle(HAP_CHECK_FEATURE_VERSION_NAME_ENTRY100); // normal app
    EXPECT_EQ(updateResult, ERR_OK);
    ApplicationInfo info2;
    result = dataMgr->GetApplicationInfo(BUNDLE_NAME, ApplicationFlag::GET_BASIC_APPLICATION_INFO, USERID, info2);
    EXPECT_TRUE(result);
    EXPECT_EQ(info.accessTokenId, info2.accessTokenId);
    EXPECT_EQ(info.accessTokenIdEx, info2.accessTokenIdEx);
    ErrCode unInstallResult = UnInstallBundle(BUNDLE_NAME);
    EXPECT_EQ(unInstallResult, ERR_OK);
}


/**
 * @tc.number: BmsCheckVersionNameTest
 * Function: GetApplicationInfo
 * @tc.name: test can create accessTokenId
 * @tc.desc: 1. system running normally
 *           2. install a hap, update it
 *           3. test the accessTokenId
 */
HWTEST_F(BmsCheckVersionNameTest, BmsBundleAccessTokenId_0501, Function | SmallTest | Level0)
{
    ErrCode installResult = InstallBundle(HAP_CHECK_FEATURE_VERSION_NAME_ENTRY100); // system app
    EXPECT_EQ(installResult, ERR_OK);
    auto dataMgr = GetBundleDataMgr();
    EXPECT_NE(dataMgr, nullptr);
    ApplicationInfo info;
    bool result = dataMgr->GetApplicationInfo(BUNDLE_NAME, ApplicationFlag::GET_BASIC_APPLICATION_INFO, USERID, info);
    EXPECT_TRUE(result);
    ErrCode updateResult = UpdateBundle(HAP_CHECK_FEATURE_VERSION_NAME_ENTRY100); // normal app
    EXPECT_EQ(updateResult, ERR_OK);
    ApplicationInfo info2;
    result = dataMgr->GetApplicationInfo(BUNDLE_NAME, ApplicationFlag::GET_BASIC_APPLICATION_INFO, USERID, info2);
    EXPECT_TRUE(result);
    EXPECT_EQ(info.accessTokenId, info2.accessTokenId);
    EXPECT_EQ(info.accessTokenIdEx, info2.accessTokenIdEx);
    ErrCode unInstallResult = UnInstallBundle(BUNDLE_NAME);
    EXPECT_EQ(unInstallResult, ERR_OK);
}
} // OHOS
