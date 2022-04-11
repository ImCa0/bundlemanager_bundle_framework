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
#include <gtest/gtest.h>
#include <sstream>
#include <string>

#include "bundle_info.h"
#include "bundle_installer_host.h"
#include "bundle_mgr_service.h"
#include "bundle_permission_mgr.h"
#include "bundle_verify_mgr.h"
#include "foundation/appexecfwk/standard/interfaces/innerkits/appexecfwk_base/include/permission_def.h"
#include "inner_bundle_info.h"
#include "installd/installd_service.h"
#include "installd_client.h"
#include "mock_status_receiver.h"

using namespace testing::ext;
using namespace std::chrono_literals;
using namespace OHOS;
using namespace OHOS::AppExecFwk;
using namespace OHOS::Security;
using namespace OHOS::DistributedKv;


namespace {
std::string BUNDLE_NAME {"com.example.bmsgrantpermission"};
std::string LAUNCHER_BUNDLE_NAME {"com.ohos.systemui"};
const std::string BUNDLE_HAP_NAME = "storage.hap";
const std::string HAP_FILE_PATH = "/data/test/resource/bms/bundle_distributed/";
constexpr int32_t USER_ID {100};
const int32_t USERID = 100;
const int32_t WAIT_TIME = 5; // init mocked bms
}  // namespace

class BmsDistributedDataStorageTest : public testing::Test {
public:
    BmsDistributedDataStorageTest();
    ~BmsDistributedDataStorageTest();
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
    const std::shared_ptr<DistributedDataStorage> GetDistributedDataStorage() const;
    ErrCode InstallBundle(const std::string &bundlePath) const;
    ErrCode InstallBundle_ERR(const std::string &bundlePath) const;
    ErrCode UnInstallBundle(const std::string &bundleName) const;
    const std::shared_ptr<BundleDataMgr> GetBundleDataMgr() const;
    void StartInstalldService() const;
    void StartBundleService();
private:
    std::shared_ptr<InstalldService> installdService_ = std::make_shared<InstalldService>();
    std::shared_ptr<BundleMgrService> bundleMgrService_ = DelayedSingleton<BundleMgrService>::GetInstance();
    std::shared_ptr<DistributedDataStorage> distributedDataStorage_ = DistributedDataStorage::GetInstance();

};

BmsDistributedDataStorageTest::BmsDistributedDataStorageTest()
{}

BmsDistributedDataStorageTest::~BmsDistributedDataStorageTest()
{}

void BmsDistributedDataStorageTest::SetUpTestCase()
{}

void BmsDistributedDataStorageTest::TearDownTestCase()
{}

void BmsDistributedDataStorageTest::SetUp()
{
    StartInstalldService();
    StartBundleService();
}

void BmsDistributedDataStorageTest::TearDown()
{}

ErrCode BmsDistributedDataStorageTest::InstallBundle(const std::string &bundlePath) const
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

ErrCode BmsDistributedDataStorageTest::InstallBundle_ERR(const std::string &bundlePath) const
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
    installParam.userId = 1000;
    bool result = installer->Install(bundlePath, installParam, receiver);
    EXPECT_TRUE(result);
    return receiver->GetResultCode();
}

ErrCode BmsDistributedDataStorageTest::UnInstallBundle(const std::string &bundleName) const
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

void BmsDistributedDataStorageTest::StartInstalldService() const
{
    if (!installdService_->IsServiceReady()) {
        installdService_->Start();
    }
}

void BmsDistributedDataStorageTest::StartBundleService()
{
    if (!bundleMgrService_->IsServiceReady()) {
        bundleMgrService_->OnStart();
        std::this_thread::sleep_for(std::chrono::seconds(WAIT_TIME));
    }
}

const std::shared_ptr<BundleDataMgr> BmsDistributedDataStorageTest::GetBundleDataMgr() const
{
    return bundleMgrService_->GetDataMgr();
}

const std::shared_ptr<DistributedDataStorage> BmsDistributedDataStorageTest::GetDistributedDataStorage() const
{
    return distributedDataStorage_;
}

/**
 * @tc.number: QueryStroageDistributeInfo_0100
 * @tc.name: test bundle DistributedBundleInfo can be query
 * @tc.desc: 1.a hap was successfully installed
 *           2.can query DistributedBundleInfo UserInfo with correct UserId
 *           3.uninstall succeeded
 *
 */
HWTEST_F(BmsDistributedDataStorageTest, QueryStroageDistributeInfo_0100, Function | SmallTest | Level0)
{
    std::string bundleFile = HAP_FILE_PATH + BUNDLE_HAP_NAME;
    ErrCode installResult = InstallBundle(bundleFile);
    EXPECT_EQ(installResult, ERR_OK);

    auto dataStorage =  GetDistributedDataStorage();
    
    DistributedKv::DistributedKvDataManager dataManager;
    DeviceInfo deviceInfo;
    dataManager.GetLocalDevice(deviceInfo);

    DistributedBundleInfo getInfo;
    bool result = dataStorage->QueryStroageDistributeInfo(BUNDLE_NAME, USER_ID, deviceInfo.deviceId, getInfo);
    EXPECT_TRUE(result);

    ErrCode unInstallResult = UnInstallBundle(BUNDLE_NAME);
    EXPECT_EQ(unInstallResult, ERR_OK);

}

