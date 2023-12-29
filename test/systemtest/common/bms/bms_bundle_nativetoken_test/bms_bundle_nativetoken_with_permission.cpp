/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include <fcntl.h>
#include <fstream>
#include <future>
#include <gtest/gtest.h>

#include "accesstoken_kit.h"
#include "app_log_wrapper.h"
#include "bundle_mgr_proxy.h"
#include "common_tool.h"
#include "iservice_registry.h"
#include "system_ability_definition.h"

#include "bundle_info.h"
#include "nativetoken_kit.h"
#include "token_setproc.h"

using namespace testing::ext;
namespace OHOS {
namespace AppExecFwk {
namespace {
const int32_t USERID = 100;
}
class BmsBundleNativeTokenWithPermissionTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
    static sptr<IBundleMgr> GetBundleMgr();
};

sptr<IBundleMgr> BmsBundleNativeTokenWithPermissionTest::GetBundleMgr()
{
    sptr<ISystemAbilityManager> systemAbilityManager =
        SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (!systemAbilityManager) {
        APP_LOGE("fail to get system ability mgr.");
        return nullptr;
    }

    sptr<IRemoteObject> remoteObject = systemAbilityManager->GetSystemAbility(BUNDLE_MGR_SERVICE_SYS_ABILITY_ID);
    if (!remoteObject) {
        APP_LOGE("fail to get bundle manager.");
        return nullptr;
    }

    APP_LOGI("get bundle manager success.");
    return iface_cast<IBundleMgr>(remoteObject);
}

void BmsBundleNativeTokenWithPermissionTest::TearDownTestCase()
{}

void BmsBundleNativeTokenWithPermissionTest::SetUp()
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
    OHOS::Security::AccessToken::AccessTokenKit::ReloadNativeTokenInfo();
}

void BmsBundleNativeTokenWithPermissionTest::TearDown()
{}

void BmsBundleNativeTokenWithPermissionTest::SetUpTestCase()
{}

/**
 * @tc.number: GetBundleMgr_0100
 * @tc.name: test get BMS
 * @tc.desc: get BMS form SystemAbilityManager
 */
HWTEST_F(BmsBundleNativeTokenWithPermissionTest, SaPermissionTest_0001, Function | MediumTest | Level0)
{
    std::cout << "Check native token" << std::endl;
    int32_t flags = 0;
    std::vector<BundleInfo> bundleInfos;
    sptr<IBundleMgr> bundleMgrProxy = GetBundleMgr();
    bool ret = bundleMgrProxy->GetBundleInfos(flags, bundleInfos, USERID);
    EXPECT_EQ(ret, true);
}
}  // namespace AppExecFwk
}  // namespace OHOS
