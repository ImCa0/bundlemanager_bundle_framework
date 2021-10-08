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

using OHOS::AAFwk::Want;
using namespace testing::ext;
using namespace std::chrono_literals;
using namespace OHOS::STtools;

namespace {
std::vector<std::string> bundleNameList = {
    "com.ohos.form.manager.normal",
    "com.ohos.form.manager.normalb",
    // "com.ohos.form.manager.notsystemapp",
    // "com.ohos.form.manager.nopermission",
};
std::vector<std::string> hapNameList = {
    "fmsSystemTestHostNormal-signed",
    "fmsSystemTestHostNormalB-signed",
};

std::string catchFormId; // FormId when creating a cached form
}  // namespace

namespace OHOS {
namespace AppExecFwk {
class FormAcquireFormTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

    static bool SubscribeEvent();

    void SetUp();
    void TearDown();

    void StartAbilityKitTest(const std::string &abilityName, const std::string &bundleName);
    void TerminateAbility(const std::string &eventName, const std::string &abilityName);
  
  class FormEventSubscriber : public CommonEventSubscriber {
    public:
        explicit FormEventSubscriber(const CommonEventSubscribeInfo &sp) : CommonEventSubscriber(sp){};
        virtual void OnReceiveEvent(const CommonEventData &data) override;
        ~FormEventSubscriber() = default;
    };

    static sptr<AAFwk::IAbilityManager> abilityMs;
    static FormEvent event;
    // static FormEvent formEvent;
    static std::vector<std::string> eventList;
    static std::shared_ptr<FormEventSubscriber> subscriber_;