/**
 * @tc.number: QueryStroageDistributeInfo_0200
 * @tc.name: test bundle DistributedBundleInfo can be query
 * @tc.desc: 1.a hap was successfully installed
 *           2.can not query DistributedBundleInfo UserInfo with incorrect networkid
 *           3.uninstall succeeded
 *
 */
HWTEST_F(BmsDistributedDataStorageTest, QueryStroageDistributeInfo_0200, Function | SmallTest | Level0)
{
    std::string bundleFile = HAP_FILE_PATH + BUNDLE_HAP_NAME;
    ErrCode installResult = InstallBundle(bundleFile);
    EXPECT_EQ(installResult, ERR_OK);

    auto dataStorage =  GetDistributedDataStorage();
    
    DistributedKv::DistributedKvDataManager dataManager;
    DeviceInfo deviceInfo;
    dataManager.GetLocalDevice(deviceInfo);

    DistributedBundleInfo getInfo;
    bool result = dataStorage->QueryStroageDistributeInfo(BUNDLE_NAME, USER_ID, "", getInfo);
    EXPECT_FALSE(result);

    ErrCode unInstallResult = UnInstallBundle(BUNDLE_NAME);
    EXPECT_EQ(unInstallResult, ERR_OK);

}

/**
 * @tc.number: QueryStroageDistributeInfo_0300
 * @tc.name: test bundle DistributedBundleInfo can be query
 * @tc.desc: 1.a hap was successfully installed
 *           2.can not query DistributedBundleInfo UserInfo with incorrect bundleName
 *           3.uninstall succeeded
 *
 */
HWTEST_F(BmsDistributedDataStorageTest, QueryStroageDistributeInfo_0300, Function | SmallTest | Level0)
{
    std::string bundleFile = HAP_FILE_PATH + BUNDLE_HAP_NAME;
    ErrCode installResult = InstallBundle(bundleFile);
    EXPECT_EQ(installResult, ERR_OK);

    auto dataStorage =  GetDistributedDataStorage();
    
    DistributedKv::DistributedKvDataManager dataManager;
    DeviceInfo deviceInfo;
    dataManager.GetLocalDevice(deviceInfo);

    DistributedBundleInfo getInfo;
    bool result = dataStorage->QueryStroageDistributeInfo("", USER_ID, deviceInfo.deviceId, getInfo);
    EXPECT_FALSE(result);

    ErrCode unInstallResult = UnInstallBundle(BUNDLE_NAME);
    EXPECT_EQ(unInstallResult, ERR_OK);

}

/**
 * @tc.number: QueryStroageDistributeInfo_0400
 * @tc.name: test bundle DistributedBundleInfo can be query
 * @tc.desc: 1.a hap was unsuccessfully installed with incorrect userId
 *           2.can not query DistributedBundleInfo UserInfo 
 *
 */
HWTEST_F(BmsDistributedDataStorageTest, QueryStroageDistributeInfo_0400, Function | SmallTest | Level0)
{
    std::string bundleFile = HAP_FILE_PATH + BUNDLE_HAP_NAME;
    ErrCode installResult = InstallBundle_ERR(bundleFile);
    EXPECT_EQ(installResult, ERR_APPEXECFWK_USER_NOT_EXIST);

    auto dataStorage =  GetDistributedDataStorage();
    
    DistributedKv::DistributedKvDataManager dataManager;
    DeviceInfo deviceInfo;
    dataManager.GetLocalDevice(deviceInfo);

    DistributedBundleInfo getInfo;
    bool result = dataStorage->QueryStroageDistributeInfo(BUNDLE_NAME, USER_ID, deviceInfo.deviceId, getInfo);
    EXPECT_FALSE(result);

    ErrCode unInstallResult = UnInstallBundle(BUNDLE_NAME);
    EXPECT_EQ(unInstallResult, ERR_APPEXECFWK_UNINSTALL_MISSING_INSTALLED_BUNDLE);

}
 
 /**
 * @tc.number: QueryStroageDistributeInfo_0500
 * @tc.name: test bundle DistributedBundleInfo can be query
 * @tc.desc: 1.can query DistributedBundleInfo UserInfo with launcher bundleName
 *
 */
 HWTEST_F(BmsDistributedDataStorageTest, QueryStroageDistributeInfo_0500, Function | SmallTest | Level0)
{
    auto dataStorage =  GetDistributedDataStorage();
    
    DistributedKv::DistributedKvDataManager dataManager;
    DeviceInfo deviceInfo;
    dataManager.GetLocalDevice(deviceInfo);

    DistributedBundleInfo getInfo;
    bool result = dataStorage->QueryStroageDistributeInfo(LAUNCHER_BUNDLE_NAME, USER_ID, deviceInfo.deviceId, getInfo);
    EXPECT_TRUE(result);

}