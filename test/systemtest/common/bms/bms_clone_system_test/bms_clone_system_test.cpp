/* Copyright (c) 2021 Huawei Device Co., Ltd.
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
#include <gtest/gtest.h>

#include "app_log_wrapper.h"
#include "bundle_installer_interface.h"
#include "bundle_mgr_proxy.h"
#include "bundle_mgr_interface.h"
#include "bundle_constants.h"
#include "common_tool.h"
#include "common_event_manager.h"
#include "common_event_support.h"
#include "iservice_registry.h"
#include "system_ability_definition.h"
#include "status_receiver_host.h"

using OHOS::AAFwk::Want;
using namespace testing::ext;
using namespace std::chrono_literals;

namespace {
const std::string THIRD_BUNDLE_PATH = "/data/test/bms_bundle/";
const std::string SYSTEM_BUNDLE_PATH = "/system/app/";
const std::string BASE_BUNDLE_NAME = "com.third.hiworld.example";
const std::string SYSTEM_LAUNCHER_BUNDLE_NAME = "com.ohos.launcher";
const std::string SYSTEM_SETTINGS_BUNDLE_NAME = "com.ohos.settings";
const std::string SYSTEM_SYSTEMUI_BUNDLE_NAME = "com.ohos.systemui";
const std::string BUNDLE_DATA_ROOT_PATH = "/data/accounts/account_0/appdata/";
const std::string BUNDLE_CODE_ROOT_PATH = "/data/accounts/account_0/applications/";
const std::string ERROR_INSTALL_FAILED = "install failed!";
const std::string ERROR_UNINSTALL_FAILED = "uninstall failed!";
const std::string MSG_SUCCESS = "[SUCCESS]";
const std::string OPERATION_FAILURE = "Failure";
const std::string OPERATION_SUCCESS = "Success";
const std::string START_SUCCESS = "start ability success";
}  // namespace

namespace OHOS {
namespace AppExecFwk {

class StatusReceiverImpl : public StatusReceiverHost {
public:
    StatusReceiverImpl();
    virtual ~StatusReceiverImpl();
    virtual void OnStatusNotify(const int progress) override;
    virtual void OnFinished(const int32_t resultCode, const std::string &resultMsg) override;
    std::string GetResultMsg() const;

private:
    mutable std::promise<std::string> resultMsgSignal_;
    int iProgress_ = 0;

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

void StatusReceiverImpl::OnFinished(const int32_t resultCode, const std::string &resultMsg)
{
    APP_LOGD("on finished result is %{public}d, %{public}s", resultCode, resultMsg.c_str());
    resultMsgSignal_.set_value(resultMsg);
}
void StatusReceiverImpl::OnStatusNotify(const int progress)
{
    EXPECT_GT(progress, iProgress_);
    iProgress_ = progress;
    APP_LOGI("OnStatusNotify progress:%{public}d", progress);
}

std::string StatusReceiverImpl::GetResultMsg() const
{
    auto future = resultMsgSignal_.get_future();
    std::chrono::seconds timeout(10);
    if (future.wait_for(timeout) == std::future_status::timeout) {
        return OPERATION_FAILURE + " timeout";
    }
    std::string resultMsg = future.get();
    if (resultMsg == MSG_SUCCESS) {
        return OPERATION_SUCCESS;
    }
    return OPERATION_FAILURE + resultMsg;
}

class BmsCloneSystemTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
    static void InstallBundle(
        const std::string &bundleFilePath, const InstallFlag installFlag, std::string &installMsg);
    static void UninstallBundle(const std::string &bundleName, std::string &uninstallMsg);
    static sptr<IBundleMgr> GetBundleMgrProxy();
    static sptr<IBundleInstaller> GetInstallerProxy();
    int CheckFileExist(const std::string &str) const;
};

void BmsCloneSystemTest::SetUpTestCase()
{}

void BmsCloneSystemTest::TearDownTestCase()
{}

void BmsCloneSystemTest::SetUp()
{}

void BmsCloneSystemTest::TearDown()
{}

sptr<IBundleMgr> BmsCloneSystemTest::GetBundleMgrProxy()
{
    sptr<ISystemAbilityManager> systemAbilityManager =
        SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (!systemAbilityManager) {
        APP_LOGI("fail to get system ability mgr.");
        return nullptr;
    }

    sptr<IRemoteObject> remoteObject = systemAbilityManager->GetSystemAbility(BUNDLE_MGR_SERVICE_SYS_ABILITY_ID);
    if (!remoteObject) {
        APP_LOGI("fail to get bundle manager proxy.");
        return nullptr;
    }

    APP_LOGI("get bundle manager proxy success.");
    return iface_cast<IBundleMgr>(remoteObject);
}

sptr<IBundleInstaller> BmsCloneSystemTest::GetInstallerProxy()
{
    sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
    if (!bundleMgrProxy) {
        APP_LOGI("bundle mgr proxy is nullptr.");
        return nullptr;
    }

    sptr<IBundleInstaller> installerProxy = bundleMgrProxy->GetBundleInstaller();
    if (!installerProxy) {
        APP_LOGI("fail to get bundle installer proxy.");
        return nullptr; 
    }

    APP_LOGI("get bundle installer proxy success.");
    return installerProxy;
}
void BmsCloneSystemTest::InstallBundle(
    const std::string &bundleFilePath, const InstallFlag installFlag, std::string &installMsg)
{
    sptr<IBundleInstaller> installerProxy = GetInstallerProxy();
    if (!installerProxy) {
        APP_LOGI("get bundle installer Failure.");
        installMsg = "Failure";
        return;
    }
    InstallParam installParam;
    installParam.installFlag = installFlag;
    sptr<StatusReceiverImpl> statusReceiver(new (std::nothrow) StatusReceiverImpl());
    ASSERT_NE(statusReceiver, nullptr);
    bool installResult = installerProxy->Install(bundleFilePath, installParam, statusReceiver);
    ASSERT_TRUE(installResult);
    installMsg = statusReceiver->GetResultMsg();
}

void BmsCloneSystemTest::UninstallBundle(const std::string &bundleName, std::string &uninstallMsg)
{
    sptr<IBundleInstaller> installerProxy = GetInstallerProxy();
    if (!installerProxy) {
        APP_LOGI("get bundle installer Failure.");
        uninstallMsg = "Failure";
        return;
    }

    if (bundleName.empty()) {
        APP_LOGI("bundelname is null.");
        uninstallMsg = "Failure";
    } else {
        sptr<StatusReceiverImpl> statusReceiver(new (std::nothrow) StatusReceiverImpl());
        ASSERT_NE(statusReceiver, nullptr);
        InstallParam installParam;
        bool uninstallResult = installerProxy->Uninstall(bundleName, installParam, statusReceiver);
        ASSERT_TRUE(uninstallResult);
        uninstallMsg = statusReceiver->GetResultMsg();
    }
}
int BmsCloneSystemTest::CheckFileExist(const std::string &str) const
{
    int bundleDataExist = access((str).c_str(), F_OK);
    return bundleDataExist;
}

// HWTEST_F(BmsCloneSystemTest, BMS_bundleClone_0100, Function | MediumTest | Level1)
// {
//     std::cout << "START BMS_bundleClone_0100" << std::endl;
//     std::string installresvec;
//     std::string bundleFilePath = THIRD_BUNDLE_PATH + "amsSystemTestC.hap";
//     std::string appName = "com.ohos.amsst.appC";
//     InstallBundle(bundleFilePath, InstallFlag::NORMAL, installresvec);
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     EXPECT_EQ(installresvec, "Success") << "install fail!";
//     bool cloneResult = bundleMgrProxy->BundleClone(appName);
//     EXPECT_TRUE(cloneResult);
//     std::cout << "END BMS_bundleClone_0100" << std::endl;
// }

// HWTEST_F(BmsCloneSystemTest, BMS_bundleClone_0100, Function | MediumTest | Level1)
// {
//     std::cout << "START BMS_bundleClone_0100" << std::endl;
//     std::string appName = "com.ohos.amsst.appC";
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     Want want1;
//     ElementName name1;
//     name1.SetAbilityName("AmsStAbilityC1");
//     name1.SetBundleName(appName);
//     want1.SetElement(name1);
//     AbilityInfo abilityInfo;
//     bundleMgrProxy->QueryAbilityInfo(want1, abilityInfo);
//     std::cout << "ablityname: " << abilityInfo.name << std::endl;
//     std::cout << "bundleName: " << abilityInfo.applicationInfo.bundleName << std::endl;
//     std::cout << "isCloned  : " << abilityInfo.applicationInfo.isCloned << std::endl;
//     std::cout << "uid       : " << abilityInfo.applicationInfo.uid << std::endl;
//     std::cout << "***** QueryAbilityInfo_test *****" << std::endl;
//     bool queryResult = bundleMgrProxy->QueryAbilityInfo(want1, abilityInfo);
//     EXPECT_TRUE(queryResult);

//     std::vector<AbilityInfo> abilityInfos;
//     bundleMgrProxy->QueryAbilityInfosForClone(want1, abilityInfos);
//     std::cout << "***** QueryAbilityInfosForClone_test_001 *****" << std::endl;
//     std::cout << "abilityInfos.size: " <<abilityInfos.size() << std::endl;
//     for (auto &item : abilityInfos)
//     {
//         std::cout << "ablityname: " << item.name << std::endl;
//         std::cout << "bundleName: " << item.applicationInfo.bundleName << std::endl;
//         std::cout << "isCloned  : " << item.applicationInfo.isCloned << std::endl;
//         std::cout << "uid       : " << item.applicationInfo.uid << std::endl;
//     }
//     std::cout << "***** QueryAbilityInfosForClone_test_001 *****" << std::endl;

//     Want want2;
//     ElementName name2;
//     name2.SetAbilityName("AmsStAbilityC2");
//     name2.SetBundleName(appName);
//     want2.SetElement(name2);
//     bundleMgrProxy->QueryAbilityInfosForClone(want2, abilityInfos);
//     std::cout << "***** QueryAbilityInfosForClone_test_002 *****" << std::endl;
//     std::cout << "abilityInfos.size: " <<abilityInfos.size() << std::endl;
//     for (auto &item : abilityInfos)
//     {
//         std::cout << "ablityname: " << item.name << std::endl;
//         std::cout << "bundleName: " << item.applicationInfo.bundleName << std::endl;
//         std::cout << "isCloned  : " << item.applicationInfo.isCloned << std::endl;
//         std::cout << "uid       : " << item.applicationInfo.uid << std::endl;
//     }
//     std::cout << "***** QueryAbilityInfosForClone_test_002 *****" << std::endl;
//     std::cout << "END BMS_bundleClone_0100" << std::endl;
// }
// HWTEST_F(BmsCloneSystemTest, BMS_bundleClone_0100, Function | MediumTest | Level1)
// {
//     std::cout << "START BMS_bundleClone_0100" << std::endl; 
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     EXPECT_EQ(installresvec, "Success") << "install fail!";
//     bool cloneResult = bundleMgrProxy->BundleClone(appName);
//     EXPECT_TRUE(cloneResult);
// }
// HWTEST_F(BmsCloneSystemTest, BMS_bundleClone_0200, Function | MediumTest | Level1)
// {
//     std::cout << "START BMS_bundleClone_0200" << std::endl;
//     std::string installresvec;
//     std::string bundleFilePath = THIRD_BUNDLE_PATH + "amsSystemTestC.hap";
//     std::string appName = "com.ohos.amsst.appC";
//     InstallBundle(bundleFilePath, InstallFlag::NORMAL, installresvec);
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     EXPECT_EQ(installresvec, "Success") << "install fail!";
//     bool cloneResult = bundleMgrProxy->BundleClone(appName);
//     EXPECT_TRUE(cloneResult);
//     Want want1;
//     ElementName name1;
//     name1.SetAbilityName("AmsStAbilityC1");
//     name1.SetBundleName(appName);
//     want1.SetElement(name1);
//     AbilityInfo abilityInfo;
//     bundleMgrProxy->QueryAbilityInfo(want1, abilityInfo);
//     std::cout << "ablityname: " << abilityInfo.name << std::endl;
//     std::cout << "bundleName: " << abilityInfo.applicationInfo.bundleName << std::endl;
//     std::cout << "isCloned  : " << abilityInfo.applicationInfo.isCloned << std::endl;
//     std::cout << "uid       : " << abilityInfo.applicationInfo.uid << std::endl;
//     std::cout << "***** QueryAbilityInfo_test *****" << std::endl;
//     bool queryResult = bundleMgrProxy->QueryAbilityInfo(want1, abilityInfo);
//     EXPECT_TRUE(queryResult);

//     std::vector<AbilityInfo> abilityInfos;
//     bundleMgrProxy->QueryAbilityInfosForClone(want1, abilityInfos);
//     std::cout << "***** QueryAbilityInfosForClone_test_001 *****" << std::endl;
//     std::cout << "abilityInfos.size: " <<abilityInfos.size() << std::endl;
//     for (auto &item : abilityInfos)
//     {
//         std::cout << "ablityname: " << item.name << std::endl;
//         std::cout << "bundleName: " << item.applicationInfo.bundleName << std::endl;
//         std::cout << "isCloned  : " << item.applicationInfo.isCloned << std::endl;
//         std::cout << "uid       : " << item.applicationInfo.uid << std::endl;
//     }
//     std::cout << "***** QueryAbilityInfosForClone_test_001 *****" << std::endl;

//     Want want2;
//     ElementName name2;
//     name2.SetAbilityName("AmsStAbilityC2");
//     name2.SetBundleName(appName);
//     want2.SetElement(name2);
//     bundleMgrProxy->QueryAbilityInfosForClone(want2, abilityInfos);
//     std::cout << "***** QueryAbilityInfosForClone_test_002 *****" << std::endl;
//     std::cout << "abilityInfos.size: " <<abilityInfos.size() << std::endl;
//     for (auto &item : abilityInfos)
//     {
//         std::cout << "ablityname: " << item.name << std::endl;
//         std::cout << "bundleName: " << item.applicationInfo.bundleName << std::endl;
//         std::cout << "isCloned  : " << item.applicationInfo.isCloned << std::endl;
//         std::cout << "uid       : " << item.applicationInfo.uid << std::endl;
//     }
//     std::cout << "***** QueryAbilityInfosForClone_test_002 *****" << std::endl;
//     std::string uninstallResult;
//     UninstallBundle(appName, uninstallResult);
//     EXPECT_EQ(uninstallResult, "Success") << "uninstall fail!";
//     std::cout << "END BMS_bundleClone_0200" << std::endl;
// }











// HWTEST_F(BmsCloneSystemTest, BMS_bundleClone_0100, Function | MediumTest | Level1)
// {
//     std::cout << "START BMS_bundleClone_0100" << std::endl;
//     std::string installresvec;
//     std::string bundleFilePath = "/data/amsAbilityVisibleTestServiceB.hap";
//     std::string appName = "com.ohos.amsst.appAbilityVisibleServiceB";
//     InstallBundle(bundleFilePath, InstallFlag::NORMAL, installresvec);
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     EXPECT_EQ(installresvec, "Success") << "install fail!";
//     bool cloneResult = bundleMgrProxy->BundleClone(appName);
//     EXPECT_TRUE(cloneResult);
//     Want want1;
//     ElementName name1;
//     name1.SetAbilityName("AmsAbilityVisibleTestPageB1");
//     name1.SetBundleName(appName);
//     want1.SetElement(name1);
//     AbilityInfo abilityInfo;
//     bundleMgrProxy->QueryAbilityInfo(want1, abilityInfo);
//     std::cout << "ablityname: " << abilityInfo.name << std::endl;
//     std::cout << "bundleName: " << abilityInfo.applicationInfo.bundleName << std::endl;
//     std::cout << "isCloned  : " << abilityInfo.applicationInfo.isCloned << std::endl;
//     std::cout << "uid       : " << abilityInfo.applicationInfo.uid << std::endl;
//     std::cout << "***** QueryAbilityInfo_test *****" << std::endl;
//     bool queryResult = bundleMgrProxy->QueryAbilityInfo(want1, abilityInfo);
//     EXPECT_TRUE(queryResult);

//     std::vector<AbilityInfo> abilityInfos;
//     bundleMgrProxy->QueryAbilityInfosForClone(want1, abilityInfos);
//     std::cout << "***** QueryAbilityInfosForClone_test_001 *****" << std::endl;
//     std::cout << "abilityInfos.size: " <<abilityInfos.size() << std::endl;
//     for (auto &item : abilityInfos)
//     {
//         std::cout << "ablityname: " << item.name << std::endl;
//         std::cout << "bundleName: " << item.applicationInfo.bundleName << std::endl;
//         std::cout << "isCloned  : " << item.applicationInfo.isCloned << std::endl;
//         std::cout << "uid       : " << item.applicationInfo.uid << std::endl;
//     }
//     std::cout << "***** QueryAbilityInfosForClone_test_001 *****" << std::endl;

//     Want want2;
//     ElementName name2;
//     name2.SetAbilityName("AmsAbilityVisibleTestPageB2");
//     name2.SetBundleName(appName);
//     want2.SetElement(name2);
//     bundleMgrProxy->QueryAbilityInfosForClone(want2, abilityInfos);
//     std::cout << "***** QueryAbilityInfosForClone_test_002 *****" << std::endl;
//     std::cout << "abilityInfos.size: " <<abilityInfos.size() << std::endl;
//     for (auto &item : abilityInfos)
//     {
//         std::cout << "ablityname: " << item.name << std::endl;
//         std::cout << "bundleName: " << item.applicationInfo.bundleName << std::endl;
//         std::cout << "isCloned  : " << item.applicationInfo.isCloned << std::endl;
//         std::cout << "uid       : " << item.applicationInfo.uid << std::endl;
//     }
//     std::cout << "***** QueryAbilityInfosForClone_test_002 *****" << std::endl;


//     std::cout << "***** QueryAbilityInfoByUri_test_001 *****" << std::endl;
//     AbilityInfo abilityInfoU;
//     bundleMgrProxy->QueryAbilityInfoByUri("dataability:///com.ohos.amsst.appAbilityVisibleServiceB.AmsAbilityVisibleTestData", abilityInfoU);
//     std::cout << "ablityname: " << abilityInfoU.name << std::endl;
//     std::cout << "bundleName: " << abilityInfoU.applicationInfo.bundleName << std::endl;
//     std::cout << "isCloned  : " << abilityInfoU.applicationInfo.isCloned << std::endl;
//     std::cout << "uid       : " << abilityInfoU.applicationInfo.uid << std::endl;
//     std::cout << "***** QueryAbilityInfoByUri_test_002 *****" << std::endl;

//     int userId = Constants::DEFAULT_USERID;
//     int uid = bundleMgrProxy->GetUidByBundleName(appName, userId);
//     EXPECT_GE(uid, Constants::BASE_APP_UID);
//     std::string cloneUid = std::to_string(uid + 1);
//     std::string cloneDataPath = BUNDLE_DATA_ROOT_PATH + appName + "#" + cloneUid;
//     std::string cloneCodePath = BUNDLE_CODE_ROOT_PATH + appName + "#" + cloneUid;
//     int ret1 = CheckFileExist(cloneDataPath);
//     int ret2 = CheckFileExist(cloneCodePath);
//     EXPECT_EQ(ret1, 0);
//     EXPECT_NE(ret2, 0);
//     std::string uninstallResult;
//     UninstallBundle(appName, uninstallResult);
//     int ret3 = CheckFileExist(cloneDataPath);
//     EXPECT_NE(ret3, 0);
//     EXPECT_EQ(uninstallResult, "Success") << "uninstall fail!";
//     std::cout << "END BMS_bundleClone_0100" << std::endl;
// }

// HWTEST_F(BmsCloneSystemTest, BMS_bundleClone_0100, Function | MediumTest | Level1)
// {
//     std::cout << "START BMS_bundleClone_0100" << std::endl;
//     std::string appName = "com.example.third1";
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     Want want;
//     ElementName name;
//     name.SetAbilityName("com.example.third1.MainAbility");
//     name.SetBundleName(appName);
//     want.SetElement(name);
//     AbilityInfo abilityInfo;
//     bundleMgrProxy->QueryAbilityInfo(want, abilityInfo);
//     std::cout << "***** QueryAbilityInfo_test *****" << std::endl;
//     std::cout << abilityInfo.name << std::endl;
//     std::cout << abilityInfo.applicationInfo.bundleName << std::endl;
//     std::cout << abilityInfo.applicationInfo.isCloned << std::endl;
//     std::cout << abilityInfo.applicationInfo.uid << std::endl;
//     std::cout << "***** QueryAbilityInfo_test *****" << std::endl;
//     bool queryResult = bundleMgrProxy->QueryAbilityInfo(want, abilityInfo);
//     EXPECT_TRUE(queryResult);
//     std::cout << "END BMS_bundleClone_0100" << std::endl;
// }

// HWTEST_F(BmsCloneSystemTest, BMS_bundleClone_0200, Function | MediumTest | Level2)
// {
//     std::cout << "START BMS_bundleClone_0200" << std::endl;
//     std::string appName = "com.example.third1";
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     bool cloneResult = bundleMgrProxy->BundleClone(appName);
//     EXPECT_FALSE(cloneResult);
//     std::cout << "END BMS_bundleClone_0200" << std::endl;
// }
// HWTEST_F(BmsCloneSystemTest, BMS_bundleClone_0300, Function | MediumTest | Level1)
// {
//     std::cout << "START BMS_bundleClone_0300" << std::endl;
//     std::string appName = SYSTEM_SETTINGS_BUNDLE_NAME;
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     bool cloneResult = bundleMgrProxy->BundleClone(appName);
//     EXPECT_TRUE(cloneResult);
//     int userId = Constants::DEFAULT_USERID;
//     int uid = bundleMgrProxy->GetUidByBundleName(appName, userId);
//     std::string cloneUid = std::to_string(uid + 1);
//     std::string cloneDataPath = BUNDLE_DATA_ROOT_PATH + appName + "#" + cloneUid;
//     std::string cloneCodePath = BUNDLE_CODE_ROOT_PATH + appName + "#" + cloneUid;
//     int ret1 = CheckFileExist(cloneDataPath);
//     int ret2 = CheckFileExist(cloneCodePath);
//     EXPECT_EQ(ret1, 0);
//     EXPECT_NE(ret2, 0);
//     std::cout << "END BMS_bundleClone_0300" << std::endl;
// }
// HWTEST_F(BmsCloneSystemTest, BMS_removeClonedBundle_0100, Function | MediumTest | Level1)
// {
//     std::cout << "START BMS_removeClonedBundle_0100" << std::endl;
//     std::string installresvec;
//     std::string bundleFilePath = THIRD_BUNDLE_PATH + "bmsThirdBundleTest1.hap";
//     std::string appName = "com.example.third1";
//     InstallBundle(bundleFilePath, InstallFlag::NORMAL, installresvec);
//     EXPECT_EQ(installresvec, "Success") << "install fail!";
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     int userId = Constants::DEFAULT_USERID;
//     int uid = bundleMgrProxy->GetUidByBundleName(appName, userId);
//     EXPECT_GE(uid, Constants::BASE_APP_UID);
//     int newUid = uid + 1;
//     bool cloneResult = bundleMgrProxy->BundleClone(appName);
//     EXPECT_TRUE(cloneResult);
//     bool removeResult = bundleMgrProxy->RemoveClonedBundle(appName, newUid);
//     EXPECT_TRUE(removeResult);
//     std::string cloneUid = std::to_string(newUid);
//     std::string cloneDataPath = BUNDLE_DATA_ROOT_PATH + appName + "#" + cloneUid;
//     std::string cloneCodePath = BUNDLE_CODE_ROOT_PATH + appName + "#" + cloneUid;
//     int ret1 = CheckFileExist(cloneDataPath);
//     int ret2 = CheckFileExist(cloneCodePath);
//     EXPECT_NE(ret1, 0);
//     EXPECT_NE(ret2, 0);
//     std::string uninstallResult;
//     UninstallBundle(appName, uninstallResult);
//     EXPECT_EQ(uninstallResult, "Success") << "uninstall fail!";
//     std::cout << "END BMS_removeClonedBundle_0100" << std::endl;
// }

// HWTEST_F(BmsCloneSystemTest, BMS_removeClonedBundle_0200, Function | MediumTest | Level2)
// {
//     std::cout << "START BMS_removeClonedBundle_0200" << std::endl;
//     std::string installresvec;
//     std::string bundleFilePath = THIRD_BUNDLE_PATH + "bmsThirdBundleTest1.hap";
//     std::string appName = "com.example.third1";
//     InstallBundle(bundleFilePath, InstallFlag::NORMAL, installresvec);
//     EXPECT_EQ(installresvec, "Success") << "install fail!";

//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     int userId = Constants::DEFAULT_USERID;
//     int uid = bundleMgrProxy->GetUidByBundleName(appName, userId);
//     EXPECT_GE(uid, Constants::BASE_APP_UID);
//     int newUid = uid + 1;
//     bool removeResult = bundleMgrProxy->RemoveClonedBundle(appName, newUid);
//     EXPECT_FALSE(removeResult);
//     std::string cloneUid = std::to_string(newUid);
//     std::string cloneDataPath = BUNDLE_DATA_ROOT_PATH + appName + "#" + cloneUid;
//     std::string cloneCodePath = BUNDLE_CODE_ROOT_PATH + appName + "#" + cloneUid;
//     int ret1 = CheckFileExist(cloneDataPath);
//     int ret2 = CheckFileExist(cloneCodePath);
//     EXPECT_NE(ret1, 0);
//     EXPECT_NE(ret2, 0);
//     std::string uninstallResult;
//     UninstallBundle(appName, uninstallResult);
//     EXPECT_EQ(uninstallResult, "Success") << "uninstall fail!";
//     std::cout << "END BMS_removeClonedBundle_0200" << std::endl;
// }

// HWTEST_F(BmsCloneSystemTest, BMS_removeClonedBundle_0300, Function | MediumTest | Level2)
// {
//     std::cout << "START BMS_removeClonedBundle_0300" << std::endl;
//     std::string appName = "com.example.third1";
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     bool removeResult = bundleMgrProxy->RemoveClonedBundle(appName, 0);
//     EXPECT_FALSE(removeResult);
//     std::cout << "END BMS_removeClonedBundle_0300" << std::endl;
// }
// HWTEST_F(BmsCloneSystemTest, BMS_removeClonedBundle_0400, Function | MediumTest | Level2)
// {
//     std::cout << "START BMS_removeClonedBundle_0400" << std::endl;
//     std::string installresvec;
//     std::string bundleFilePath = THIRD_BUNDLE_PATH + "bmsThirdBundleTest1.hap";
//     std::string appName = "com.example.third1";
//     InstallBundle(bundleFilePath, InstallFlag::NORMAL, installresvec);
//     EXPECT_EQ(installresvec, "Success") << "install fail!";
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     int userId = Constants::DEFAULT_USERID;
//     int uid = bundleMgrProxy->GetUidByBundleName(appName, userId);
//     EXPECT_GE(uid, Constants::BASE_APP_UID);
//     bool cloneResult = bundleMgrProxy->BundleClone(appName);
//     EXPECT_TRUE(cloneResult);
//     bool removeResult = bundleMgrProxy->RemoveClonedBundle(appName, uid);
//     EXPECT_FALSE(removeResult);
//     int newUid = uid + 1;
//     std::string cloneUid = std::to_string(newUid);
//     std::string cloneDataPath = BUNDLE_DATA_ROOT_PATH + appName + "#" + cloneUid;
//     std::string cloneCodePath = BUNDLE_CODE_ROOT_PATH + appName + "#" + cloneUid;
//     int ret1 = CheckFileExist(cloneDataPath);
//     int ret2 = CheckFileExist(cloneCodePath);
//     EXPECT_EQ(ret1, 0);
//     EXPECT_NE(ret2, 0);
//     std::string uninstallResult;
//     UninstallBundle(appName, uninstallResult);
//     EXPECT_EQ(uninstallResult, "Success") << "uninstall fail!";
//     std::cout << "END BMS_removeClonedBundle_0400" << std::endl;
// }


// HWTEST_F(BmsCloneSystemTest, BMS_bundleClone_0100, Function | MediumTest | Level1)
// {
//     std::cout << "START cat clone" << std::endl;
//     std::string installresvec;
//     std::string bundleFilePath = THIRD_BUNDLE_PATH + "bmsThirdBundleTest1.hap";
//     std::string appName = "com.example.third1";
//     InstallBundle(bundleFilePath, InstallFlag::NORMAL, installresvec);
//     sptr<IBundleMgr> bundleMgrProxy = GetBundleMgrProxy();
//     if (!bundleMgrProxy) {
//         GTEST_LOG_(INFO) << "bundle mgr proxy is nullptr.";
//         EXPECT_EQ(bundleMgrProxy, nullptr);
//     }
//     EXPECT_EQ(installresvec, "Success") << "install fail!";
//     bool cloneResult = bundleMgrProxy->BundleClone(appName);
//     EXPECT_TRUE(cloneResult);
//     Want want;
//     std::vector<AbilityInfo> abilityInfo;
//     bundleMgrProxy->QueryAbilityInfosForClone(want, abilityInfo);
//     for (auto &item : abilityInfo)
//     {
//         std::cout << item.applicationInfo.isCloned << std::endl;
//         std::cout << item.applicationInfo.uid << std::endl;
//     }
//     int userId = Constants::DEFAULT_USERID;
//     int uid = bundleMgrProxy->GetUidByBundleName(appName, userId);
//     EXPECT_GE(uid, Constants::BASE_APP_UID);
//     std::string cloneUid = std::to_string(uid + 1);
//     std::string cloneDataPath = BUNDLE_DATA_ROOT_PATH + appName + "#" + cloneUid;
//     std::string cloneCodePath = BUNDLE_CODE_ROOT_PATH + appName + "#" + cloneUid;
//     int ret1 = CheckFileExist(cloneDataPath);
//     int ret2 = CheckFileExist(cloneCodePath);
//     EXPECT_EQ(ret1, 0);
//     EXPECT_NE(ret2, 0);
//     std::string uninstallResult;
//     UninstallBundle(appName, uninstallResult);
//     int ret3 = CheckFileExist(cloneDataPath);
//     EXPECT_NE(ret3, 0);
//     EXPECT_EQ(uninstallResult, "Success") << "uninstall fail!";
//     std::cout << "END BMS_bundleClone_0100" << std::endl;
// }

}  // namespace AppExecFwk
}  // namespace OHOS