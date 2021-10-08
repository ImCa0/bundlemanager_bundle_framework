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
#include "app_log_wrapper.h"
#include "form_ability_commona.h"
#include <iostream>
#include <numeric>
#include <sstream>
#include "form_test_utils.h"
#include "form_st_common_info.h"

namespace {
using namespace OHOS::AAFwk;
using namespace OHOS::EventFwk;
}

namespace OHOS {
namespace AppExecFwk {
std::vector<std::string> eventList = {
    FORM_EVENT_REQ_ONE_NORMAL_FORM,
};
void FormAbilityCommonA::AcquireFormCallback::OnAcquired(const int32_t result, const FormJsInfo &formJsInfo) const
{
    APP_LOGI("%{public}s called[%{public}s]", __func__, std::to_string(formJsInfo.formId).c_str());
    //FormTestUtils::PublishEvent(this->caseName_, this->code_, std::to_string(formJsInfo.formId));
}
void FormAbilityCommonA::AcquireFormCallback::OnUpdate(const int32_t result, const FormJsInfo &formJsInfo) const
{
    APP_LOGI("%{public}s called", __func__);
    //FormTestUtils::PublishEvent(this->caseName_, this->code_ + 1, formJsInfo.formData);
    FormTestUtils::PublishEvent(FORM_EVENT_RECV_ONE_NORMAL_FORM, 100, std::to_string(formJsInfo.formId));
}

void FormAbilityCommonA::AcquireFormCallback::OnFormUninstall(const int64_t formId) const
{
    APP_LOGI("%{public}s called", __func__);
}

//Create one form(temp/normal)
void FormAbilityCommonA::FMS_acquireForm(std::string data)
{
    APP_LOGI("%{public}s called, data: %{public}s", __func__, data.c_str());
    std::shared_ptr<AcquireFormCallback> callback = 
        std::make_shared<AcquireFormCallback>(FORM_EVENT_RECV_ONE_NORMAL_FORM, 100);
    // Set Want info begin
    Want want;
    want.SetParam(Constants::PARAM_FORM_DIMENSION_KEY, FORM_DIMENSION_1);
    want.SetParam(Constants::PARAM_FORM_NAME_KEY, PARAM_FORM_NAME1);
    want.SetParam(Constants::PARAM_MODULE_NAME_KEY, PARAM_PROVIDER_MODULE_NAME1);
    want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_FALSE);
    if(data == "true") {
        want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_TRUE);
    } else {
        want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_FALSE);
    }
    want.SetElementName(FORM_TEST_DEVICEID, FORM_PROVIDER_BUNDLE_NAME1, FORM_PROVIDER_ABILITY_NAME1);
    // Set Want info end
    bool bResult = AcquireForm(0, want, callback);
    if(bResult) {
        APP_LOGI("[form_ability_commonA]AcquireForm end");
    } else {
        APP_LOGE("[form_ability_commonA]AcquireForm error");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_ONE_NORMAL_FORM, 100, "");
    }
}

FormAbilityCommonA::~FormAbilityCommonA()
{
    CommonEventManager::UnSubscribeCommonEvent(subscriber_);
}
void FormAbilityCommonA::OnStart(const Want &want)
{
    APP_LOGI("FormAbilityCommonA::onStart");
    Ability::OnStart(want);    
}
void FormAbilityCommonA::OnActive()
{
    APP_LOGI("FormAbilityCommonA::OnActive");
    Ability::OnActive();
    std::string eventData = GetAbilityName() + FORM_ABILITY_STATE_ONACTIVE;
    FormTestUtils::PublishEvent(FORM_EVENT_ABILITY_ONACTIVED, 0, eventData);
}

void FormAbilityCommonA::OnStop()
{
    APP_LOGI("FormAbilityCommonA::OnStop");

    Ability::OnStop();
}
void FormAbilityCommonA::OnInactive()
{
    APP_LOGI("FormAbilityCommonA::OnInactive");

    Ability::OnInactive();
}
void FormAbilityCommonA::OnBackground()
{
    APP_LOGI("FormAbilityCommonA::OnBackground");

    Ability::OnBackground();
}
void FormAbilityCommonA::SubscribeEvent()
{
    APP_LOGI("FormAbilityCommonA::SubscribeEvent");
    MatchingSkills matchingSkills;
    for (const auto &e : eventList) {
        matchingSkills.AddEvent(e);
    }
    CommonEventSubscribeInfo subscribeInfo(matchingSkills);
    subscribeInfo.SetPriority(1);
    subscriber_ = std::make_shared<FormEventSubscriberForCommonA>(subscribeInfo);
    subscriber_->ability_ = this;
    CommonEventManager::SubscribeCommonEvent(subscriber_);
}

// KitTest End
void FormAbilityCommonA::Init(const std::shared_ptr<AbilityInfo> &abilityInfo,
    const std::shared_ptr<OHOSApplication> &application, std::shared_ptr<AbilityHandler> &handler,
    const sptr<IRemoteObject> &token)
{
    APP_LOGI("FormAbilityCommonA::Init");
    Ability::Init(abilityInfo, application, handler, token);
    memberFuncMap_[FORM_EVENT_REQ_ONE_NORMAL_FORM] = &FormAbilityCommonA::FMS_acquireForm;
    SubscribeEvent();
}

void FormAbilityCommonA::handleEvent(std::string action, std::string data)
{
    APP_LOGI("%{public}s called", __func__);
    if(calledFuncMap_.find(action) != calledFuncMap_.end()) {
        return;
    }
    calledFuncMap_.emplace(action, 0);
    auto itFunc = memberFuncMap_.find(action);
    if (itFunc != memberFuncMap_.end()) {
        auto memberFunc = itFunc->second;
        if (memberFunc != nullptr) {
            return (this->*memberFunc)(data);
        }
    }
}

void FormAbilityCommonA::Clear(std::string data)
{
     bool bResult = DeleteForm(atoll(data.c_str()));
    if(bResult) {
        APP_LOGI("[FormAbilityCommonA] Clear end");
    } else {
        APP_LOGE("[FormAbilityCommonA] Clear error");
    }
}

void FormEventSubscriberForCommonA::OnReceiveEvent(const CommonEventData &data)
{
    APP_LOGI("FormEventSubscriberForCommonA::OnReceiveEvent:event=%{public}s", data.GetWant().GetAction().c_str());
    APP_LOGI("KitTestEventSubscriber::OnReceiveEvent:data=%{public}s", data.GetData().c_str());
    APP_LOGI("FormEventSubscriberForCommonA::OnReceiveEvent:code=%{public}d", data.GetCode());
    //clear
    if (data.GetCode() == 110) {
        ability_->Clear(data.GetData());
        CommonEventManager::UnSubscribeCommonEvent(ability_->subscriber_);
    } else {
        auto eventName = data.GetWant().GetAction();
        ability_->handleEvent(eventName, data.GetData());
    }
}

void FormEventSubscriberForCommonA::KitTerminateAbility()
{
    if (ability_ != nullptr) {
        ability_->TerminateAbility();
    }
}

REGISTER_AA(FormAbilityCommonA)
}  // namespace AppExecFwk
}  // namespace OHOS