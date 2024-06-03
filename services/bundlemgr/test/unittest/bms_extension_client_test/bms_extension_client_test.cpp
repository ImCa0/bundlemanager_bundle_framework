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

#define private public

#include <gtest/gtest.h>

#include "bms_extension_client.h"

#include "appexecfwk_errors.h"
#include "bundle_mgr_service.h"
#include "element_name.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::AppExecFwk;
using OHOS::DelayedSingleton;

namespace {
const std::string BUNDLE_NAME = "com.ohos.bmsextensiontest";
const std::string MODULE_NAME_TEST = "testBmsExtensionClient";
const std::string TEST_LABEL = "testLabel";
const std::int32_t userId_ = 9989;
const std::int32_t labelId_ = 10;
const std::int32_t zeroLabelId_ = 0;
const std::int32_t iconId_ = 8;
const std::int32_t zeroIconId_ = 0;
const int32_t WAIT_TIME = 5;
}

namespace OHOS {
class BmsExtensionClientTest : public testing::Test {
public:
    BmsExtensionClientTest();
    ~BmsExtensionClientTest();
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    void StartBundleService();

    void SetBundleDataMgr();
    void UnsetBundleDataMgr();
    void SetUserIdToDataMgr(const std::int32_t userId);

    void SetWant(Want& want, const std::string bundleName);
    void SetWant2(Want& want, const std::string bundleName);

    BundlePackInfo CreateBundlePackInfo(const std::string &bundleName);
    void SetInnerBundleInfo(const std::string &bundleName);
private:
    static std::shared_ptr<BmsExtensionClient> bmsExtensionClient_;
    static std::shared_ptr<BundleMgrService> bundleMgrService_;
};

std::shared_ptr<BmsExtensionClient> BmsExtensionClientTest::bmsExtensionClient_ =
    std::make_shared<BmsExtensionClient>();

std::shared_ptr<BundleMgrService> BmsExtensionClientTest::bundleMgrService_ =
    DelayedSingleton<BundleMgrService>::GetInstance();

BmsExtensionClientTest::BmsExtensionClientTest()
{}

BmsExtensionClientTest::~BmsExtensionClientTest()
{}

void BmsExtensionClientTest::SetUpTestCase()
{}

void BmsExtensionClientTest::TearDownTestCase()
{
    bundleMgrService_->OnStop();
}

void BmsExtensionClientTest::SetUp()
{
    StartBundleService();
}

void BmsExtensionClientTest::TearDown()
{}

void BmsExtensionClientTest::StartBundleService()
{
    if (!bundleMgrService_->IsServiceReady()) {
        bundleMgrService_->OnStart();
        std::this_thread::sleep_for(std::chrono::seconds(WAIT_TIME));
    }
}

void BmsExtensionClientTest::SetBundleDataMgr()
{
    DelayedSingleton<BundleMgrService>::GetInstance()->dataMgr_ = std::make_shared<AppExecFwk::BundleDataMgr>();
    EXPECT_TRUE(DelayedSingleton<BundleMgrService>::GetInstance()->dataMgr_ != nullptr);
}

void BmsExtensionClientTest::UnsetBundleDataMgr()
{
    DelayedSingleton<BundleMgrService>::GetInstance()->dataMgr_ = nullptr;
    EXPECT_TRUE(DelayedSingleton<BundleMgrService>::GetInstance()->dataMgr_ == nullptr);
}

void BmsExtensionClientTest::SetUserIdToDataMgr(const std::int32_t userId)
{
    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (dataMgr == nullptr) {
        return;
    }
    dataMgr->AddUserId(userId);
}

void BmsExtensionClientTest::SetWant(Want& want, const std::string bundleName)
{
    ElementName name;
    name.SetBundleName(bundleName);
    want.SetElement(name);
}

void BmsExtensionClientTest::SetWant2(Want& want, const std::string bundleName)
{
    ElementName name;
    name.SetBundleName(bundleName);
    name.SetAbilityName("testAbility");
    want.SetElement(name);
}

BundlePackInfo BmsExtensionClientTest::CreateBundlePackInfo(const std::string &bundleName)
{
    Packages packages;
    packages.name = bundleName;
    Summary summary;
    summary.app.bundleName = bundleName;
    PackageModule packageModule;
    packageModule.mainAbility = "testBmsExtensionClient";
    packageModule.distro.moduleName = MODULE_NAME_TEST;
    summary.modules.push_back(packageModule);

    BundlePackInfo packInfo;
    packInfo.packages.push_back(packages);
    packInfo.summary = summary;
    packInfo.SetValid(true);
    return packInfo;
}

void BmsExtensionClientTest::SetInnerBundleInfo(const std::string &bundleName)
{
    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (dataMgr == nullptr) {
        return;
    }
    BundleInfo bundleInfo;
    bundleInfo.name = bundleName;

    ApplicationInfo application;
    application.name = bundleName;
    application.bundleName = bundleName;

    InnerBundleUserInfo userInfo;
    userInfo.bundleName = bundleName;
    userInfo.bundleUserInfo.userId = userId_;

    InnerModuleInfo moduleInfo;
    moduleInfo.moduleName = MODULE_NAME_TEST;
    moduleInfo.name = MODULE_NAME_TEST;
    moduleInfo.modulePackage = MODULE_NAME_TEST;

    std::map<std::string, InnerModuleInfo> innerModuleInfoMap;
    innerModuleInfoMap[MODULE_NAME_TEST] = moduleInfo;

    InnerBundleInfo innerBundleInfo;
    innerBundleInfo.SetBaseBundleInfo(bundleInfo);
    innerBundleInfo.SetBaseApplicationInfo(application);
    innerBundleInfo.AddInnerBundleUserInfo(userInfo);
    innerBundleInfo.SetBundlePackInfo(CreateBundlePackInfo(bundleName));
    innerBundleInfo.AddInnerModuleInfo(innerModuleInfoMap);
    dataMgr->UpdateBundleInstallState(bundleName, InstallState::INSTALL_START);
    dataMgr->AddInnerBundleInfo(bundleName, innerBundleInfo);
    dataMgr->UpdateBundleInstallState(bundleName, InstallState::INSTALL_SUCCESS);
}

/**
 * @tc.number: BmsExtensionClientTest_001
 * @tc.name: BmsExtensionClientTest
 * @tc.desc: QueryLauncherAbility()
 */
HWTEST_F(BmsExtensionClientTest, BmsExtensionClientTest_001, TestSize.Level1)
{
    Want  want;
    std::vector<AbilityInfo> ablityInfos;
    UnsetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->QueryLauncherAbility(want, userId_, ablityInfos),
        ERR_BUNDLE_MANAGER_INTERNAL_ERROR);

    SetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->QueryLauncherAbility(want, userId_, ablityInfos),
        ERR_BUNDLE_MANAGER_INVALID_USER_ID);
}

/**
 * @tc.number: BmsExtensionClientTest_002
 * @tc.name: BmsExtensionClientTest
 * @tc.desc: QueryAbilityInfos()
 */
HWTEST_F(BmsExtensionClientTest, BmsExtensionClientTest_002, TestSize.Level1)
{
    Want  want;
    std::vector<AbilityInfo> ablityInfos;
    UnsetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->QueryAbilityInfos(want, GET_ABILITY_INFO_DEFAULT, userId_, ablityInfos, false),
        ERR_BUNDLE_MANAGER_INTERNAL_ERROR);

    SetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->QueryAbilityInfos(want, GET_ABILITY_INFO_DEFAULT, userId_, ablityInfos, false),
        ERR_BUNDLE_MANAGER_INVALID_USER_ID);
}

/**
 * @tc.number: BmsExtensionClientTest_003
 * @tc.name: BmsExtensionClientTest
 * @tc.desc: BatchQueryAbilityInfos()
 */
HWTEST_F(BmsExtensionClientTest, BmsExtensionClientTest_003, TestSize.Level1)
{
    Want  want;
    Want  want2;
    std::vector<AbilityInfo> ablityInfos;
    UnsetBundleDataMgr();
    std::vector<Want>  wants;
    SetWant(want, BUNDLE_NAME);
    wants.push_back(want);
    SetWant(want2, "testExtension");
    wants.push_back(want2);
    EXPECT_EQ(bmsExtensionClient_->BatchQueryAbilityInfos(wants, GET_ABILITY_INFO_DEFAULT, userId_, ablityInfos,
        false), ERR_BUNDLE_MANAGER_INTERNAL_ERROR);

    SetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->BatchQueryAbilityInfos(wants, GET_ABILITY_INFO_DEFAULT, userId_, ablityInfos,
        false), ERR_BUNDLE_MANAGER_INVALID_USER_ID);
}

/**
 * @tc.number: BmsExtensionClientTest_004
 * @tc.name: BmsExtensionClientTest
 * @tc.desc: QueryAbilityInfo()
 */
HWTEST_F(BmsExtensionClientTest, BmsExtensionClientTest_004, TestSize.Level1)
{
    Want  want;
    AbilityInfo ablityInfo;
    UnsetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->QueryAbilityInfo(want, GET_ABILITY_INFO_DEFAULT, userId_, ablityInfo,
        false), ERR_BUNDLE_MANAGER_INTERNAL_ERROR);
}

/**
 * @tc.number: BmsExtensionClientTest_005
 * @tc.name: BmsExtensionClientTest
 * @tc.desc: GetBundleInfos()
 */
