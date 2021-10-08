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
    "com.ohos.form.manager.notsystemapp",
    "com.ohos.form.manager.nopermission",
    "com.ohos.form.manager.normal",
    "com.ohos.form.manager.commona"
};
std::vector<std::string> hapNameList = {
    "fmsSystemTestHostNotSys-signed",
    "fmsSystemTestHostNoPerm-signed",
    "fmsSystemTestHostNormal-signed",
    "fmsSystemTestHostCommonA-signed"
};
}  // namespace

namespace OHOS {
namespace AppExecFwk {
class FormDeleteFormTest : public testing::Test {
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
};

std::vector<std::string> FormDeleteFormTest::eventList = {
    FORM_EVENT_ABILITY_ONACTIVED,
    FORM_EVENT_RECV_DELETE_FORM_0100,
    FORM_EVENT_RECV_DELETE_FORM_0200,
    FORM_EVENT_RECV_DELETE_FORM_0300,
    FORM_EVENT_RECV_DELETE_FORM_0400,
    FORM_EVENT_RECV_DELETE_FORM_0500,
    FORM_EVENT_RECV_DELETE_FORM_0600,
    FORM_EVENT_RECV_DELETE_FORM_0700,
    FORM_EVENT_RECV_DELETE_FORM_0800,
    FORM_EVENT_RECV_DELETE_FORM_0900,
    FORM_EVENT_RECV_DELETE_FORM_1000,
    FORM_EVENT_RECV_DELETE_FORM_1100,
    FORM_EVENT_RECV_DELETE_FORM_1200,
    FORM_EVENT_RECV_DELETE_FORM_1400,
    FORM_EVENT_RECV_DELETE_FORM_1500,
    FORM_EVENT_RECV_DELETE_FORM_1600,
    FORM_EVENT_RECV_DELETE_FORM_1700,
    FORM_EVENT_RECV_ONE_NORMAL_FORM,
};

static std::string form_id = "";
FormEvent FormDeleteFormTest::event = FormEvent();
// FormEvent FormDeleteFormTest::formEvent = FormEvent();
sptr<AAFwk::IAbilityManager> FormDeleteFormTest::abilityMs = nullptr;
std::shared_ptr<FormDeleteFormTest::FormEventSubscriber> FormDeleteFormTest::subscriber_ = nullptr;
void FormDeleteFormTest::FormEventSubscriber::OnReceiveEvent(const CommonEventData &data)
{
    GTEST_LOG_(INFO) << "OnReceiveEvent: event=" << data.GetWant().GetAction();
    GTEST_LOG_(INFO) << "OnReceiveEvent: data=" << data.GetData();
    GTEST_LOG_(INFO) << "OnReceiveEvent: code=" << data.GetCode();
    if (data.GetCode() == 110) {
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ONE_NORMAL_FORM, 110, data.GetData());
    }
    SystemTestFormUtil::Completed(event, data.GetWant().GetAction(), data.GetCode(), data.GetData());
}

void FormDeleteFormTest::SetUpTestCase()
{
    std::cout << "START Install============" << std::endl;
    SystemTestFormUtil::InstallHaps(hapNameList);
    if (!SubscribeEvent()) {
        GTEST_LOG_(INFO) << "SubscribeEvent error";
    }
}

void FormDeleteFormTest::TearDownTestCase()
{
    std::cout << "START Uninstall============" << std::endl;
    SystemTestFormUtil::UninstallBundle(bundleNameList);
    CommonEventManager::UnSubscribeCommonEvent(subscriber_);
}

void FormDeleteFormTest::SetUp()
{
}

void FormDeleteFormTest::TearDown()
{
    SystemTestFormUtil::CleanMsg(event);
    // SystemTestFormUtil::CleanMsg(formEvent);
}
bool FormDeleteFormTest::SubscribeEvent()
{
    std::vector<std::string> eventList = {
        FORM_EVENT_ABILITY_ONACTIVED,
        FORM_EVENT_RECV_DELETE_FORM_0100,
        FORM_EVENT_RECV_DELETE_FORM_0200,
        FORM_EVENT_RECV_DELETE_FORM_0300,
        FORM_EVENT_RECV_DELETE_FORM_0400,
        FORM_EVENT_RECV_DELETE_FORM_0500,
        FORM_EVENT_RECV_DELETE_FORM_0600,
        FORM_EVENT_RECV_DELETE_FORM_0700,
        FORM_EVENT_RECV_DELETE_FORM_0800,
        FORM_EVENT_RECV_DELETE_FORM_0900,
        FORM_EVENT_RECV_DELETE_FORM_1000,
        FORM_EVENT_RECV_DELETE_FORM_1100,
        FORM_EVENT_RECV_DELETE_FORM_1200,
        FORM_EVENT_RECV_DELETE_FORM_1400,
        FORM_EVENT_RECV_DELETE_FORM_1500,
        FORM_EVENT_RECV_DELETE_FORM_1600,
        FORM_EVENT_RECV_DELETE_FORM_1700,
        FORM_EVENT_RECV_ONE_NORMAL_FORM,
    };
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
 * @tc.number: FMS_deleteForm_0100
 * @tc.name: 卡片使用方不是系统应用
 * @tc.desc: 
 * 预置条件: 
 *  1.卡片使用方不是系统应用
 *  2.设置下面删除卡片参数：
 *    ·formId：1
 * 测试步骤:
 *  1.调用删除卡片接口。
 *  2.验证删除卡片接口返回结果。
 * 预期结果: 删除卡片接口返回失败。（错误原因：卡片使用方不是系统应用。）
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_0100, Function | MediumTest | Level0)
{
    std::cout << "============START FMS_deleteForm_0100" << std::endl;

    std::string bundleName = "com.ohos.form.manager.notsystemapp";
    std::string abilityName = "FormAbilityNotSys";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_DELETE_FORM_0100;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_0100, 100, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_0100, 100));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_0100, 100);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_deleteForm_0100,  result:" << result;
    }

    std::cout << "============END FMS_deleteForm_0100" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_0200
 * @tc.name: 卡片使用方没有卡片使用权限
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方没有卡片使用权限
 *  2.设置下面删除卡片参数：
 *    ·formId：1
 * 测试步骤:
 *  1.调用删除卡片接口。
 *  2.验证删除卡片接口返回结果。
 * 预期结果: 删除卡片接口返回失败。（错误原因：卡片使用方没有卡片权限。）
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_0200, Function | MediumTest | Level0)
{
    std::cout << "============START FMS_deleteForm_0200" << std::endl;

    std::string bundleName = "com.ohos.form.manager.nopermission";
    std::string abilityName = "FormAbilityNoPerm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_DELETE_FORM_0200;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_0200, 200, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_0200, 200));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_0200, 200);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_deleteForm_0200,  result:" << result;
    }

    std::cout << "============END FMS_deleteForm_0200" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_0300
 * @tc.name: 卡片ID错误（formId < 0）
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.存在使用方已经创建的卡片
 *  2.设置下面删除卡片参数：
 *    ·formId：-1
 * 测试步骤:
 *  1.调用删除卡片接口。
 *  2.验证删除卡片接口返回结果。
 * 预期结果: 删除卡片接口返回失败。（错误原因：卡片ID错误）
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_0300, Function | MediumTest | Level0)
{
    std::cout << "============START FMS_deleteForm_0300" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityDeleteForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_DELETE_FORM_0300;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_0300, 300, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_0300, 300));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_0300, 300);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_deleteForm_0300,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);
    std::cout << "============END FMS_deleteForm_0300" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_0400
 * @tc.name: 卡片ID错误（formId = 0）
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.存在使用方已经创建的卡片
 *  2.设置下面删除卡片参数：
 *    ·formId：0
 * 测试步骤:
 *  1.调用删除卡片接口。
 *  2.验证删除卡片接口返回结果。
 * 预期结果: 删除卡片接口返回失败。（错误原因：卡片ID错误）
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_0400, Function | MediumTest | Level0)
{
    std::cout << "============START FMS_deleteForm_0400" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityDeleteForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_DELETE_FORM_0400;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_0400, 400, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_0400, 400));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_0400, 400);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_deleteForm_0400,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);
    std::cout << "============END FMS_deleteForm_0400" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_0500
 * @tc.name: 卡片ID错误（formId非所属）
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方A，B有卡片使用权限
 *  2.卡片使用方A创建1张常态卡片
 *  3.设置下面删除卡片参数：
 *  ·formId：2创建卡片ID
 * 测试步骤:
 *  1.卡片使用方B调用删除卡片接口。
 *  2.验证删除卡片接口返回结果。
 * 预期结果: 删除卡片接口返回失败。（错误原因：卡片ID错误）
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_0500, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_deleteForm_0500" << std::endl;

    std::string bundleName = "com.ohos.form.manager.commona";
    std::string abilityName = "FormAbilityCommonA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = "false"; //normal form
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ONE_NORMAL_FORM, 100, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ONE_NORMAL_FORM, 100));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ONE_NORMAL_FORM, 100);
    
    GTEST_LOG_(INFO) << "FMS_deleteForm_0500,  data:[" << data << "]" << std::endl;
    bool result1 = data != "";
    EXPECT_TRUE(result1);

    if (data != "") {
        std::string bundleName2 = "com.ohos.form.manager.normal";
        std::string abilityName2 = "FormAbilityDeleteForm";
        MAP_STR_STR params2;
        Want want2 = SystemTestFormUtil::MakeWant("device", abilityName2, bundleName2, params2);
        SystemTestFormUtil::StartAbility(want2, abilityMs);
        EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

        std::string eventData2 = data;
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_0500, 500, eventData2);
        EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_0500, 500));
        std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_0500, 500);
        bool result2 = data2 == "false";
        EXPECT_TRUE(result2);
        if (!result2) {
            GTEST_LOG_(INFO) << "FMS_deleteForm_0500,  result2:" << result2;
        }
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_deleteForm_0500" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_0600
 * @tc.name: 删除常态卡片且删除后卡片引用不为0 
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.卡片使用方A创建常态卡片
 *  3.卡片使用方B用A的卡片ID创建常态卡片。
 *  4.设置下面删除卡片参数：
 *  ·formId：已创建的卡片ID
 * 测试步骤:
 *  1.卡片使用方A调用删除卡片接口。
 *  2.·验证卡片宿主对象是否被删除。
 *  3.验证卡片缓存数据是否被删除。
 *  4.验证卡片持久化数据是否被删除。
 *  5.验证卡片提供方是否收到卡片删除通知。
 *  6.验证删除卡片接口返回结果。
 * 预期结果:
 *  1.卡片宿主对象被删除。
 *  2.卡片缓存数据不被删除。
 *  3.卡片持久化数据不被删除。
 *  4.卡片提供方不能收到卡片删除通知。
 *  5.删除卡片接口返回成功。
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_0600, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_deleteForm_0600" << std::endl;

    std::string bundleName = "com.ohos.form.manager.commona";
    std::string abilityName = "FormAbilityCommonA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = "false"; //normal form
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ONE_NORMAL_FORM, 100, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ONE_NORMAL_FORM, 100));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ONE_NORMAL_FORM, 100);
    
    GTEST_LOG_(INFO) << "FMS_deleteForm_0600,  data:[" << data << "]" << std::endl;
    if (data != "") {
        std::string bundleName2 = "com.ohos.form.manager.normal";
        std::string abilityName2 = "FormAbilityDeleteForm";
        MAP_STR_STR params2;
        Want want2 = SystemTestFormUtil::MakeWant("device", abilityName2, bundleName2, params2);
        SystemTestFormUtil::StartAbility(want2, abilityMs);
        EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

        std::string eventData2 = data;
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_0600, 600, eventData2);
        EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_0600, 600));
        std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_0600, 600);
        bool result = data2 == "true";
        EXPECT_TRUE(result);
        if (!result) {
            GTEST_LOG_(INFO) << "FMS_deleteForm_0600,  result:" << result;
        }
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_deleteForm_0600" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_0700
 * @tc.name: 删除常态卡片且删除后卡片引用为0，删除卡片后FMS中还有已创建的常态卡片。
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.卡片使用方A，B分别创建1张常态卡片
 *  3.设置下面删除卡片参数：
 *  ·formId：卡片使用方A已创建卡片ID
 * 测试步骤:
 *  1.卡片使用方A调用删除卡片接口。
 *  2.验证卡片定时服务是否被停止。
 *  3.验证卡片缓存数据是否被删除。
 *  4.验证卡片持久化数据是否被删除。
 *  5.验证卡片提供方能够收到卡片删除通知。
 *  6.验证删除卡片接口返回成功。
 * 预期结果:
 *  1.卡片定时服务被停止。
 *  2.卡片缓存数据被删除。
 *  3.卡片持久化数据被删除。
 *  4.卡片提供方能够收到卡片删除通知。
 *  5.删除卡片接口返回成功。
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_0700, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_deleteForm_0700" << std::endl;
    std::string bundleName = "com.ohos.form.manager.commona";
    std::string abilityName = "FormAbilityCommonA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = "false"; //normal form
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ONE_NORMAL_FORM, 100, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ONE_NORMAL_FORM, 100));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ONE_NORMAL_FORM, 100);
    
    GTEST_LOG_(INFO) << "FMS_deleteForm_0700,  data:[" << data << "]" << std::endl;
    if (data != "") {
        std::string bundleName2 = "com.ohos.form.manager.normal";
        std::string abilityName2 = "FormAbilityDeleteForm";
        MAP_STR_STR params2;
        Want want2 = SystemTestFormUtil::MakeWant("device", abilityName2, bundleName2, params2);
        SystemTestFormUtil::StartAbility(want2, abilityMs);
        EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

        std::string eventData2 = data;
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_0700, 700, eventData2);
        EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_0700, 700));
        std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_0700, 700);
        bool result = data2 == "true";
        EXPECT_TRUE(result);
        if (!result) {
            GTEST_LOG_(INFO) << "FMS_deleteForm_0700,  result:" << result;
        }
    }
    SystemTestFormUtil::CleanMsg(event);
   
    std::cout << "============END FMS_deleteForm_0700" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_0800
 * @tc.name: 删除常态卡片且删除卡片后FMS中没有已创建的常态卡片。
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.卡片使用方创建1张常态卡片
 *  3.设置下面删除卡片参数：
 *  ·formId：已创建卡片ID
 * 测试步骤:
 *  1.卡片使用方调用删除卡片接口。
 *  2.验证卡片定时服务是否被停止。
 *  3.验证定时器是否被销毁。
 *  4.验证卡片缓存数据是否被删除。
 *  5.验证卡片持久化数据是否被删除。
 *  6.验证卡片提供方能够收到卡片删除通知。
 *  7.验证删除卡片接口返回成功。
 * 预期结果:
 *  1.卡片定时服务被停止。
 *  2.定时器被销毁。
 *  3.卡片缓存数据被删除。
 *  4.卡片持久化数据被删除。
 *  5.卡片提供方能够收到卡片删除通知。
 *  6.删除卡片接口返回成功。
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_0800, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_deleteForm_0800" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityDeleteForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_DELETE_FORM_0800;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_0800, 800, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_0800, 800));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_0800, 800);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_deleteForm_0800,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);
    
    std::cout << "============END FMS_deleteForm_0800" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_0900
 * @tc.name: 卡片ID错误（formId不存在）
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方A有卡片使用权限
 *  2.卡片使用方A创建1张常态卡片
 *  3.卡片使用方A删除已创建卡片
 *  4.设置下面删除卡片参数：
 * 测试步骤:
 *  1.卡片使用方A调用删除卡片接口。
 *  2.验证删除卡片接口返回结果。
 * 预期结果: 删除卡片接口返回失败。（错误原因：卡片ID不存在）
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_0900, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_deleteForm_0900" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityDeleteForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_DELETE_FORM_0900;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_0900, 900, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_0900, 900));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_0900, 900);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_deleteForm_0900,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_deleteForm_0900" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_1000
 * @tc.name: 释放卡片后能够进行删除卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方A有卡片使用权限
 *  2.卡片使用方A创建1张常态卡片
 *  3.卡片使用方A释放已创建卡片
 *  4.设置下面删除卡片参数：
 *  ·formId：3释放的卡片ID
 * 测试步骤:
 *  1.卡片使用方A调用删除卡片接口。
 *  2.验证删除卡片接口返回结果。
 * 预期结果: 删除卡片接口返回成功。
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_1000, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_deleteForm_1000" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityDeleteForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_DELETE_FORM_1000;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_1000, 1000, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_1000, 1000));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_1000, 1000);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_deleteForm_1000,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_deleteForm_1000" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_1100
 * @tc.name: 删除临时卡片时，卡片缓存数据被删除。
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.卡片使用方A，B分别创建1张临时卡片
 *  3.设置下面删除卡片参数：
 *  ·formId：卡片使用方A已创建卡片ID
 * 测试步骤:
 *  1.卡片使用方A调用删除卡片接口。
 *  2.验证卡片缓存数据是否被删除。
 *  3.验证卡片提供方是否收到卡片删除通知。
 *  4.验证删除卡片接口返回成功。
 * 预期结果:
 *  1.使用方A卡片缓存数据被删除，使用方B未被删除。
 *  2.卡片提供方能够收到卡片删除通知。
 *  3.删除卡片接口返回成功。
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_1100, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_deleteForm_1100" << std::endl;

    std::string bundleName = "com.ohos.form.manager.commona";
    std::string abilityName = "FormAbilityCommonA";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = "true"; //temp form
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ONE_NORMAL_FORM, 100, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_ONE_NORMAL_FORM, 100));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_ONE_NORMAL_FORM, 100);
    
    GTEST_LOG_(INFO) << "FMS_deleteForm_1100,  data:[" << data << "]" << std::endl;
    if (data != "") {
        std::string bundleName2 = "com.ohos.form.manager.normal";
        std::string abilityName2 = "FormAbilityDeleteForm";
        MAP_STR_STR params2;
        Want want2 = SystemTestFormUtil::MakeWant("device", abilityName2, bundleName2, params2);
        SystemTestFormUtil::StartAbility(want2, abilityMs);
        EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

        std::string eventData2 = data;
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_DELETE_FORM_1100, 1100, eventData2);
        EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_DELETE_FORM_1100, 1100));
        std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_DELETE_FORM_1100, 1100);
        bool result = data2 == "true";
        EXPECT_TRUE(result);
        if (!result) {
            GTEST_LOG_(INFO) << "FMS_deleteForm_1100,  result:" << result;
        }
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_deleteForm_1100" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_1200
 * @tc.name: 单使用方（使用单线程）连续删除多个常态和临时卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.存在单使用方已创建的常态卡片和临时卡片各5张
 * 测试步骤:
 *  1.单使用方（利用单线程）连续10次删除卡片接口，删除全部10张卡片。
 *  2.验证全部删除卡片接口返回结果。
 * 预期结果: 删除卡片接口返回成功。
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_1200, Function | MediumTest | Level2)
{
    std::cout << "============START FMS_deleteForm_1200" << std::endl;
    std::cout << "============END FMS_deleteForm_1200" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_1400
 * @tc.name: 多使用方分别删除常态和临时卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.存在使用方A，B分别创建不同种类的常态卡片和临时卡片各5张。
 * 测试步骤:
 *  1.使用方A，B分别连续删除各自卡片。
 *  2.验证全部删除卡片接口返回结果。
 * 预期结果: 删除卡片接口返回成功。
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_1400, Function | MediumTest | Level2)
{
    std::cout << "============START FMS_deleteForm_1400" << std::endl;
    std::cout << "============END FMS_deleteForm_1400" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_1500
 * @tc.name: 临时卡片达到256张后可以进行删除卡片及创建卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.FMS中已创建256张临时卡片
 * 测试步骤:
 *  1.卡片使用方调用删除卡片接口，删除1张已创建的临时卡片。
 *  2.验证删除卡片接口返回结果。
 *  3.卡片使用方调用创建卡片接口，创建1张临时卡片。
 *  4.验证创建卡片接口返回结果。
 * 预期结果:
 *  1.删除卡片接口返回成功。
 *  2.创建卡片接口返回成功。
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_1500, Function | MediumTest | Level2)
{
    std::cout << "============START FMS_deleteForm_1500" << std::endl;
    std::cout << "============END FMS_deleteForm_1500" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_1600
 * @tc.name: 单使用方常态卡片达到256张后可以进行删除卡片及创建卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.单使用方已创建256张常态卡片
 * 测试步骤:
 *  1.卡片使用方调用删除卡片接口，删除1张已创建常态卡片。
 *  2.验证删除卡片接口返回结果。
 *  3.卡片使用方调用创建卡片接口，创建1张常态卡片。
 *  4.验证创建卡片接口返回结果。
 * 预期结果:
 *  1.删除卡片接口返回成功。
 *  2.创建卡片接口返回成功。
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_1600, Function | MediumTest | Level2)
{
    std::cout << "============START FMS_deleteForm_1600" << std::endl;
    std::cout << "============END FMS_deleteForm_1600" << std::endl;
}

/**
 * @tc.number: FMS_deleteForm_1700
 * @tc.name: 多使用方常态卡片达到512张后可以进行删除卡片及创建卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.多使用方常态卡片达到512张（卡片使用方A已创建200张。卡片使用方B已创建200张，卡片使用方C已创建112张）
 * 测试步骤:
 *  1.卡片使用方C调用删除卡片接口，删除1张已创建常态卡片。
 *  2.验证删除卡片接口返回结果。
 *  3.卡片使用方C调用创建卡片接口，创建1张常态卡片。
 *  4.验证创建卡片接口返回结果。
 * 预期结果:
 *  1.删除卡片接口返回成功。
 *  2.创建卡片接口返回成功。
 */
HWTEST_F(FormDeleteFormTest, FMS_deleteForm_1700, Function | MediumTest | Level2)
{
    std::cout << "============START FMS_deleteForm_1700" << std::endl;
    std::cout << "============END FMS_deleteForm_1700" << std::endl;
}

}  // namespace AppExecFwk
}  // namespace OHOS