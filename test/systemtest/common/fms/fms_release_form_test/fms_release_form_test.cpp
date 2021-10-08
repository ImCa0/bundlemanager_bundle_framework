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
class FormReleaseFormTest : public testing::Test {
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

std::vector<std::string> FormReleaseFormTest::eventList = {
    FORM_EVENT_ABILITY_ONACTIVED,
    FORM_EVENT_RECV_RELEASE_FORM_0100,
    FORM_EVENT_RECV_RELEASE_FORM_0200,
    FORM_EVENT_RECV_RELEASE_FORM_0300,
    FORM_EVENT_RECV_RELEASE_FORM_0400,
    FORM_EVENT_RECV_RELEASE_FORM_0500,
    FORM_EVENT_RECV_RELEASE_FORM_0600,
    FORM_EVENT_RECV_RELEASE_FORM_0700,
    FORM_EVENT_RECV_RELEASE_FORM_0800,
    FORM_EVENT_RECV_RELEASE_FORM_0900,
    FORM_EVENT_RECV_RELEASE_FORM_1000,
    FORM_EVENT_RECV_RELEASE_FORM_1100,
    FORM_EVENT_RECV_RELEASE_FORM_1200,
    FORM_EVENT_RECV_RELEASE_FORM_1300,
    FORM_EVENT_RECV_RELEASE_FORM_1400,
    FORM_EVENT_RECV_ONE_NORMAL_FORM,
};

static std::string form_id = "";
FormEvent FormReleaseFormTest::event = FormEvent();
// FormEvent FormReleaseFormTest::formEvent = FormEvent();
sptr<AAFwk::IAbilityManager> FormReleaseFormTest::abilityMs = nullptr;
std::shared_ptr<FormReleaseFormTest::FormEventSubscriber> FormReleaseFormTest::subscriber_ = nullptr;
void FormReleaseFormTest::FormEventSubscriber::OnReceiveEvent(const CommonEventData &data)
{
    GTEST_LOG_(INFO) << "OnReceiveEvent: event=" << data.GetWant().GetAction();
    GTEST_LOG_(INFO) << "OnReceiveEvent: data=" << data.GetData();
    GTEST_LOG_(INFO) << "OnReceiveEvent: code=" << data.GetCode();

    if (data.GetCode() == 110) {
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_ONE_NORMAL_FORM, 110, data.GetData());
    }
    SystemTestFormUtil::Completed(event, data.GetWant().GetAction(), data.GetCode(), data.GetData());
}

void FormReleaseFormTest::SetUpTestCase()
{
    std::cout << "START Install============" << std::endl;
    SystemTestFormUtil::InstallHaps(hapNameList);
    if (!SubscribeEvent()) {
        GTEST_LOG_(INFO) << "SubscribeEvent error";
    }
}

void FormReleaseFormTest::TearDownTestCase()
{
    std::cout << "START Uninstall============" << std::endl;
    SystemTestFormUtil::UninstallBundle(bundleNameList);
    CommonEventManager::UnSubscribeCommonEvent(subscriber_);
}

void FormReleaseFormTest::SetUp()
{
}