    void FmsAcquireForm1600();
    void FmsAcquireForm1600_1();
    void FmsAcquireForm1800();
    void FmsAcquireForm1800_1();
    void FmsAcquireForm1800_2();
    void FmsAcquireForm1800_3();
};

std::vector<std::string> FormAcquireFormTest::eventList = {FORM_EVENT_RECV_DELETE_FORM_COMMON,
    FORM_EVENT_ABILITY_ONACTIVED, FORM_EVENT_RECV_ACQUIRE_FORM_0100, FORM_EVENT_RECV_ACQUIRE_FORM_0200,
    FORM_EVENT_RECV_ACQUIRE_FORM_0300, FORM_EVENT_RECV_ACQUIRE_FORM_0400, FORM_EVENT_RECV_ACQUIRE_FORM_0500,
    FORM_EVENT_RECV_ACQUIRE_FORM_0600, FORM_EVENT_RECV_ACQUIRE_FORM_0700, FORM_EVENT_RECV_ACQUIRE_FORM_1000,
    FORM_EVENT_RECV_ACQUIRE_FORM_1100, FORM_EVENT_RECV_ACQUIRE_FORM_1200, FORM_EVENT_RECV_ACQUIRE_FORM_1400,
    FORM_EVENT_RECV_ACQUIRE_FORM_1500, FORM_EVENT_RECV_ACQUIRE_FORM_1600, FORM_EVENT_RECV_ACQUIRE_FORM_1600_1,
    FORM_EVENT_RECV_ACQUIRE_FORM_1800, FORM_EVENT_RECV_ACQUIRE_FORM_1800_1, FORM_EVENT_RECV_ACQUIRE_FORM_1800_2, 
    FORM_EVENT_RECV_ACQUIRE_FORM_1800_3, FORM_EVENT_RECV_ACQUIRE_FORM_1900, FORM_EVENT_RECV_ACQUIRE_FORM_2100,
    FORM_EVENT_RECV_ACQUIRE_FORM_2200, FORM_EVENT_RECV_ACQUIRE_FORM_2300, FORM_EVENT_RECV_ACQUIRE_FORM_2500,
    FORM_EVENT_RECV_ACQUIRE_FORM_1500_1, FORM_EVENT_RECV_ACQUIRE_FORM_2600, FORM_EVENT_RECV_ACQUIRE_FORM_2600_1,
};


FormEvent FormAcquireFormTest::event = FormEvent();
// FormEvent FormAcquireFormTest::formEvent = FormEvent();
sptr<AAFwk::IAbilityManager> FormAcquireFormTest::abilityMs = nullptr;
std::shared_ptr<FormAcquireFormTest::FormEventSubscriber> FormAcquireFormTest::subscriber_ = nullptr;
void FormAcquireFormTest::FormEventSubscriber::OnReceiveEvent(const CommonEventData &data)
{
    GTEST_LOG_(INFO) << "OnReceiveEvent: event=" << data.GetWant().GetAction();
    GTEST_LOG_(INFO) << "OnReceiveEvent: data=" << data.GetData();
    GTEST_LOG_(INFO) << "OnReceiveEvent: code=" << data.GetCode();
    SystemTestFormUtil::Completed(event, data.GetWant().GetAction(), data.GetCode(), data.GetData());
}

void FormAcquireFormTest::SetUpTestCase()
{    
    SystemTestFormUtil::InstallHaps(hapNameList);
    if (!SubscribeEvent()) {
        GTEST_LOG_(INFO) << "SubscribeEvent error";
    }
}

void FormAcquireFormTest::TearDownTestCase()
{
    GTEST_LOG_(INFO) << "UnSubscribeCommonEvent calld";
    SystemTestFormUtil::UninstallBundle(bundleNameList);
    CommonEventManager::UnSubscribeCommonEvent(subscriber_);
}

void FormAcquireFormTest::SetUp()
{
}

void FormAcquireFormTest::TearDown()
{
    GTEST_LOG_(INFO) << "CleanMsg calld";
    SystemTestFormUtil::CleanMsg(event);
    // SystemTestFormUtil::CleanMsg(formEvent);
}
bool FormAcquireFormTest::SubscribeEvent()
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

/**
 * @tc.number: FMS_acquireForm_0100
 * @tc.name: Form user is not a system application
 * @tc.desc: 
 * Preset conditions: 
 *  1.Form user is not a system application
 *  2.Set the following parameters: 
 *    ·formId: 0
 *    ·bundleName: "com.form.formsystemtestservicea"
 *    ·moduleName: "formmodule001"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:1
 *    ·tempFormFlag:false
 * Expected results: Failed to add form.(Error reason: Form user is not a system application.)
 */
// HWTEST_F(FormAcquireFormTest, FMS_acquireForm_0100, Function | MediumTest | Level1)
// {
//     std::cout << "START FMS_acquireForm_0100" << std::endl;

//     std::string bundleName = "com.ohos.form.manager.notsystemapp";
//     std::string abilityName = "FormAbilityNotSys";
//     MAP_STR_STR params;
//     Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
//     SystemTestFormUtil::StartAbility(want, abilityMs);
//     EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

//     std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_0100;
//     SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_0100, 100, eventData);
//     EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_0100, 100));
//     std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_0100, 100);
//     bool result = data == "false";
//     EXPECT_TRUE(result);
//     if (!result) {
//         GTEST_LOG_(INFO) << "FMS_acquireForm_0100,  result:" << result;
//     }

//     std::cout << "END FMS_acquireForm_0100" << std::endl;
// }

/**
 * @tc.number: FMS_acquireForm_0200
 * @tc.name: The form user does not have permission to use the form
 * @tc.desc: 
 * Preset conditions: 
 *  1.The form user does not have permission to use the form
 *  2.Set the following parameters: 
 *    ·formId: 0
 *    ·bundleName: "com.form.formsystemtestservicea"
 *    ·moduleName: "formmodule001"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:1
 *    ·tempFormFlag:false
 * Expected results: Failed to add form.(Error reason: The form user does not have permission to use the form.)
 */
// HWTEST_F(FormAcquireFormTest, FMS_acquireForm_0200, Function | MediumTest | Level1)
// {
//     std::cout << "START FMS_acquireForm_0200" << std::endl;

//     std::string bundleName = "com.ohos.form.manager.nopermission";
//     std::string abilityName = "FormAbilityNoPerm";
//     MAP_STR_STR params;
//     Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
//     SystemTestFormUtil::StartAbility(want, abilityMs);
//     EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

//     std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_0200;
//     SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_0200, 200, eventData);
//     EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_0200, 200));
//     std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_0200, 200);
//     bool result = data == "false";
//     EXPECT_TRUE(result);
//     if (!result) {
//         GTEST_LOG_(INFO) << "FMS_acquireForm_0200,  result:" << result;
//     }

//     std::cout << "END FMS_acquireForm_0200" << std::endl;
// }

/**
 * @tc.number: FMS_acquireForm_0300
 * @tc.name: Failed to add form when parameter formId is wrong.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.The form provider has provided usable forms
 *  3.Set the following parameters: 
 *    ·formId: -1
 *    ·bundleName: "com.form.formsystemtestservicea"
 *    ·moduleName: "formmodule001"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:1
 *    ·tempFormFlag:false
 * Expected results: Failed to add form.(Error reason: formId is wrong.)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_0300, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_0300" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_0300;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_0300, 300, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_0300, 300));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_0300, 300);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_0300,  result:" << result;
    }
    std::cout << "END FMS_acquireForm_0300" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_0400
 * @tc.name: Failed to add form when parameter bundlename is wrong.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.The form provider has provided usable forms
 *  3.Set the following parameters: 
 *    ·formId: 0
 *    ·bundleName: "com.form.bundlename99"
 *    ·moduleName: "formmodule001"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:1
 *    ·tempFormFlag:false
 * Expected results: Failed to add form.(Error reason: bundleName is wrong.)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_0400, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_0400" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_0400;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_0400, 400, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_0400, 400));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_0400, 400);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_0400,  result:" << result;
    }
    std::cout << "END FMS_acquireForm_0400" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_0500
 * @tc.name: Failed to add form when parameter moduleName is wrong.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.The form provider has provided usable forms
 *  3.Set the following parameters: 
 *    ·formId: 0
 *    ·bundleName: "com.form.formsystemtestservicea"
 *    ·moduleName: "moduleName99"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:1
 *    ·tempFormFlag:false
 * Expected results: Failed to add form.(Error reason: moduleName is wrong.)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_0500, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_0500" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_0500;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_0500, 500, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_0500, 500));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_0500, 500);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_0500,  result:" << result;
    }
    std::cout << "END FMS_acquireForm_0500" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_0600
 * @tc.name: Failed to add form when parameter formName is wrong.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.The form provider has provided usable forms
 *  3.Set the following parameters: 
 *    ·formId: 0
 *    ·bundleName: "com.form.formsystemtestservicea"
 *    ·moduleName: "formmodule001"
 *    ·formName: "formName999"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:1
 *    ·tempFormFlag:false
 * Expected results: Failed to add form.(Error reason: formName is wrong.)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_0600, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_0600" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_0600;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_0600, 600, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_0600, 600));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_0600, 600);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_0600,  result:" << result;
    }
    std::cout << "END FMS_acquireForm_0600" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_0700
 * @tc.name: Failed to add form when parameter abilityName is wrong.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.The form provider has provided usable forms
 *  3.Set the following parameters: 
 *    ·formId: 0
 *    ·bundleName: "com.form.formsystemtestservicea"
 *    ·moduleName: "formmodule001"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "abilityName9"
 *    ·formDimension:1
 *    ·tempFormFlag:false
 * Expected results: Failed to add form.(Error reason: abilityName is wrong.)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_0700, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_0700" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_0700;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_0700, 700, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_0700, 700));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_0700, 700);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_0700,  result:" << result;
    }
    std::cout << "END FMS_acquireForm_0700" << std::endl;
}
/**
 * @tc.number: FMS_acquireForm_1000
 * @tc.name: Failed to add form when parameter form dimension is wrong.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.The form provider has provided usable forms
 *  3.Set the following parameters: 
 *    ·formId: 0
 *    ·bundleName: "com.form.formsystemtestservicea"
 *    ·moduleName: "formmodule001"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:0
 *    ·tempFormFlag:false
 * Expected results: Failed to add form.(Error reason: form dimension is wrong.)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_1000, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_1000" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_1000;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1000, 1000, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1000, 1000));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1000, 1000);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1000,  result:" << result;
    }
    std::cout << "END FMS_acquireForm_1000" << std::endl;
}
/**
 * @tc.number: FMS_acquireForm_1100
 * @tc.name: When the formId is set to 0, a non cached form is added.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.The form provider has provided usable forms, and the form view data does not exceed 1K
 *  3.Set the following parameters: 
 *    ·formId: 0
 *    ·bundleName: "com.form.formsystemtestservicea"
 *    ·moduleName: "formmodule001"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:1
 *    ·tempFormFlag:false
 * Expected results: 1.form configuration information query succeeded.2.provider pulled up successfully.
 *    3.return no data form object.4.Store form view data in cache.
 *    5.onCreateForm is triggered.6.onAcquire is triggered.
 *    7.return form object with data.8.form added successfully.
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_1100, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_1100" << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_1100;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1100, 1100, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1100, 1100));
    std::string strFormId = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1100, 1100);
    bool result = !strFormId.empty();
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1100,  result:" << result;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1100,  formId:" << strFormId;
    }

    catchFormId = strFormId;

    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1100, 1101));
    std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1100, 1101);
    bool result2 = !data2.empty();    
    EXPECT_TRUE(result2);
    if (!result2) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1100,  result:" << result2;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1100,  formData:" << data2;
    }
    int64_t formId = std::stoll(strFormId);
    std::string cachedData = SystemTestFormUtil::QueryFormInfoByFormId(formId);
    GTEST_LOG_(INFO) << "FMS_acquireForm_1100,  cachedData:" << cachedData;

    // wait delete form    
    // EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    // std::string data3 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    // bool result3 = data3 == "true";
    // EXPECT_TRUE(result3);
    // if (!result3) {
    //     GTEST_LOG_(INFO) << "FMS_acquireForm_1100,  delete form, result:" << result3;
    // }

    std::cout << "END FMS_acquireForm_1100" << std::endl;
}
/**
 * @tc.number: FMS_acquireForm_1200
 * @tc.name: When the form ID is set to 0, a non cached form is added.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.Form provider B has provided usable forms and the form view data exceeds 1K
 *  3.Set the following parameters: 
 *    ·formId: 0
 *    ·bundleName: "com.form.formsystemtestserviceb"
 *    ·moduleName: "formmodule001"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:1
 *    ·tempFormFlag:false
 * Expected results: 1.form configuration information query succeeded.2.provider pulled up successfully.3.return no data form object.
 *           4.Form view data is not stored in the cache.5.onCreateForm is triggered.6.onAcquire is triggered.
 *           7.return form object with data.8.form added successfully.
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_1200, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_1200" << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_1200;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1200, 1200, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1200, 1200));
    std::string strFormId = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1200, 1200);
    bool result = !strFormId.empty();
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1200,  result:" << result;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1200,  formId:" << strFormId;
    }

    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1200, 1201));
    std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1200, 1201);
    bool result2 = !data2.empty();    
    EXPECT_TRUE(result2);
    if (!result2) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1200,  result:" << result2;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1200,  formData:" << data2;
    }
    
    int64_t formId = std::stoll(strFormId);
    std::string cachedData = SystemTestFormUtil::QueryFormInfoByFormId(formId);
    GTEST_LOG_(INFO) << "FMS_acquireForm_1200,  cachedData:" << cachedData;

    // wait delete form    
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    std::string data3 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    bool result3 = data3 == "true";
    EXPECT_TRUE(result3);
    if (!result3) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1200,  delete form, result:" << result3;
    }
    
    std::cout << "END FMS_acquireForm_1200" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_1400
 * @tc.name: FormId does not match other parameters when adding a cached form.
 * @tc.desc: 
 * Preset conditions: 
 *  1.Form users A and B have permission to use the form
 *  2.Form user A has added a non cached card
 *  (refer to the setting parameters for successfully adding a non cached form)
 *  3.Form user B set the following parameters: 
 *    ·formId: formId added by form user A
 *    ·formName: "formName999"
 *    ·Other parameters are consistent with those of the added form.
 * Expected results: 1.Failed to add form.(Failure reason: formId and form name do not match)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_1400, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_1400" << std::endl;
    std::string bundleName = "com.ohos.form.manager.normalb";
    std::string abilityName = "FormAbilityB";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = catchFormId;
     GTEST_LOG_(INFO) << "FMS_acquireForm_1400,  formId:" << eventData;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1400, 1400, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1400, 1400));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1400, 1400);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1400,  result:" << result;
    }

    std::cout << "END FMS_acquireForm_1400" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_1500
 * @tc.name: Add a cached form.
 * @tc.desc: 
 * Preset conditions: 
 *  1.Form users A and B have permission to use the form
 *  2.Form user A has created a non cached form
 *  (refer to the setting parameters for successfully creating a non cached form)
 *  3.Form users B set the following parameters: 
 *    ·formId: formId added by form user A
 *    ·Other parameters are consistent with those of the added form.
 * Expected results: 1.form configuration information query succeeded.2.provider pulled up successfully.
 *    3.return form object with data.4.onCreateForm is triggered.
 *    5.onAcquire is triggered.6.return form object with data.
 *    7.form added successfully.
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_1500, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_1500" << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  add no catch form start";
    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_1500_1;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1500_1, 1510, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1500_1, 1510));
    std::string strFormId = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1500_1, 1510);
    bool result = !strFormId.empty();
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  result:" << result;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  formId:" << strFormId;
    }
    
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1500_1, 1511));
    std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1500_1, 1511);
    bool result2 = !data2.empty();    
    EXPECT_TRUE(result2);
    if (!result2) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  result:" << result2;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  formData:" << data2;
    }
    GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  add no catch form end";

    std::string bundleName1 = "com.ohos.form.manager.normalb";
    std::string abilityName1 = "FormAbilityB";
    MAP_STR_STR params1;
    Want want1 = SystemTestFormUtil::MakeWant("device", abilityName1, bundleName1, params1);
    SystemTestFormUtil::StartAbility(want1, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  add catched form start";
    std::string eventData2 = strFormId;
     GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  formId:" << eventData2;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1500, 1500, eventData2);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1500, 1500));
    std::string strFormId2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1500, 1500);
    bool result3 = !strFormId2.empty();
    EXPECT_TRUE(result3);
    if (!result3) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  result:" << result3;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  formId:" << strFormId2;
    }
  
    GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  add catched form end";
    // wait delete form
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    std::string data5 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    bool result5 = data5 == "true";
    EXPECT_TRUE(result5);
    if (!result5) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1500,  delete form, result:" << result5;
    }
    
    std::cout << "END FMS_acquireForm_1500" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_1600
 * @tc.name: A single form user (using a single thread) continuously creates 2 normal and 2 temporary forms.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 * Expected results: return form added successfully.
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_1600, Function | MediumTest | Level1)
{
    int normalCount = 0;
    int tempCount = 0;
    for (int iCount = 0; iCount < 2; iCount++) {
        sleep(1);
        FmsAcquireForm1600();
        normalCount++;
        std::cout << "END FMS_acquireForm_1600, normal form end, count:"  << normalCount << std::endl;
        sleep(1);
        FmsAcquireForm1600_1();     
        tempCount++;
        std::cout << "END FMS_acquireForm_1600_1, temp form end, count:"  << tempCount << std::endl;   
    }
}

/**
 * @tc.number: FMS_acquireForm_1800
 * @tc.name: Multiple form users create one normal form and one temporary form respectively.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form

 * Expected results: return form added successfully.
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_1800, Function | MediumTest | Level1)
{
    sleep(1);
    FmsAcquireForm1800();
    sleep(1);
    FmsAcquireForm1800_1();
    sleep(1);
    FmsAcquireForm1800_2();
    sleep(1);
    FmsAcquireForm1800_3();
}

/**
 * @tc.number: FMS_acquireForm_1900
 * @tc.name: Add a temporary form when the formId is set to 0.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.set the following parameters: 
 *    ·formId: 0 
 *    ·bundleName: "com.form.formsystemtestservicea"
 *    ·moduleName: "formmodule001"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:1
 *    ·tempFormFlag:true
 * Expected results: When the formId is set to 0, the create temporary form interface returns success.
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_1900, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_1900" << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_1900;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1900, 1900, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1900, 1900));
    std::string strFormId = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1900, 1900);
    bool result = !strFormId.empty();
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1900,  result:" << result;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1900, normal, formId:" << strFormId;
    }

    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1900, 1901));
    std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1900, 1901);
    bool result2 = !data2.empty();    
    EXPECT_TRUE(result2);
    if (!result2) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1900,  result:" << result2;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1900,  normal, formData:" << data2;
    }

    // wait delete form
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    std::string data3 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    bool result3 = data3 == "true";
    EXPECT_TRUE(result3);
    if (!result3) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1900,  delete form, result:" << result3;
    }

    std::cout << "END FMS_acquireForm_1900" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_2100
 * @tc.name: 创建临时卡片时，卡片ID指定为已创建常态卡片ID.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.卡片使用方成功创建1张常态卡片
 *  3.创建临时卡片时设定参数如下: 
 *    ·formId: 2中已创建的卡片ID 
 *    ·bundleName: "com.form.formsystemtestservicea"
 *    ·moduleName: "formmodule001"
 *    ·formName: "Form_Js001"
 *    ·abilityName: "com.form.formmodule001.FormAbility001"
 *    ·formDimension:1
 *    ·tempFormFlag:true
 * Expected results: 创建临时卡片接口返回失败.(Error reason: 不能指定卡片ID创建临时卡片.)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_2100, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_2100" << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = catchFormId;
    GTEST_LOG_(INFO) << "FMS_acquireForm_2100,  formId:" << eventData;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_2100, 2100, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_2100, 2100));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_2100, 2100);
    bool result = data == "false";
    EXPECT_TRUE(result);
    GTEST_LOG_(INFO) << "FMS_acquireForm_2100,  result:" << result;
    std::cout << "END FMS_acquireForm_2100" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_2200
 * @tc.name: 临时卡片Id设为负数时转常态卡片.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.卡片使用方成功创建1张常态卡片
 *  3.卡片使用方进行临时卡片转常态卡片时设定参数如下: 
 *    ·formId: -1 
 * Expected results: 创建临时卡片接口返回失败.(Error reason: 不能指定卡片ID创建临时卡片.)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_2200, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_2200" << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_2200;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_2200, 2200, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_2200, 2200));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_2200, 2200);
   bool result = data == "false";
    EXPECT_TRUE(result);
    GTEST_LOG_(INFO) << "FMS_acquireForm_2200,  result:" << result;

    std::cout << "END FMS_acquireForm_2200" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_2300
 * @tc.name: 临时卡片Id设为负数时转常态卡片.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.卡片使用方成功创建1张常态卡片
 *  3.卡片使用方进行临时卡片转常态卡片时设定参数如下: 
 *    ·formId: 0 
 * Expected results: 创建临时卡片接口返回失败.(Error reason: 不能指定卡片ID创建临时卡片.)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_2300, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_2300" << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_2300;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_2300, 2300, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_2300, 2300));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_2300, 2300);
    bool result = data == "false";
    EXPECT_TRUE(result);
    GTEST_LOG_(INFO) << "FMS_acquireForm_2300,  result:" << result;

    std::cout << "END FMS_acquireForm_2300" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_2500
 * @tc.name: 用不存在的临时卡片ID转常态卡片.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.卡片使用方成功创建1张常态卡片
 *  3.卡片使用方进行临时卡片转常态卡片时设定参数如下: 
 *    ·formId: 不存在的ID
 * Expected results: 创建临时卡片接口返回失败.(Error reason: 不能指定卡片ID创建临时卡片.)
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_2500, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_2500" << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_2500;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_2500, 2500, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_2500, 2500));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_2500, 2500);
    bool result = data == "false";
    EXPECT_TRUE(result);
    GTEST_LOG_(INFO) << "FMS_acquireForm_2500,  result:" << result;

    std::cout << "END FMS_acquireForm_2500" << std::endl;
}

/**
 * @tc.number: FMS_acquireForm_2600
 * @tc.name: 当常态卡片没有达到卡片创建的最大值(单使用方为256，FMS为512)时，临时卡片转常态卡片.
 * @tc.desc: 
 * Preset conditions: 
 *  1.The Form user has permission to use the form
 *  2.卡片使用方已创建1张临时卡片
 *  3.卡片使用方进行临时卡片转常态卡片时设定参数如下: 
 *    ·formId: 已创建临时卡片的卡片ID
 * Expected results: 临时卡片转常态卡片接口返回成功.
 */
HWTEST_F(FormAcquireFormTest, FMS_acquireForm_2600, Function | MediumTest | Level1)
{
    std::cout << "START FMS_acquireForm_2600" << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_2600_1;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_2600_1, 2610, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_2600_1, 2610));
    std::string strFormId = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_2600_1, 2610);
    bool result = !strFormId.empty();
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_2600,  result:" << result;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_2600,  formId:" << strFormId;
    }

    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_2600_1, 2611));
    std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_2600_1, 2611);
    bool result2 = !data2.empty();    
    EXPECT_TRUE(result2);
    if (!result2) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_2600,  result:" << result2;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_2600,  formData:" << data2;
    }

    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);
    std::string eventData1 = strFormId;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_2600, 2600, eventData1);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_2600, 2600));
    std::string data3 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_2600, 2600);
    bool result3 = data3 == "true";
    EXPECT_TRUE(result3);
    GTEST_LOG_(INFO) << "FMS_acquireForm_2600,  result:" << result3;

    // wait delete form
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    std::string data4 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    bool result4 = data4 == "true";
    EXPECT_TRUE(result4);
    if (!result4) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_2600,  delete form, result:" << result4;
    }

    std::cout << "END FMS_acquireForm_2600" << std::endl;
}

