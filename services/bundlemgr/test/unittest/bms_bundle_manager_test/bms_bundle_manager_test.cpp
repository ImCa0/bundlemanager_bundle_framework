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

#include <sstream>
#include <string>
#include <gtest/gtest.h>

#include "app_log_wrapper.h"
#include "bundle_mgr_proxy.h"
#include "iservice_registry.h"
#include "permission_define.h"
#include "system_ability_definition.h"

using namespace testing::ext;
using namespace OHOS::AppExecFwk;

namespace OHOS {
class BmsBundleManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
protected:
    static sptr<IBundleMgr> GetBundleMgrProxy();
    sptr<IBundleMgr> bundleMgrProxy_ = GetBundleMgrProxy();
};

void BmsBundleManagerTest::SetUpTestCase()
{}

void BmsBundleManagerTest::TearDownTestCase()
{}

void BmsBundleManagerTest::SetUp()
{}

void BmsBundleManagerTest::TearDown()
{}

sptr<IBundleMgr> BmsBundleManagerTest::GetBundleMgrProxy()
{
    sptr<ISystemAbilityManager> systemAbilityManager =
        SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (!systemAbilityManager) {
        return nullptr;
    }

    sptr<IRemoteObject> remoteObject = systemAbilityManager->GetSystemAbility(BUNDLE_MGR_SERVICE_SYS_ABILITY_ID);
    if (!remoteObject) {
        return nullptr;
    }

    return iface_cast<IBundleMgr>(remoteObject);
}

/**
 * @tc.number: Test_0001
 * @tc.name: get permisssion define
 * @tc.require: issue
 * @tc.desc: 1. system running normally
 *           2. test success
 */
HWTEST_F(BmsBundleManagerTest, Test_0001, Function | SmallTest | Level0)
{
    //sptr<IBundleMgr> bundleMgrProxy_ = GetBundleMgrProxy();
    std::string permissionName = "ohos.permission.GET_BUNDLE_INFO_PRIVILEGED";
    PermissionDef info;
    int32_t ret = bundleMgrProxy_->GetPermissionDef(permissionName, info);
    //ErrCode ret = bundleMgrProxy_->GetPermissionDef(permissionName, info);
    //EXPECT_EQ(ret, ERR_OK);
    EXPECT_EQ(info.permissionName, permissionName);
    EXPECT_EQ(ret, ERR_OK);
}

/**
 * @tc.number: Test_0002
 * @tc.name: get permisssion define
 * @tc.require: issue
 * @tc.desc: 1. system running normally
 *           2. test fail with empty permission name
 */

HWTEST_F(BmsBundleManagerTest, Test_0002, Function | SmallTest | Level0)
{
    std::string permissionName = "";
    PermissionDef info;
    ErrCode ret = bundleMgrProxy_->GetPermissionDef(permissionName, info);
    EXPECT_EQ(ret, ERR_BUNDLEMANAGER_PERMISSION_PARAM_ERROR);
}

/**
 * @tc.number: Test_0003
 * @tc.name: get permisssion define
 * @tc.require: issue
 * @tc.desc: 1. system running normally
 *           2. test fail with wrong permission name
 */

HWTEST_F(BmsBundleManagerTest, Test_0003, Function | SmallTest | Level0)
{
    std::string permissionName = "ohos.permission.ERROR_NAME";
    PermissionDef info;
    ErrCode ret = bundleMgrProxy_->GetPermissionDef(permissionName, info);
    EXPECT_EQ(ret, ERR_BUNDLEMANAGER_PERMISSION_GET_PERMISSION_DEFINE_FAILED);
}
}