void FormReleaseFormTest::TearDown()
{
    SystemTestFormUtil::CleanMsg(event);
    // SystemTestFormUtil::CleanMsg(formEvent);
}
bool FormReleaseFormTest::SubscribeEvent()
{
    std::vector<std::string> eventList = {
        FORM_EVENT_ABILITY_ONACTIVED,
        FORM_EVENT_RECV_RELEASE_FORM_0100,
        FORM_EVENT_RECV_RELEASE_FORM_0200,
        FORM_EVENT_RECV_RELEASE_FORM_0300,
        FORM_EVENT_RECV_RELEASE_FORM_0400,
        FORM_EVENT_RECV_RELEASE_FORM_0500,
        FORM_EVENT_RECV_RELEASE_FORM_0600,
        FORM_EVENT_RECV_RELEASE_FORM_0700,
        FORM_EVENT_RECV_RELEASE_FORM_0800,
        FORM_EVENT_RECV_RELEASE_FORM_0900,
        FORM_EVENT_RECV_RELEASE_FORM_1000,
        FORM_EVENT_RECV_RELEASE_FORM_1100,
        FORM_EVENT_RECV_RELEASE_FORM_1200,
        FORM_EVENT_RECV_RELEASE_FORM_1300,
        FORM_EVENT_RECV_RELEASE_FORM_1400,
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
 * @tc.number: FMS_releaseForm_0100
 * @tc.name: 卡片使用方不是系统应用时调用释放卡片接口
 * @tc.desc: 
 * 预置条件: 
 * 1.卡片使用方不是系统应用
 * 2.设置下面释放卡片参数：
 * ·formId：1
 * ·isReleaseCache：true
 * 测试步骤:
 *  1.调用释放卡片接口。
 *  2.验证释放卡片返回结果。
 * 预期结果: 释放卡片接口返回失败。（错误原因：卡片使用方不是系统应用。）
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_0100, Function | MediumTest | Level0)
{
    std::cout << "============START FMS_releaseForm_0100" << std::endl;

    std::string bundleName = "com.ohos.form.manager.notsystemapp";
    std::string abilityName = "FormAbilityNotSys";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_RELEASE_FORM_0100;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_0100, 100, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_0100, 100));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_0100, 100);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_releaseForm_0100,  result:" << result;
    }

    std::cout << "============END FMS_releaseForm_0100" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_0200
 * @tc.name: 卡片使用方没有卡片使用权限时调用释放卡片接口
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方没有卡片使用权限
 *  2.存在已创建的卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：已创建的卡片ID
 *  ·isReleaseCache：true
 * 测试步骤:
 *  1.调用释放卡片接口。
 *  2.验证释放卡片返回结果。
 * 预期结果: 释放卡片接口返回失败。（错误原因：卡片使用方没有卡片权限。）
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_0200, Function | MediumTest | Level0)
{
    std::cout << "============START FMS_releaseForm_0200" << std::endl;

    std::string bundleName = "com.ohos.form.manager.nopermission";
    std::string abilityName = "FormAbilityNoPerm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_RELEASE_FORM_0200;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_0200, 200, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_0200, 200));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_0200, 200);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_releaseForm_0200,  result:" << result;
    }

    std::cout << "============END FMS_releaseForm_0200" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_0300
 * @tc.name: 释放卡片接口中，卡片ID错误（formId < 0）
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.存在已经创建的卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：-1
 *  ·isReleaseCache：true
 * 测试步骤:
 *  1.调用释放卡片接口。
 *  2.验证释放卡片返回结果。
 * 预期结果: 释放卡片接口返回失败。（错误原因：卡片ID错误）
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_0300, Function | MediumTest | Level0)
{
    std::cout << "============START FMS_releaseForm_0300" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityReleaseForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_RELEASE_FORM_0300;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_0300, 300, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_0300, 300));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_0300, 300);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_releaseForm_0300,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);
    std::cout << "============END FMS_releaseForm_0300" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_0400
 * @tc.name: 释放卡片接口中，卡片ID错误（formId = 0）
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.存在已经创建的卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：0
 *  ·isReleaseCache：true
 * 测试步骤:
 *  1.调用释放卡片接口。
 *  2.验证释放卡片返回结果。
 * 预期结果: 释放卡片接口返回失败。（错误原因：卡片ID错误）
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_0400, Function | MediumTest | Level0)
{
    std::cout << "============START FMS_releaseForm_0400" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityReleaseForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_RELEASE_FORM_0400;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_0400, 400, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_0400, 400));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_0400, 400);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_releaseForm_0400,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);
    std::cout << "============END FMS_releaseForm_0400" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_0500
 * @tc.name: 释放卡片接口中，卡片ID错误（formId非所属）
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方A，B有卡片使用权限
 *  2.卡片使用方A创建1张卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：2创建的卡片ID
 *  ·isReleaseCache：true
 * 测试步骤:
 *  1.卡片使用方B调用释放卡片接口。
 *  2.验证释放卡片返回结果。
 * 预期结果: 释放卡片接口返回失败。。（错误原因：卡片ID错误）
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_0500, Function | MediumTest | Level0)
{
    std::cout << "============START FMS_releaseForm_0500" << std::endl;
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
    
    GTEST_LOG_(INFO) << "FMS_releaseForm_0500,  data:[" << data << "]" << std::endl;
    if (data != "") {
        std::string bundleName2 = "com.ohos.form.manager.normal";
        std::string abilityName2 = "FormAbilityReleaseForm";
        MAP_STR_STR params2;
        Want want2 = SystemTestFormUtil::MakeWant("device", abilityName2, bundleName2, params2);
        SystemTestFormUtil::StartAbility(want2, abilityMs);
        EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

        std::string eventData2 = data;
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_0500, 500, eventData2);
        EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_0500, 500));
        std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_0500, 500);
        bool result = data2 == "false";
        EXPECT_TRUE(result);
        if (!result) {
            GTEST_LOG_(INFO) << "FMS_releaseForm_0500,  result:" << result;
        }
    }
    SystemTestFormUtil::CleanMsg(event);
    std::cout << "============END FMS_releaseForm_0500" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_0600
 * @tc.name: 释放卡片接口中，卡片ID错误（formId不存在）
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.卡片使用方创建1张卡片
 *  3.卡片使用方删除已创建卡片
 *  4.设置下面释放卡片参数：
 *  ·formId：3删除的卡片ID
 *  ·isReleaseCache：true
 * 测试步骤:
 *  1.调用释放卡片接口。
 *  2.验证释放卡片返回结果。
 * 预期结果:
 *  1.释放卡片接口返回失败。（错误原因：卡片ID不存在）
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_0600, Function | MediumTest | Level0)
{
    std::cout << "============START FMS_releaseForm_0600" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityReleaseForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_RELEASE_FORM_0600;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_0600, 600, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_0600, 600));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_0600, 600);
    bool result = data == "false";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_releaseForm_0600,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_releaseForm_0600" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_0700
 * @tc.name: 释放卡片接口（删除卡片缓存标识为false）释放卡片后卡片引用不为0
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.卡片使用方A，B分别创建1张相同卡片ID的卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：已创建所属的卡片ID
 *  ·isReleaseCache：false
 * 测试步骤:
 *  1.卡片使用方A调用释放卡片接口。
 *  2.验证卡片宿主对象是否被删除。
 *  3.验证缓存信息是否被删除。
 *  4.验证卡片持久化数据是否被删除。
 *  5.验证释放卡片接口返回结果。
 * 预期结果:
 *  1.卡片宿主对象被删除。
 *  2.缓存信息没有被删除。
 *  3.卡片持久化数据没有被删除。
 *  4.释放卡片接口返回成功。
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_0700, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_releaseForm_0700" << std::endl;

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
    
    GTEST_LOG_(INFO) << "FMS_releaseForm_0700,  data:[" << data << "]" << std::endl;
    if (data != "") {
        std::string bundleName2 = "com.ohos.form.manager.normal";
        std::string abilityName2 = "FormAbilityReleaseForm";
        MAP_STR_STR params2;
        Want want2 = SystemTestFormUtil::MakeWant("device", abilityName2, bundleName2, params2);
        SystemTestFormUtil::StartAbility(want2, abilityMs);
        EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

        std::string eventData2 = data;
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_0700, 700, eventData2);
        EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_0700, 700));
        std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_0700, 700);
        bool result = data2 == "true";
        EXPECT_TRUE(result);
        if (!result) {
            GTEST_LOG_(INFO) << "FMS_releaseForm_0700,  result:" << result;
        }
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_releaseForm_0700" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_0800
 * @tc.name: 释放卡片接口（删除卡片缓存标识为false）释放卡片后卡片引用为0且FMS中还有其他常态卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方A，B有卡片使用权限
 *  2.卡片使用方A，B各创建1张卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：卡片使用方A已创建的卡片ID
 *  ·isReleaseCache：false
 * 测试步骤:
 *  1.卡片使用方A调用释放卡片接口。
 *  2.验证卡片定时任务是否被停止。。
 *  3.验证缓存信息是否被删除。
 *  4.验证卡片持久化数据是否被删除。
 *  5.验证释放卡片接口返回结果。
 * 预期结果:
 *  1.停止卡片定时任务。
 *  2.缓存信息没有被删除。
 *  3.卡片持久化数据没有被删除。
 *  4.释放卡片接口返回成功。
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_0800, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_releaseForm_0800" << std::endl;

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
    
    GTEST_LOG_(INFO) << "FMS_releaseForm_0800,  data:[" << data << "]" << std::endl;
    if (data != "") {
        std::string bundleName2 = "com.ohos.form.manager.normal";
        std::string abilityName2 = "FormAbilityReleaseForm";
        MAP_STR_STR params2;
        Want want2 = SystemTestFormUtil::MakeWant("device", abilityName2, bundleName2, params2);
        SystemTestFormUtil::StartAbility(want2, abilityMs);
        EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

        std::string eventData2 = data;
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_0800, 800, eventData2);
        EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_0800, 800));
        std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_0800, 800);
        bool result = data2 == "true";
        EXPECT_TRUE(result);
        if (!result) {
            GTEST_LOG_(INFO) << "FMS_releaseForm_0800,  result:" << result;
        }
    }
    SystemTestFormUtil::CleanMsg(event);
    std::cout << "============END FMS_releaseForm_0800" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_0900
 * @tc.name: 释放卡片接口（删除卡片缓存标识为false）释放卡片后FMS中没有其他常态卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.卡片使用方创建1张常态卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：2中已创建的卡片ID
 *  ·isReleaseCache：false
 * 测试步骤:
 *  1.卡片使用方调用释放卡片接口。
 *  2.验证卡片宿主对象是否被删除。
 *  3.验证定时器是否被销毁。
 *  4.验证缓存信息是否被删除。
 *  5.验证卡片持久化数据是否被删除。
 *  6.验证释放卡片接口返回结果。
 * 预期结果:
 *  1.卡片宿主对象被删除。
 *  2.定时器被销毁
 *  3.缓存信息没有被删除。
 *  4.卡片持久化数据没有被删除。
 *  5.释放卡片接口返回成功。
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_0900, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_releaseForm_0900" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityReleaseForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_RELEASE_FORM_0900;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_0900, 900, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_0900, 900));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_0900, 900);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_releaseForm_0900,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_releaseForm_0900" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_1000
 * @tc.name: 释放卡片接口（删除卡片缓存标识为true）释放卡片后卡片引用不为0
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.卡片使用方A，B分别创建1张相同卡片ID的卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：已创建所属的卡片ID
 *  ·isReleaseCache：true
 * 测试步骤:
 *  1.卡片使用方A调用释放卡片接口。
 *  2.验证卡片宿主对象是否被删除。
 *  3.验证缓存信息是否被删除。
 *  4.验证卡片持久化数据是否被删除。
 *  5.验证释放卡片接口返回结果。
 * 预期结果:
 *  1.卡片宿主对象被删除。
 *  2.缓存信息被删除。
 *  3.卡片持久化数据没有被删除。
 *  4.释放卡片接口返回成功。
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_1000, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_releaseForm_1000" << std::endl;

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
    
    GTEST_LOG_(INFO) << "FMS_releaseForm_1000,  data:[" << data << "]" << std::endl;
    if (data != "") {
        std::string bundleName2 = "com.ohos.form.manager.normal";
        std::string abilityName2 = "FormAbilityReleaseForm";
        MAP_STR_STR params2;
        Want want2 = SystemTestFormUtil::MakeWant("device", abilityName2, bundleName2, params2);
        SystemTestFormUtil::StartAbility(want2, abilityMs);
        EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

        std::string eventData2 = data;
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_1000, 1000, eventData2);
        EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_1000, 1000));
        std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_1000, 1000);
        bool result = data2 == "true";
        EXPECT_TRUE(result);
        if (!result) {
            GTEST_LOG_(INFO) << "FMS_releaseForm_1000,  result:" << result;
        }
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_releaseForm_1000" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_1100
 * @tc.name: 释放卡片接口（删除卡片缓存标识为true）释放卡片后卡片引用为0且FMS中还有其他常态卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方A，B有卡片使用权限
 *  2.卡片使用方A，B各创建1张卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：卡片使用方A已创建的卡片ID
 *  ·isReleaseCache：true
 * 测试步骤:
 *  1.卡片使用方A调用释放卡片接口。
 *  2.验证卡片定时任务是否被停止。。
 *  3.验证缓存信息是否被删除。
 *  4.验证卡片持久化数据是否被删除。
 *  5.验证释放卡片接口返回结果。
 * 预期结果:
 *  1.停止卡片定时任务。
 *  2.缓存信息被删除。
 *  3.卡片持久化数据没有被删除。
 *  4.释放卡片接口返回成功。
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_1100, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_releaseForm_1100" << std::endl;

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
    
    GTEST_LOG_(INFO) << "FMS_releaseForm_1100,  data:[" << data << "]" << std::endl;
    if (data != "") {
        std::string bundleName2 = "com.ohos.form.manager.normal";
        std::string abilityName2 = "FormAbilityReleaseForm";
        MAP_STR_STR params2;
        Want want2 = SystemTestFormUtil::MakeWant("device", abilityName2, bundleName2, params2);
        SystemTestFormUtil::StartAbility(want2, abilityMs);
        EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

        std::string eventData2 = data;
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_1100, 1100, eventData2);
        EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_1100, 1100));
        std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_1100, 1100);
        bool result = data2 == "true";
        EXPECT_TRUE(result);
        if (!result) {
            GTEST_LOG_(INFO) << "FMS_releaseForm_1100,  result:" << result;
        }
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_releaseForm_1100" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_1200
 * @tc.name: 释放卡片接口（删除卡片缓存标识为true）释放卡片后FMS中没有其他常态卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.卡片使用方创建1张常态卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：2中已创建的卡片ID
 *  ·isReleaseCache：true
 * 测试步骤:
 *  1.卡片使用方调用释放卡片接口。
 *  2.验证卡片宿主对象是否被删除。
 *  3.验证定时器是否被销毁。
 *  4.验证缓存信息是否被删除。
 *  5.验证卡片持久化数据是否被删除。
 *  6.验证释放卡片接口返回结果。
 * 预期结果:
 *  1.卡片宿主对象被删除。
 *  2.定时器被销毁
 *  3.缓存信息被删除。
 *  4.卡片持久化数据没有被删除。
 *  5.释放卡片接口返回成功。
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_1200, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_releaseForm_1200" << std::endl;
    
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityReleaseForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_RELEASE_FORM_1200;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_1200, 1200, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_1200, 1200));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_1200, 1200);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_releaseForm_1200,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_releaseForm_1200" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_1300
 * @tc.name: 单使用方使用释放卡片接口连续释放卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.存在2张单使用方已创建的不同卡片
 * 测试步骤:
 *  1.单使用方连续调用释放卡片接口释放卡片。
 *  2.验证全部释放卡片接口返回结果。
 * 预期结果: 释放卡片接口返回成功。
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_1300, Function | MediumTest | Level2)
{
    std::cout << "============START FMS_releaseForm_1300" << std::endl;
    
    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityReleaseForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = "";
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_1300, 1300, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_1300, 1300));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_1300, 1300);
    bool result = data != "";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_releaseForm_1300,  result:" << result;
    }
    GTEST_LOG_(INFO) << "FMS_releaseForm_1300,  data:[" << data << "]" << std::endl;
    if (data != "") {
        std::string eventData2 = data;
        SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_1300, 1300, eventData2);
        EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_1300, 1300));
        std::string data2 = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_1300, 1300);
        bool result2 = data2 == "true";
        EXPECT_TRUE(result2);
        if (!result2) {
            GTEST_LOG_(INFO) << "FMS_releaseForm_1300,  result2:" << result2;
        }
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_releaseForm_1300" << std::endl;
}