void FormAcquireFormTest::FmsAcquireForm1600()
{
    std::cout << "START FMS_acquireForm_1600, normal form start." << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_1600;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1600, 1600, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1600, 1600));
    std::string strFormId = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1600, 1600);
    bool result = !strFormId.empty();
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1600,  result:" << result;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1600, formId:" << strFormId;
    }

    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1600, 1601));
    std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1600, 1601);
    bool result2 = !data2.empty();    
    EXPECT_TRUE(result2);
    if (!result2) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1600,  result:" << result2;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1600, formData:" << data2;
    }

    // wait delete form
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    std::string data3 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    bool result3 = data3 == "true";
    EXPECT_TRUE(result3);
    if (!result3) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1600,  delete form, result:" << result3;
    }    
}

void FormAcquireFormTest::FmsAcquireForm1600_1()
{
    std::cout << "START FMS_acquireForm_1600_1, temp form start." << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData1 = FORM_EVENT_REQ_ACQUIRE_FORM_1600_1;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1600_1, 1610, eventData1);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1600_1, 1610));
    std::string strFormId1 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1600_1, 1610);
    bool result4 = !strFormId1.empty();
    EXPECT_TRUE(result4);
    if (!result4) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1600_1,  result:" << result4;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1600_1 formId:" << strFormId1;
    }

    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1600_1, 1611));
    std::string data4 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1600_1, 1611);
    bool result5 = !data4.empty();    
    EXPECT_TRUE(result5);
    if (!result5) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1600_1,  result:" << result5;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1600_1,  formData:" << data4;
    }

    // wait delete form
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    std::string data5 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    bool result6 = data5 == "true";
    EXPECT_TRUE(result6);
    if (!result6) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1600_1,  delete form, result:" << result6;
    }    
}
void FormAcquireFormTest::FmsAcquireForm1800()
{
    int normalCount = 0;
    std::cout << "START FMS_acquireForm_1800, normal form start." << std::endl;
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    std::cout << "START FMS_acquireForm_1800, bundleName: "<< bundleName;
    std::cout << "START FMS_acquireForm_1800, abilityName: "<< abilityName;
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_1800;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1800, 1800, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800, 1800));
    std::string strFormId = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800, 1800);
    bool result = !strFormId.empty();
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800,  result:" << result;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800, formId:" << strFormId;
    }

    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800, 1801));
    std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800, 1801);
    bool result2 = !data2.empty();    
    EXPECT_TRUE(result2);
    if (!result2) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800,  result:" << result2;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800, formData:" << data2;
    }

    // wait delete form
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    std::string data3 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    bool result3 = data3 == "true";
    EXPECT_TRUE(result3);
    if (!result3) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800,  delete form, result:" << result3;
    }
    normalCount++;
    std::cout << "END FMS_acquireForm_1800, normal form end, count:"  << normalCount << std::endl;
}
void FormAcquireFormTest::FmsAcquireForm1800_1()
{
    int tempCount = 0;
    std::cout << "START FMS_acquireForm_1800_1, temp form start." << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityA";
    std::cout << "START FMS_acquireForm_1800_1, bundleName: "<< bundleName;
    std::cout << "START FMS_acquireForm_1800_1, abilityName: "<< abilityName;
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData1 = FORM_EVENT_REQ_ACQUIRE_FORM_1800_1;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1800_1, 1810, eventData1);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_1, 1810));
    std::string strFormId1 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_1, 1810);
    bool result4 = !strFormId1.empty();
    EXPECT_TRUE(result4);
    if (!result4) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_1,  result:" << result4;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_1 formId:" << strFormId1;
    }

    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_1, 1811));
    std::string data4 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_1, 1811);
    bool result5 = !data4.empty();    
    EXPECT_TRUE(result5);
    if (!result5) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_1,  result:" << result5;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_1,  formData:" << data4;
    }

    // wait delete form
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    std::string data5 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    bool result6 = data5 == "true";
    EXPECT_TRUE(result6);
    if (!result6) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_1,  delete form, result:" << result6;
    }
    tempCount++;
    std::cout << "END FMS_acquireForm_1800_1, temp form end, count:"  << tempCount << std::endl;
}
void FormAcquireFormTest::FmsAcquireForm1800_2()
{
    int normalCount = 0;
    std::cout << "START FMS_acquireForm_1800_2, normal form start." << std::endl;
    std::string bundleName = "com.ohos.form.manager.normalb";
    std::string abilityName = "FormAbilityB";
    std::cout << "START FMS_acquireForm_1800_2, bundleName: "<< bundleName;
    std::cout << "START FMS_acquireForm_1800_2, abilityName: "<< abilityName;
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_ACQUIRE_FORM_1800_2;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1800_2, 1820, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_2, 1820));
    std::string strFormId = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_2, 1820);
    bool result = !strFormId.empty();
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_2,  result:" << result;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_2, formId:" << strFormId;
    }

    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_2, 1821));
    std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_2, 1821);
    bool result2 = !data2.empty();    
    EXPECT_TRUE(result2);
    if (!result2) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_2,  result:" << result2;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_2, formData:" << data2;
    }

    // wait delete form
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    std::string data3 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    bool result3 = data3 == "true";
    EXPECT_TRUE(result3);
    if (!result3) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_2,  delete form, result:" << result3;
    }
    normalCount++;
    std::cout << "END FMS_acquireForm_1800_2, normal form end, count:"  << normalCount << std::endl;
}
void FormAcquireFormTest::FmsAcquireForm1800_3()
{
    int tempCount = 0;
    std::cout << "START FMS_acquireForm_1800_3, temp form start." << std::endl;

    std::string bundleName = "com.ohos.form.manager.normalb";
    std::string abilityName = "FormAbilityB";
    std::cout << "START FMS_acquireForm_1800_3, bundleName: "<< bundleName;
    std::cout << "START FMS_acquireForm_1800_3, abilityName: "<< abilityName;
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData1 = FORM_EVENT_REQ_ACQUIRE_FORM_1800_3;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ACQUIRE_FORM_1800_3, 1830, eventData1);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_3, 1830));
    std::string strFormId1 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_3, 1830);
    bool result4 = !strFormId1.empty();
    EXPECT_TRUE(result4);
    if (!result4) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_3,  result:" << result4;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_3 formId:" << strFormId1;
    }

    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_3, 1831));
    std::string data4 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ACQUIRE_FORM_1800_3, 1831);
    bool result5 = !data4.empty();    
    EXPECT_TRUE(result5);
    if (!result5) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_3,  result:" << result5;
    } else {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_3,  formData:" << data4;
    }

    // wait delete form
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999));
    std::string data5 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_COMMON, 999);
    bool result6 = data5 == "true";
    EXPECT_TRUE(result6);
    if (!result6) {
        GTEST_LOG_(INFO) << "FMS_acquireForm_1800_3,  delete form, result:" << result6;
    }
    tempCount++;
    std::cout << "END FMS_acquireForm_1800_3, temp form end, count:"  << tempCount << std::endl;
}
}  // namespace AppExecFwk
}  // namespace OHOS