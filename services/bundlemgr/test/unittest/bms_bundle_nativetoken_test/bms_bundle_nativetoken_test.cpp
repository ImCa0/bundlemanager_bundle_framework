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
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>

#include "application_info.h"
#include "accesstoken_kit.h"
#include "bundle_info.h"
#include "bundle_installer_host.h"
#include "bundle_mgr_service.h"
#include "bundle_permission_mgr.h"
#include "bundle_verify_mgr.h"
#include "inner_bundle_info.h"
#include "installd/installd_service.h"
#include "installd_client.h"
#include "mock_native_token.h"

using namespace testing::ext;
using namespace OHOS;
using namespace OHOS::AppExecFwk;
using namespace OHOS::Security;

namespace OHOS {
namespace {
const int32_t USERID = 100;
const int32_t WAIT_TIME = 5; // init mocked bms
}  // namespace

class BmsBundleNativeTokenTest : public testing::Test {
public:
    BmsBundleNativeTokenTest();
    ~BmsBundleNativeTokenTest();
    static void SetUpTestCase();
    static void TearDownTestCase();
    static sptr<BundleMgrProxy> GetBundleMgrProxy();
    void SetUp();
    void TearDown();
    void StartInstalldService() const;
    void StartBundleService();
private:
    static std::shared_ptr<InstalldService> installdService_;
    static std::shared_ptr<BundleMgrService> bundleMgrService_;
};

std::shared_ptr<BundleMgrService> BmsBundleNativeTokenTest::bundleMgrService_ =
    DelayedSingleton<BundleMgrService>::GetInstance();

std::shared_ptr<InstalldService> BmsBundleNativeTokenTest::installdService_ =
    std::make_shared<InstalldService>();

BmsBundleNativeTokenTest::BmsBundleNativeTokenTest()
{}

BmsBundleNativeTokenTest::~BmsBundleNativeTokenTest()
{}

void BmsBundleNativeTokenTest::SetUpTestCase()
{
    MockNativeToken::SetNativeToken(true);
}

void BmsBundleNativeTokenTest::TearDownTestCase()
{
    bundleMgrService_->OnStop();
}

void BmsBundleNativeTokenTest::SetUp()
{
    StartInstalldService();
    StartBundleService();
}

void BmsBundleNativeTokenTest::TearDown()
{}

void BmsBundleNativeTokenTest::StartInstalldService() const
{
    if (!installdService_->IsServiceReady()) {
        installdService_->Start();
    }
}

void BmsBundleNativeTokenTest::StartBundleService()
{
    if (!bundleMgrService_->IsServiceReady()) {
        bundleMgrService_->OnStart();
        bundleMgrService_->GetDataMgr()->AddUserId(USERID);
        std::this_thread::sleep_for(std::chrono::seconds(WAIT_TIME));
    }
}

sptr<BundleMgrProxy> BmsBundleNativeTokenTest::GetBundleMgrProxy()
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
 * @tc.number: SaPermissionTest_0001
 * Function: GetBundleInfos
 * @tc.name: test GetBundleInfos
 * @tc.desc: 1. system running normally
 *           2. permission with ohos.permission.GET_BUNDLE_INFO_PRIVILEGED
 */
HWTEST_F(BmsBundleNativeTokenTest, SaPermissionTest_0001, Function | SmallTest | Level0)
{
    std::cout << "==AllowPermission==========================================" << std::endl;
    MockNativeToken::SetNativeToken(false);
    std::cout << "Check native token" << std::endl;
    int32_t flags = 0;
    std::vector<BundleInfo> bundleInfos;
    sptr<BundleMgrProxy> bundleMgrProxy = GetBundleMgrProxy();
    ErrCode ret = bundleMgrProxy->GetBundleInfos(flags, bundleInfos, USERID);
    EXPECT_EQ(ret, ERR_OK);
    MockNativeToken::SetNativeToken(true);
    ret = bundleMgrProxy->GetBundleInfos(flags, bundleInfos, USERID);
    EXPECT_NE(ret, ERR_OK);
    std::cout << "===========================================================" << std::endl;
}
} // OHOS