/**
 * @tc.number: FMS_releaseForm_1400
 * @tc.name: 释放卡片接口释放临时卡片
 * @tc.desc:
 * 预置条件:
 *  1.卡片使用方有卡片使用权限
 *  2.存在卡片使用方已经创建的临时卡片
 *  3.设置下面释放卡片参数：
 *  ·formId：临时卡片ID
 *  ·isReleaseCache：true
 * 测试步骤:
 *  1.调用释放卡片接口。
 *  2.验证释放卡片返回结果。
 * 预期结果: 释放卡片接口返回成功。
 */
HWTEST_F(FormReleaseFormTest, FMS_releaseForm_1400, Function | MediumTest | Level1)
{
    std::cout << "============START FMS_releaseForm_1400" << std::endl;

    std::string bundleName = "com.ohos.form.manager.normal";
    std::string abilityName = "FormAbilityReleaseForm";
    MAP_STR_STR params;
    Want want = SystemTestFormUtil::MakeWant("device", abilityName, bundleName, params);
    SystemTestFormUtil::StartAbility(want, abilityMs);
    EXPECT_EQ(SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_ABILITY_ONACTIVED, 0), 0);

    std::string eventData = FORM_EVENT_REQ_RELEASE_FORM_1400;
    SystemTestFormUtil::PublishEvent(FORM_EVENT_REQ_RELEASE_FORM_1400, 1400, eventData);
    EXPECT_EQ(0, SystemTestFormUtil::WaitCompleted(event, FORM_EVENT_RECV_RELEASE_FORM_1400, 1400));
    std::string data = SystemTestFormUtil::GetData(event, FORM_EVENT_RECV_RELEASE_FORM_1400, 1400);
    bool result = data == "true";
    EXPECT_TRUE(result);
    if (!result) {
        GTEST_LOG_(INFO) << "FMS_releaseForm_1400,  result:" << result;
    }
    SystemTestFormUtil::CleanMsg(event);

    std::cout << "============END FMS_releaseForm_1400" << std::endl;
}

}  // namespace AppExecFwk
}  // namespace OHOS