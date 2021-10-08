/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "app_log_wrapper.h"
#include "ability_info.h"
#include "ability_handler.h"
#include "ability_local_record.h"
#include "ability_start_setting.h"
#include "common_event.h"
#include "common_event_manager.h"
#include "context_deal.h"
#include "form_event.h"
#include "form_st_common_info.h"
#include "form_st_util.h"
#include "iservice_registry.h"
#include "nlohmann/json.hpp"
#include "system_ability_definition.h"
#include "stress_test_config_parser.h"

using OHOS::AAFwk::Want;
using namespace testing::ext;
using namespace std::chrono_literals;
using namespace OHOS::STtools;

namespace {
std::vector<std::string> bundleNameList = {
    "com.ohos.form.manager.stress",
};
std::vector<std::string> hapNameList = {
    "fms_stress_test-signed",
};
}  // namespace

namespace OHOS {
namespace AppExecFwk {
    
static StressTestLevel stLevel_;
class FormStressTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    static bool SubscribeEvent();
    static bool PublishEvent(const std::string &eventName, const int &code, const std::string &data);

    void SetUp();
    void TearDown();
    void StartAbilityKitTest(const std::string &abilityName, const std::string &bundleName);
    void TerminateAbility(const std::string &eventName, const std::string &abilityName);

    // Test case
    static void StressTest_0100();
    static void StressTest_0200();
    static void StressTest_0300();
    static void StressTest_1100();
    static void StressTest_1300();
    static void StressTest_1700();
    static void StressTest_1800();

  class FormEventSubscriber : public CommonEventSubscriber {
    public:
        explicit FormEventSubscriber(const CommonEventSubscribeInfo &sp) : CommonEventSubscriber(sp){};
        virtual void OnReceiveEvent(const CommonEventData &data) override;
        ~FormEventSubscriber() = default;
    };

    static sptr<AAFwk::IAbilityManager> abilityMs;
    static FormEvent event;
    static std::vector<std::string> eventList;
    static std::shared_ptr<FormEventSubscriber> subscriber_;

};

std::vector<std::string> FormStressTest::eventList = {
    FORM_EVENT_ABILITY_ONACTIVED, FORM_EVENT_RECV_STRESS_TEST_0100, FORM_EVENT_RECV_STRESS_TEST_0100_01, FORM_EVENT_RECV_STRESS_TEST_0200,
    FORM_EVENT_RECV_STRESS_TEST_0200_01, FORM_EVENT_RECV_STRESS_TEST_0200_02, FORM_EVENT_RECV_STRESS_TEST_0200_03,
    FORM_EVENT_RECV_STRESS_TEST_0300, FORM_EVENT_RECV_STRESS_TEST_0300_01, FORM_EVENT_RECV_STRESS_TEST_0300_02,
    FORM_EVENT_RECV_STRESS_TEST_0400, FORM_EVENT_RECV_STRESS_TEST_0500, 
    FORM_EVENT_RECV_STRESS_TEST_1100, FORM_EVENT_RECV_STRESS_TEST_1100_01, FORM_EVENT_RECV_STRESS_TEST_1100_02,
    FORM_EVENT_RECV_STRESS_TEST_1100_03, FORM_EVENT_RECV_STRESS_TEST_1300, FORM_EVENT_RECV_STRESS_TEST_1300_01,
    FORM_EVENT_RECV_STRESS_TEST_1300_02, FORM_EVENT_RECV_STRESS_TEST_1300_03,
    FORM_EVENT_RECV_STRESS_TEST_1700, FORM_EVENT_RECV_STRESS_TEST_1700_01, FORM_EVENT_RECV_STRESS_TEST_1700_02,
    FORM_EVENT_RECV_STRESS_TEST_1800,
};

bool PublishEvent(const std::string &eventName, const int &code, const std::string &data)
{
    Want want;
    want.SetAction(eventName);
    CommonEventData commonData;
    commonData.SetWant(want);
    commonData.SetCode(code);
    commonData.SetData(data);
    return CommonEventManager::PublishCommonEvent(commonData);
}

FormEvent FormStressTest::event = FormEvent();
sptr<AAFwk::IAbilityManager> FormStressTest::abilityMs = nullptr;
std::shared_ptr<FormStressTest::FormEventSubscriber> FormStressTest::subscriber_ = nullptr;
void FormStressTest::FormEventSubscriber::OnReceiveEvent(const CommonEventData &data)
{
    GTEST_LOG_(INFO) << "OnReceiveEvent: event=" << data.GetWant().GetAction();
    GTEST_LOG_(INFO) << "OnReceiveEvent: data=" << data.GetData();
    GTEST_LOG_(INFO) << "OnReceiveEvent: code=" << data.GetCode();
    SystemTestFormUtil::Completed(event, data.GetWant().GetAction(), data.GetCode(), data.GetData());
}

void FormStressTest::SetUpTestCase()
{
    SystemTestFormUtil::InstallHaps(hapNameList);
    if (!SubscribeEvent()) {
        GTEST_LOG_(INFO) << "SubscribeEvent error";
    }

    StressTestConfigParser stcp;
    stcp.ParseForStressTest(STRESS_TEST_CONFIG_FILE_PATH, stLevel_);
    std::cout << "stress test level : "
              << "executionTimes : " << stLevel_.executionTimesLevel << std::endl;
}

void FormStressTest::TearDownTestCase()
{
    GTEST_LOG_(INFO) << "UnSubscribeCommonEvent calld";
    SystemTestFormUtil::UninstallBundle(bundleNameList);
    CommonEventManager::UnSubscribeCommonEvent(subscriber_);
}

void FormStressTest::SetUp()
{
}

void FormStressTest::TearDown()
{
    GTEST_LOG_(INFO) << "CleanMsg calld";
    SystemTestFormUtil::CleanMsg(event);
    // SystemTestFormUtil::CleanMsg(formEvent);
}
bool FormStressTest::SubscribeEvent()
{
    GTEST_LOG_(INFO) << "SubscribeEvent calld";
    MatchingSkills matchingSkills;
    for (const auto &e : eventList) {
        matchingSkills.AddEvent(e);
    }
    CommonEventSubscribeInfo subscribeInfo(matchingSkills);
    subscribeInfo.SetPriority(1);
    subscriber_ = std::make_shared<FormEventSubscriber>(subscribeInfo);
    return CommonEventManager::SubscribeCommonEvent(subscriber_);
}

void FormStressTest::StressTest_0100()
{
    std::string bundleName = "com.ohos.form.manager.stress";
    std::string abilityName = "FormAbilityStress";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    // AcquireForm
    std::string eventData = FORM_EVENT_REQ_STRESS_TEST_0100;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_STRESS_TEST_0100, 100, eventData);