HWTEST_F(BmsExtensionClientTest, BmsExtensionClientTest_005, TestSize.Level1)
{
    std::vector<BundleInfo> bundleInfos;
    UnsetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->GetBundleInfos(GET_ABILITY_INFO_DEFAULT, bundleInfos, userId_, false),
        ERR_BUNDLE_MANAGER_INTERNAL_ERROR);

    SetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->GetBundleInfos(GET_ABILITY_INFO_DEFAULT, bundleInfos, userId_, false),
        ERR_BUNDLE_MANAGER_INVALID_USER_ID);
}

/**
 * @tc.number: BmsExtensionClientTest_006
 * @tc.name: BmsExtensionClientTest
 * @tc.desc: GetBundleInfo()
 */
HWTEST_F(BmsExtensionClientTest, BmsExtensionClientTest_006, TestSize.Level1)
{
    BundleInfo bundleInfo;
    UnsetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->GetBundleInfo(BUNDLE_NAME, GET_ABILITY_INFO_DEFAULT, bundleInfo, userId_, false),
        ERR_BUNDLE_MANAGER_INTERNAL_ERROR);

    SetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->GetBundleInfo(BUNDLE_NAME, GET_ABILITY_INFO_DEFAULT, bundleInfo, userId_, false),
        ERR_BUNDLE_MANAGER_INVALID_USER_ID);
}

/**
 * @tc.number: BmsExtensionClientTest_007
 * @tc.name: BmsExtensionClientTest
 * @tc.desc: BatchGetBundleInfo()
 */
HWTEST_F(BmsExtensionClientTest, BmsExtensionClientTest_007, TestSize.Level1)
{
    std::vector<BundleInfo> bundleInfos;
    std::vector<std::string> bundleNames;
    UnsetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->BatchGetBundleInfo(bundleNames, GET_ABILITY_INFO_DEFAULT, bundleInfos, userId_,
        false), ERR_BUNDLE_MANAGER_INTERNAL_ERROR);

    SetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->BatchGetBundleInfo(bundleNames, GET_ABILITY_INFO_DEFAULT, bundleInfos, userId_,
        false), ERR_BUNDLE_MANAGER_INVALID_USER_ID);
}

/**
 * @tc.number: BmsExtensionClientTest_008
 * @tc.name: BmsExtensionClientTest
 * @tc.desc: ImplicitQueryAbilityInfos()
 */
HWTEST_F(BmsExtensionClientTest, BmsExtensionClientTest_008, TestSize.Level1)
{
    std::vector<AbilityInfo> ablityInfos;
    Want  want;
    UnsetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->ImplicitQueryAbilityInfos(want, GET_ABILITY_INFO_DEFAULT, userId_, ablityInfos,
        false), ERR_BUNDLE_MANAGER_INTERNAL_ERROR);

    SetBundleDataMgr();
    EXPECT_EQ(bmsExtensionClient_->ImplicitQueryAbilityInfos(want, GET_ABILITY_INFO_DEFAULT, userId_, ablityInfos,
        false), ERR_BUNDLE_MANAGER_INVALID_USER_ID);
}

/**
 * @tc.number: BmsExtensionClientTest_009
 * @tc.name: BmsExtensionClientTest
 * @tc.desc: ImplicitQueryAbilityInfos()
 */
HWTEST_F(BmsExtensionClientTest, BmsExtensionClientTest_009, TestSize.Level1)
{
    std::vector<AbilityInfo> ablityInfos;
    Want  want;
    Want  want2;
    SetBundleDataMgr();
    SetUserIdToDataMgr(userId_);
    SetWant2(want2, BUNDLE_NAME);
    EXPECT_EQ(bmsExtensionClient_->ImplicitQueryAbilityInfos(want2, GET_ABILITY_INFO_DEFAULT, userId_, ablityInfos,
        false), ERR_BUNDLE_MANAGER_PARAM_ERROR);
}

/**
 * @tc.number: BmsExtensionClientTest_010
 * @tc.name: BmsExtensionClientTest
 * @tc.desc: ModifyLauncherAbilityInfo()
 */
HWTEST_F(BmsExtensionClientTest, BmsExtensionClientTest_010, TestSize.Level1)
{
    AbilityInfo  abilityInfo;
    abilityInfo.applicationInfo.labelId = labelId_;
    abilityInfo.labelId = zeroLabelId_;

    bmsExtensionClient_->ModifyLauncherAbilityInfo(abilityInfo);
    EXPECT_EQ(abilityInfo.labelId, labelId_);

    abilityInfo.applicationInfo.label = TEST_LABEL;
    abilityInfo.label = "";
    bmsExtensionClient_->ModifyLauncherAbilityInfo(abilityInfo);
    EXPECT_EQ(abilityInfo.label, TEST_LABEL);

    abilityInfo.iconId = zeroIconId_;
    abilityInfo.applicationInfo.iconId = iconId_;
    bmsExtensionClient_->ModifyLauncherAbilityInfo(abilityInfo);
    EXPECT_EQ(abilityInfo.iconId, iconId_);
}
}
