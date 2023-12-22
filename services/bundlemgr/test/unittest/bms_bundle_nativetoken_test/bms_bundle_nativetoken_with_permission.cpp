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
#include "nativetoken_kit.h"
#include "token_setproc.h"

using namespace testing::ext;
using namespace OHOS;
using namespace OHOS::AppExecFwk;
using namespace OHOS::Security;

namespace OHOS {
namespace {
const int32_t USERID = 100;
const int32_t WAIT_TIME = 5; // init mocked bms
}  // namespace

class BmsBundleNativeTokenPermissionTest : public testing::Test {
public:
    BmsBundleNativeTokenPermissionTest();
    ~BmsBundleNativeTokenPermissionTest();
    static void SetUpTestCase();
    static void TearDownTestCase();
    static sptr<BundleMgrProxy> GetBundleMgrProxy();
    void SetUp();
    void TearDown();
    void StartProcess();
    void StartInstalldService() const;
    void StartBundleService();
private:
    static std::shared_ptr<InstalldService> installdService_;
    static std::shared_ptr<BundleMgrService> bundleMgrService_;
};

std::shared_ptr<BundleMgrService> BmsBundleNativeTokenPermissionTest::bundleMgrService_ =
    DelayedSingleton<BundleMgrService>::GetInstance();

std::shared_ptr<InstalldService> BmsBundleNativeTokenPermissionTest::installdService_ =
    std::make_shared<InstalldService>();

BmsBundleNativeTokenPermissionTest::BmsBundleNativeTokenPermissionTest()
{}

BmsBundleNativeTokenPermissionTest::~BmsBundleNativeTokenPermissionTest()
{}

void BmsBundleNativeTokenPermissionTest::SetUpTestCase()
{
    
}

void BmsBundleNativeTokenPermissionTest::TearDownTestCase()
{
    bundleMgrService_->OnStop();
}

void BmsBundleNativeTokenPermissionTest::SetUp()
{
    StartInstalldService();
    StartBundleService();
}

void BmsBundleNativeTokenPermissionTest::TearDown()
{}

void BmsBundleNativeTokenPermissionTest::StartProcess()
{
    uint64_t tokenId;
    const char* perms[] = {
        "ohos.permission.GET_BUNDLE_INFO_PRIVILEGED",
        "ohos.permission.GET_INSTALLED_BUNDLE_LIST",
        "ohos.permission.LISTEN_BUNDLE_CHANGE",
        "ohos.permission.REMOVE_CACHE_FILES"
    };

    NativeTokenInfoParams infoInstance = {
        .dcapsNum = 0,
        .permsNum = static_cast<int32_t>(sizeof(perms)/sizeof(perms[0])),
        .aclsNum = 0,
        .dcaps = nullptr,
        .perms = perms,
        .acls = nullptr,
        .aplStr = "system_core",
    };

    infoInstance.processName = "bms_bundle_nativetoken_with_permission";
    tokenId = GetAccessTokenId(&infoInstance);
    SetSelfTokenID(tokenId);
}

void BmsBundleNativeTokenPermissionTest::StartInstalldService() const
{
    if (!installdService_->IsServiceReady()) {
        installdService_->Start();
    }
}

void BmsBundleNativeTokenPermissionTest::StartBundleService()
{
    if (!bundleMgrService_->IsServiceReady()) {
        bundleMgrService_->OnStart();
        bundleMgrService_->GetDataMgr()->AddUserId(USERID);
        std::this_thread::sleep_for(std::chrono::seconds(WAIT_TIME));
    }
}

sptr<BundleMgrProxy> BmsBundleNativeTokenPermissionTest::GetBundleMgrProxy()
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
HWTEST_F(BmsBundleNativeTokenPermissionTest, SaPermissionTest_0001, Function | SmallTest | Level0)
{
    std::cout << "==AllowPermission==========================================" << std::endl;
    MockNativeToken::SetNativeToken(false);
    std::cout << "Check native token" << std::endl;
    int32_t flags = 0;
    std::vector<BundleInfo> bundleInfos;
    sptr<BundleMgrProxy> bundleMgrProxy = GetBundleMgrProxy();
    ErrCode ret = bundleMgrProxy->GetBundleInfos(flags, bundleInfos, USERID);
    EXPECT_NE(ret, ERR_OK);
}

} // OHOS