    // OnAcquired
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0100, 101));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0100, 101);
    std::string formId = data;

    // OnUpdate
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0100, 102));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0100, 102);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_0100 AcquireForm,  result:" << result;
    }

    // DeleteForm Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0100_01, 103));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0100_01, 103);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_0100 DeleteForm,  result:" << result;
    }

    SystemTestFormUtil::CleanMsg(event);
}

void FormStressTest::StressTest_0200()
{
    std::string bundleName = "com.ohos.form.manager.stress";
    std::string abilityName = "FormAbilityStress";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    // AcquireForm
    std::string eventData = FORM_EVENT_REQ_STRESS_TEST_0200;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_STRESS_TEST_0200, 200, eventData);

    // OnAcquired
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0200, 201));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0200, 201);
    std::string formId = data;
    GTEST_LOG_(INFO) << "FMS_stressTest_0200 AcquireForm,  formId:" << formId;

    // OnUpdate
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0200, 202));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0200, 202);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_0200 AcquireForm 001,  result:" << result;
    }

    // ReleaseForm Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0200_01, 203));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0200_01, 203);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_0200 ReleaseForm,  result:" << result;
    }

    // OnAcquired
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0200_02, 204));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0200_02, 204);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_0200 AcquireForm 002,  result:" << result;
    }

    // DeleteForm Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0200_03, 205));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0200_03, 205);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_0200 DeleteForm,  result:" << result;
    }

    SystemTestFormUtil::CleanMsg(event);
}

void FormStressTest::StressTest_0300()
{
    std::string bundleName = "com.ohos.form.manager.stress";
    std::string abilityName = "FormAbilityStress";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    // AcquireForm
    std::string eventData = FORM_EVENT_REQ_STRESS_TEST_0300;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_STRESS_TEST_0300, 300, eventData);

    // OnAcquired
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0300, 301));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0300, 301);
    std::string formId = data;

    // OnUpdate
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0300, 302));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0300, 302);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_0300 AcquireForm,  result:" << result;
    }

    // CastTempForm Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0300_01, 303));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0300_01, 303);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_0300 CastTempForm,  result:" << result;
    }

    // DeleteForm Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_0300_02, 304));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_0300_02, 304);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_0300 DeleteForm,  result:" << result;
    }

    SystemTestFormUtil::CleanMsg(event);
}

