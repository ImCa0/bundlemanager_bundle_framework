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

#include <gtest/gtest.h>
#include <vector>

#include "system_ability_definition.h"
#include "bundle_stream_installer_host_impl.h"
#include "bundle_stream_installer_proxy.h"
#include "bundle_installer_proxy.h"
#include "bundle_installer_host.h"
#include "bundle_mgr_service.h"

using namespace testing::ext;
using namespace OHOS::AppExecFwk;
namespace OHOS {
namespace {
const std::string HSPNAME = "hspName";
const char* DATA = "data";
size_t DATA_SIZE = 4;
const std::string OVER_MAX_NAME_SIZE(260, 'x');
constexpr int32_t TEST_INSTALLER_ID = 1024;
constexpr int32_t DEFAULT_INSTALLER_ID = 0;
constexpr int32_t TEST_INSTALLER_UID = 100;
constexpr int32_t INVAILD_ID = -1;
enum BundleInstallerInterfaceCode : uint32_t {
    INSTALL = 0,
    INSTALL_MULTIPLE_HAPS,
    UNINSTALL,
    UNINSTALL_MODULE,
    UNINSTALL_BY_UNINSTALL_PARAM,
    RECOVER,
    INSTALL_SANDBOX_APP,
    UNINSTALL_SANDBOX_APP,
    CREATE_STREAM_INSTALLER,
    DESTORY_STREAM_INSTALLER,
    UNINSTALL_AND_RECOVER,
};
constexpr const char* ILLEGAL_PATH_FIELD = "../";
}; // namespace
class BmsBundleCloneInstallerIPCTest : public testing::Test {
public:
    BmsBundleCloneInstallerIPCTest();
    ~BmsBundleCloneInstallerIPCTest();
    static void SetUpTestCase();
    static void TearDownTestCase();

    sptr<IBundleMgr> GetBundleMgrProxy();
    sptr<IBundleInstaller> GetInstallerProxy();
    void SetUp();
    void TearDown();

private:
    sptr<BundleInstallerHost> installerHost_ = nullptr;
    sptr<BundleInstallerProxy> installerProxy_ = nullptr;
    static std::shared_ptr<BundleMgrService> bundleMgrService_;
};

std::shared_ptr<BundleMgrService> BmsBundleCloneInstallerIPCTest::bundleMgrService_ =
    DelayedSingleton<BundleMgrService>::GetInstance();

BmsBundleCloneInstallerIPCTest::BmsBundleCloneInstallerIPCTest()
{}

BmsBundleCloneInstallerIPCTest::~BmsBundleCloneInstallerIPCTest()
{}

void BmsBundleCloneInstallerIPCTest::SetUpTestCase()
{
}

void BmsBundleCloneInstallerIPCTest::TearDownTestCase()
{
    bundleMgrService_->OnStop();
}
void BmsBundleCloneInstallerIPCTest::SetUp() 
{}

void BmsBundleCloneInstallerIPCTest::TearDown()
{}


sptr<IBundleMgr> BmsBundleCloneInstallerIPCTest::GetBundleMgrProxy()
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

sptr<IBundleInstaller> BmsBundleCloneInstallerIPCTest::GetInstallerProxy()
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

// HWTEST_F(BmsBundleCloneInstallerIPCTest, InstallCloneAppTest, Function | SmallTest | Level0)
// {
//     auto proxy = GetInstallerProxy();
//     EXPECT_NE(proxy, nullptr);
//     std::string bundleName = "com.hellokitty";
//     int32_t userId = 0;
//     int32_t appIndex = 0;

//     auto ret = proxy->InstallCloneApp(bundleName, userId, appIndex);
//     EXPECT_EQ(ret, ERR_OK);

//     auto ret1 = proxy->InstallCloneApp("", userId, appIndex);
//     EXPECT_NE(ret1, ERR_OK);
//     if (ret1 != ERR_OK) {
//         printf("just for test, as expected, errCode: %d\n", ret1);
//     }
// }

// HWTEST_F(BmsBundleCloneInstallerIPCTest, InstallCloneAppTestNonSystemApp, Function | SmallTest | Level0)
// {
//     auto proxy = GetInstallerProxy();
//     EXPECT_NE(proxy, nullptr);
//     std::string bundleName = "com.example.kikakeyboard"; //  com.example.kikakeyboard
//     int32_t userId = 100;
//     int32_t appIndex = 1;

//     auto ret = proxy->InstallCloneApp(bundleName, userId, appIndex);
//     EXPECT_EQ(ret, ERR_OK);
// }

// HWTEST_F(BmsBundleCloneInstallerIPCTest, UninstallCloneAppTest, Function | SmallTest | Level0)
// {
//     auto proxy = GetInstallerProxy();
//     EXPECT_NE(proxy, nullptr);
//     std::string bundleName = "com.hellokitty";
//     int32_t userId = 0;
//     int32_t appIndex = 0;

//     auto ret = proxy->UninstallCloneApp(bundleName, userId, appIndex);
//     EXPECT_EQ(ret, ERR_OK);

//     auto ret1 = proxy->UninstallCloneApp("", userId, appIndex);
//     EXPECT_NE(ret1, ERR_OK);
//     if (ret1 != ERR_OK) {
//         printf("just for test, as expected, errCode: %d\n", ret1);
//     }
// }

HWTEST_F(BmsBundleCloneInstallerIPCTest, InstallCloneAppTestNonSystemApp, TestSize.Level1)
{
    sptr<IBundleInstaller> installerProxy = GetInstallerProxy();
    if (!installerProxy) {
        APP_LOGE("get bundle installer Failure.");
        return;
    }
    const std::string bundleName = "ohos.samples.etsclock";
    const int32_t userId = 100;
    int32_t appIndex = 1;
    auto result = installerProxy->InstallCloneApp(bundleName, userId, appIndex);
    EXPECT_EQ(result, ERR_OK);
}

} // OHOS