void FormStressTest::StressTest_1100()
{
    std::string bundleName = "com.ohos.form.manager.stress";
    std::string abilityName = "FormAbilityStress";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    // AcquireForm
    std::string eventData = FORM_EVENT_REQ_STRESS_TEST_1100;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_STRESS_TEST_1100, 1100, eventData);

    // OnAcquired
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1100, 1101));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1100, 1101);
    std::string formId = data;

    // OnUpdate
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1100, 1102));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1100, 1102);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1100 AcquireForm,  result:" << result;
    }

    // NotifyInvisibleForms Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1100_01, 1103));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1100_01, 1103);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1100 NotifyInvisibleForms,  result:" << result;
    }

    // NotifyVisibleForms Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1100_02, 1104));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1100_02, 1104);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1100 notifyVisibleForms,  result:" << result;
    }

    // DeleteForm
    eventData = formId;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_STRESS_TEST_1100_03, 1105, eventData);

    // DeleteForm Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1100_03, 1105));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1100_03, 1105);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1100 DeleteForm,  result:" << result;
    }

    SystemTestFormUtil::CleanMsg(event);
}

void FormStressTest::StressTest_1300()
{
    std::string bundleName = "com.ohos.form.manager.stress";
    std::string abilityName = "FormAbilityStress";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    // AcquireForm
    std::string eventData = FORM_EVENT_REQ_STRESS_TEST_1300;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_STRESS_TEST_1300, 1300, eventData);

    // OnAcquired
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1300, 1301));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1300, 1301);
    std::string formId = data;

    // OnUpdate
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1300, 1302));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1300, 1302);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1300 AcquireForm,  result:" << result;
    }

    // EnableUpdateForm Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1300_01, 1303));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1300_01, 1303);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1300 EnableUpdateForm,  result:" << result;
    }

    // DisableUpdateForm Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1300_02, 1304));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1300_02, 1304);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1300 DisableUpdateForm,  result:" << result;
    }

    // DeleteForm
    eventData = formId;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_STRESS_TEST_1300_03, 1305, eventData);

    // DeleteForm Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1300_03, 1305));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1300_03, 1305);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1300 DeleteForm,  result:" << result;
    }

    SystemTestFormUtil::CleanMsg(event);
}

void FormStressTest::StressTest_1700()
{
    std::string bundleName = "com.ohos.form.manager.stress";
    std::string abilityName = "FormAbilityStress";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

   // GetAllFormsInfo
    std::string eventData = FORM_EVENT_REQ_STRESS_TEST_1700;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_STRESS_TEST_1700, 1700, eventData);

    // GetAllFormsInfo Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1700, 1700));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1700, 1700);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1700 GetAllFormsInfo,  result:" << result;
    }

    // GetFormsInfoByApp Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1700_01, 1701));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1700_01, 1701);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1700 GetFormsInfoByApp,  result:" << result;
    }

    // GetFormsInfoByModule Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1700_02, 1702));
    data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1700_02, 1702);
    result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1700 GetFormsInfoByModule,  result:" << result;
    }

    SystemTestFormUtil::CleanMsg(event);
}

void FormStressTest::StressTest_1800()
{
    std::string bundleName = "com.ohos.form.manager.stress";
    std::string abilityName = "FormAbilityStress";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

   // CheckFMSReady
    std::string eventData = FORM_EVENT_REQ_STRESS_TEST_1800;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_STRESS_TEST_1800, 1800, eventData);

    // CheckFMSReady Result
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_STRESS_TEST_1800, 1800));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_STRESS_TEST_1800, 1800);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (result) {
        GTEST_LOG_(INFO) << "FMS_stressTest_1800 CheckFMSReady,  result:" << result;
    }

    SystemTestFormUtil::CleanMsg(event);
}

/**
 * @tc.number: FMS_stressTest_0100
 * @tc.name: 对创建卡片、删除卡片接口进行压力测试
 * @tc.desc: 
 * 
 * 预置条件: 
 * 1.卡片使用方A有卡片使用权限
 * 2.卡片提供方A已经提供可创建的卡片
 * 
 * 测试步骤:
 * 循环执行下面1～2，直到达到所定结束条件为止：
 * 1.卡片使用方A创建1张卡片提供方A提供的卡片，验证创建卡片接口返回结果。
 * 2.卡片使用方A删除已创建卡片，验证删除卡片接口返回结果。
 * 
 * 预期结果: 
 * 1. 创建卡片接口返回成功。
 * 2. 删除卡片接口返回成功。
 */
HWTEST_F(FormStressTest, FMS_stressTest_0100, Function | MediumTest | Level2)
{
    std::cout << "START FMS_stressTest_0100" << std::endl;

    for (int iExecutionTimes = 0; iExecutionTimes < stLevel_.executionTimesLevel; iExecutionTimes++) {
        FormStressTest::StressTest_0100();
        std::cout << "FMS_stressTest_0100 ExecutionTimes:" << iExecutionTimes + 1 << std::endl;
    }

    std::cout << "END FMS_stressTest_0100" << std::endl;
}

/**
 * @tc.number: FMS_stressTest_0200
 * @tc.name: 对创建卡片、删除卡片、释放卡片接口进行压力测试
 * @tc.desc: 
 * 
 * 预置条件: 
 * 1.卡片使用方A有卡片使用权限
 * 2.卡片提供方A已经提供可创建的卡片
 * 
 * 测试步骤:
 * 循环执行下面1～9，直到达到所定结束条件为止：
 * 1.卡片使用方A创建1张卡片提供方A的无缓存卡片，验证创建卡片接口返回结果。
 * 2.卡片使用方A利用释放卡片接口释放1创建的卡片，验证释放卡片接口返回结果。
 * 3.卡片使用方A创建1张卡片提供方A的有缓存卡片，验证创建卡片接口返回结果。
 * 4.卡片使用方A删除3创建的卡片，验证删除卡片接口返回结果。
 * 
 * 预期结果: 
 * 创建卡片接口返回成功。
 * 释放卡片接口返回成功。
 * 删除卡片接口返回成功。
 */
HWTEST_F(FormStressTest, FMS_stressTest_0200, Function | MediumTest | Level2)
{
    std::cout << "START FMS_stressTest_0200" << std::endl;

    for (int iExecutionTimes = 0; iExecutionTimes < stLevel_.executionTimesLevel; iExecutionTimes++) {
        FormStressTest::StressTest_0200();
        std::cout << "FMS_stressTest_0200 ExecutionTimes:" << iExecutionTimes + 1 << std::endl;
    }

    std::cout << "END FMS_stressTest_0200" << std::endl;
}

/**
 * @tc.number: FMS_stressTest_0300
 * @tc.name: 对创建卡片、临时卡片转常态卡片、删除卡片的外部接口进行压力测试。
 * @tc.desc: 
 * 
 * 预置条件: 
 * 1.卡片使用方A有卡片使用权限
 * 2.卡片提供方A已经提供可创建的卡片
 * 
 * 测试步骤:
 * 循环执行下面1～9，直到达到所定结束条件为止：
 * 1.卡片使用方A创建1张卡片提供方A的临时卡片，验证创建卡片接口返回结果。
 * 2.卡片使用方A把1创建的临时卡片转为常态卡片，验证临时卡片转为常态卡片接口返回结果。
 * 3.卡片使用方A利用删除卡片接口删除2转换的卡片，验证删除卡片接口返回结果。
 * 
 * 预期结果: 
 * 创建卡片接口返回成功。
 * 临时卡片转为常态卡片接口返回成功。
 * 删除卡片接口返回成功。
 */
HWTEST_F(FormStressTest, FMS_stressTest_0300, Function | MediumTest | Level2)
{
    std::cout << "START FMS_stressTest_0300" << std::endl;

    for (int iExecutionTimes = 0; iExecutionTimes < stLevel_.executionTimesLevel; iExecutionTimes++) {
        FormStressTest::StressTest_0300();
        std::cout << "FMS_stressTest_0300 ExecutionTimes:" << iExecutionTimes + 1 << std::endl;
    }

    std::cout << "END FMS_stressTest_0300" << std::endl;
}

/**
 * @tc.number: FMS_stressTest_1100
 * @tc.name: 对通知卡片可见、通知卡片不可见接口进行压力测试
 * @tc.desc: 
 * 
 * 预置条件: 
 * 1.卡片使用方A有卡片使用权限
 * 2.卡片提供方A已经提供可创建的卡片
 * 
 * 测试步骤:
 * 1.卡片使用方A创建1张卡片提供方A常态卡片（卡片设为定时刷新/30分），验证创建卡片接口返回结果。
 * 
 * 循环执行下面2～3，直到达到所定结束条件为止：
 * 2.卡片使用方A对1已创建卡片实施通知卡片不可见，验证通知卡片不可见接口返回结果。
 * 3.卡片使用方A对1已创建卡片实施通知卡片可见，验证通知卡片可见接口返回结果。
 * 
 * 预期结果: 
 * 通知卡片不可见接口返回成功。
 * 通知卡片可见接口返回成功。
 */
HWTEST_F(FormStressTest, FMS_stressTest_1100, Function | MediumTest | Level2)
{
    std::cout << "START FMS_stressTest_1100" << std::endl;

    for (int iExecutionTimes = 0; iExecutionTimes < stLevel_.executionTimesLevel; iExecutionTimes++) {
        FormStressTest::StressTest_1100();
        std::cout << "FMS_stressTest_1100 ExecutionTimes:" << iExecutionTimes + 1 << std::endl;
    }

    std::cout << "END FMS_stressTest_1100" << std::endl;
}

/**
 * @tc.number: FMS_stressTest_1300
 * @tc.name: 对卡片使用方允许刷新、卡片使用方暂停刷新进行压力测试。
 * @tc.desc: 
 * 
 * 预置条件: 
 * 1.卡片使用方A有卡片使用权限
 * 2.卡片提供方A已经提供可创建的卡片
 * 
 * 测试步骤:
 * 1.卡片使用方A创建1张卡片提供方A常态卡片（卡片设为定时刷新/30分），验证创建卡片接口返回结果。

 * 循环执行下面2～3，直到达到所定结束条件为止：
 * 2.卡片使用方A调用暂停刷新，验证卡片使用方暂停刷新接口返回结果。
 * 3.卡片使用方A调用允许刷新，验证卡片使用方允许刷新接口返回结果。
 * 
 * 预期结果: 
 * 卡片使用方暂停刷新接口返回成功。
 * 卡片使用方允许刷新接口返回成功。
 */
HWTEST_F(FormStressTest, FMS_stressTest_1300, Function | MediumTest | Level2)
{
    std::cout << "START FMS_stressTest_1300" << std::endl;

    for (int iExecutionTimes = 0; iExecutionTimes < stLevel_.executionTimesLevel; iExecutionTimes++) {
        FormStressTest::StressTest_1300();
        std::cout << "FMS_stressTest_1300 ExecutionTimes:" << iExecutionTimes + 1 << std::endl;
    }

    std::cout << "END FMS_stressTest_1300" << std::endl;
}

/**
 * @tc.number: FMS_stressTest_1700
 * @tc.name: 对所有卡片配置信息查询，对指定包的卡片配置信息查询，对指定模块的卡片配置信息查询的接口进行压力测试。
 * @tc.desc: 
 * 
 * 预置条件: 
 * 1.卡片使用方A有卡片使用权限
 * 2.卡片提供方A，B已经提供可创建的卡片
 * 
 * 测试步骤:
 * 循环执行下面1～3，直到达到所定结束条件为止：
 * 1.卡片使用方A调用所有卡片配置信息查询接口，验证所有卡片配置信息查询接口返回结果。
 * 2.从上面获取的信息中得到包名，卡片使用方A调用指定包名的卡片配置信息查询接口，验证指定包名的卡片配置信息查询接口返回结果。
 * 3.从上面获取的信息中得到模块名，卡片使用方A调用指定模块名的卡片配置信息查询接口，验证指定模块名的卡片配置信息查询接口返回结果。
 * 
 * 预期结果: 
 * 所有卡片配置信息查询接口返回成功.
 * 指定包的卡片配置信息查询接口返回成功。
 * 指定模块的卡片配置信息查询接口返回成功。
 */
HWTEST_F(FormStressTest, FMS_stressTest_1700, Function | MediumTest | Level2)
{
    std::cout << "START FMS_stressTest_1700" << std::endl;

    for (int iExecutionTimes = 0; iExecutionTimes < stLevel_.executionTimesLevel; iExecutionTimes++) {
        FormStressTest::StressTest_1700();
        std::cout << "FMS_stressTest_1700 ExecutionTimes:" << iExecutionTimes + 1 << std::endl;
    }

    std::cout << "END FMS_stressTest_1700" << std::endl;
}

/**
 * @tc.number: FMS_stressTest_1700
 * @tc.name: 对FMS状态检查的外部接口进行压力测试。
 * @tc.desc: 
 * 
 * 预置条件: 
 * 1.FMS为启动状态
 * 
 * 测试步骤:
 * 循环执行下面1，直到达到所定结束条件为止：
 * 1.调用FMS状态检查接口，验证FMS状态检查接口返回结果。
 * 
 * 预期结果: 
 * FMS状态检查接口返回成功.
 */
HWTEST_F(FormStressTest, FMS_stressTest_1800, Function | MediumTest | Level2)
{
    std::cout << "START FMS_stressTest_1800" << std::endl;

    for (int iExecutionTimes = 0; iExecutionTimes < stLevel_.executionTimesLevel; iExecutionTimes++) {
        FormStressTest::StressTest_1800();
        std::cout << "FMS_stressTest_1800 ExecutionTimes:" << iExecutionTimes + 1 << std::endl;
    }

    std::cout << "END FMS_stressTest_1800" << std::endl;
}
}  // namespace AppExecFwk
}  // namespace OHOS