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
#include "form_ability_deleteform.h"
#include <iostream>
#include <numeric>
#include <sstream>
#include "app_log_wrapper.h"
#include "form_st_common_info.h"
#include "form_test_utils.h"

namespace {
using namespace OHOS::AAFwk;
using namespace OHOS::EventFwk;
}

namespace OHOS {
namespace AppExecFwk {
void FormAbilityDeleteForm::AcquireFormCallback::OnAcquired(const int32_t result, const FormJsInfo &formJsInfo) const
{
    APP_LOGI("%{public}s called", __func__);
    APP_LOGI("%{public}s receive formId:%{public}s", __func__, std::to_string(formJsInfo.formId).c_str());    
    if (this->caseName_ == FORM_EVENT_RECV_DELETE_FORM_0600) {
        ability_->FMS_deleteForm_common(atoll(this->lastformId_.c_str()), this->caseName_, this->lastformId_);
    }
}
void FormAbilityDeleteForm::AcquireFormCallback::OnUpdate(const int32_t result, const FormJsInfo &formJsInfo) const
{
    APP_LOGI("%{public}s called", __func__);
    APP_LOGI("%{public}s receive formData:%{public}s", __func__, formJsInfo.formData.c_str());    
    if (this->caseName_ == FORM_EVENT_RECV_DELETE_FORM_0300 || this->caseName_ == FORM_EVENT_RECV_DELETE_FORM_0400
        || this->caseName_ == FORM_EVENT_RECV_DELETE_FORM_0700 || this->caseName_ == FORM_EVENT_RECV_DELETE_FORM_0800
        || this->caseName_ == FORM_EVENT_RECV_DELETE_FORM_0900 || this->caseName_ == FORM_EVENT_RECV_DELETE_FORM_1000
        || this->caseName_ == FORM_EVENT_RECV_DELETE_FORM_1100) {
        ability_->FMS_deleteForm_common(formJsInfo.formId, this->caseName_, this->lastformId_);
    }
}

void FormAbilityDeleteForm::AcquireFormCallback::OnFormUninstall(const int64_t formId) const
{
    APP_LOGI("%{public}s called", __func__);
}

void FormAbilityDeleteForm::FMS_deleteForm_common(int64_t formId, std::string caseName, std::string lastFormId)
{
    APP_LOGI("%{public}s called, formId: %{public}s, caseName:%{public}s, lastFormId:%{public}s",
        __func__, std::to_string(formId).c_str(), caseName.c_str(), lastFormId.c_str());
    if (caseName == FORM_EVENT_RECV_DELETE_FORM_0300) {
        DeleteForm_0300(formId);
    } else if (caseName == FORM_EVENT_RECV_DELETE_FORM_0400) {
        DeleteForm_0400(formId);
    } else if (caseName == FORM_EVENT_RECV_DELETE_FORM_0600) {
        DeleteForm_0600(formId);
    } else if (caseName == FORM_EVENT_RECV_DELETE_FORM_0700) {
        DeleteForm_0700(formId, lastFormId);
    } else if (caseName == FORM_EVENT_RECV_DELETE_FORM_0800) {
        DeleteForm_0800(formId);
    } else if (caseName == FORM_EVENT_RECV_DELETE_FORM_0900) {
        DeleteForm_0900(formId);
    } else if (caseName == FORM_EVENT_RECV_DELETE_FORM_1000) {
        DeleteForm_1000(formId);
    } else if (caseName == FORM_EVENT_RECV_DELETE_FORM_1100) {
        DeleteForm_1100(formId, lastFormId);
    } else {
        return;
    }
}

void FormAbilityDeleteForm::FMS_deleteForm_0300(std::string data)
{
    std::shared_ptr<AcquireFormCallback> callback =
        std::make_shared<AcquireFormCallback>(FORM_EVENT_RECV_DELETE_FORM_0300, data);
    callback->ability_ = this;
    // Set Want info begin
    Want want;
    want.SetParam(Constants::PARAM_FORM_DIMENSION_KEY, FORM_DIMENSION_1);
    want.SetParam(Constants::PARAM_FORM_NAME_KEY, PARAM_FORM_NAME1);
    want.SetParam(Constants::PARAM_MODULE_NAME_KEY, PARAM_PROVIDER_MODULE_NAME1);
    want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_FALSE);
    want.SetElementName(FORM_TEST_DEVICEID, FORM_PROVIDER_BUNDLE_NAME1, FORM_PROVIDER_ABILITY_NAME1);
    // Set Want info end
    bool bResult = AcquireForm(0, want, callback);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0300] AcquireForm ok.");
    } else {
        APP_LOGE("[FMS_deleteForm_0300] AcquireForm error.");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0300, EVENT_CODE_300, "");
    }
}
void FormAbilityDeleteForm::FMS_deleteForm_0400(std::string data)
{
    std::shared_ptr<AcquireFormCallback> callback =
        std::make_shared<AcquireFormCallback>(FORM_EVENT_RECV_DELETE_FORM_0400, data);
    callback->ability_ = this;
    // Set Want info begin
    Want want;
    want.SetParam(Constants::PARAM_FORM_DIMENSION_KEY, FORM_DIMENSION_1);
    want.SetParam(Constants::PARAM_FORM_NAME_KEY, PARAM_FORM_NAME1);
    want.SetParam(Constants::PARAM_MODULE_NAME_KEY, PARAM_PROVIDER_MODULE_NAME1);
    want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_FALSE);
    want.SetElementName(FORM_TEST_DEVICEID, FORM_PROVIDER_BUNDLE_NAME1, FORM_PROVIDER_ABILITY_NAME1);
    // Set Want info end
    bool bResult = AcquireForm(0, want, callback);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0400] AcquireForm ok.");
    } else {
        APP_LOGE("[FMS_deleteForm_0400] AcquireForm error.");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0400, EVENT_CODE_400, "");
    }
}

void FormAbilityDeleteForm::FMS_deleteForm_0500(std::string data)
{ 
    APP_LOGI("[FMS_deleteForm_0500] start[%{public}s]", data.c_str());
    bool bResult = DeleteForm(atoll(data.c_str())); 
    // Clear
    FormTestUtils::PublishEvent(FORM_EVENT_RECV_ONE_NORMAL_FORM, EVENT_CODE_110, data);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0500] end");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0500, EVENT_CODE_500, "true");
    } else {
        APP_LOGE("[FMS_deleteForm_0500] error");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0500, EVENT_CODE_500, "false");
    }
}

void FormAbilityDeleteForm::FMS_deleteForm_0600(std::string data)
{
    APP_LOGI("[FMS_deleteForm_0600] start[%{public}s]", data.c_str());
    std::shared_ptr<AcquireFormCallback> callback =
        std::make_shared<AcquireFormCallback>(FORM_EVENT_RECV_DELETE_FORM_0600, data);
    callback->ability_ = this;
    // Set Want info begin
    Want want;
    want.SetParam(Constants::PARAM_FORM_DIMENSION_KEY, FORM_DIMENSION_1);
    want.SetParam(Constants::PARAM_FORM_NAME_KEY, PARAM_FORM_NAME1);
    want.SetParam(Constants::PARAM_MODULE_NAME_KEY, PARAM_PROVIDER_MODULE_NAME1);
    want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_FALSE);
    want.SetElementName(FORM_TEST_DEVICEID, FORM_PROVIDER_BUNDLE_NAME1, FORM_PROVIDER_ABILITY_NAME1);
    // Set Want info end
    bool bResult = AcquireForm(atoll(data.c_str()), want, callback);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0600] AcquireForm ok.");
    } else {
        APP_LOGE("[FMS_deleteForm_0600] AcquireForm error.");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0600, EVENT_CODE_600, "");
    }
}

void FormAbilityDeleteForm::FMS_deleteForm_0700(std::string data)
{
    std::shared_ptr<AcquireFormCallback> callback =
        std::make_shared<AcquireFormCallback>(FORM_EVENT_RECV_DELETE_FORM_0700, data);
    callback->ability_ = this;
    // Set Want info begin
    Want want;
    want.SetParam(Constants::PARAM_FORM_DIMENSION_KEY, FORM_DIMENSION_1);
    want.SetParam(Constants::PARAM_FORM_NAME_KEY, PARAM_FORM_NAME1);
    want.SetParam(Constants::PARAM_MODULE_NAME_KEY, PARAM_PROVIDER_MODULE_NAME1);
    want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_FALSE);
    want.SetElementName(FORM_TEST_DEVICEID, FORM_PROVIDER_BUNDLE_NAME1, FORM_PROVIDER_ABILITY_NAME1);
    // Set Want info end
    bool bResult = AcquireForm(0, want, callback);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0700] AcquireForm ok.");
    } else {
        APP_LOGE("[FMS_deleteForm_0700] AcquireForm error.");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0700, EVENT_CODE_700, "");
    }
}

void FormAbilityDeleteForm::FMS_deleteForm_0800(std::string data)
{
    std::shared_ptr<AcquireFormCallback> callback =
        std::make_shared<AcquireFormCallback>(FORM_EVENT_RECV_DELETE_FORM_0800, data);
    callback->ability_ = this;
    // Set Want info begin
    Want want;
    want.SetParam(Constants::PARAM_FORM_DIMENSION_KEY, FORM_DIMENSION_1);
    want.SetParam(Constants::PARAM_FORM_NAME_KEY, PARAM_FORM_NAME1);
    want.SetParam(Constants::PARAM_MODULE_NAME_KEY, PARAM_PROVIDER_MODULE_NAME1);
    want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_FALSE);
    want.SetElementName(FORM_TEST_DEVICEID, FORM_PROVIDER_BUNDLE_NAME1, FORM_PROVIDER_ABILITY_NAME1);
    // Set Want info end
    bool bResult = AcquireForm(0, want, callback);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0800] AcquireForm ok.");
    } else {
        APP_LOGE("[FMS_deleteForm_0800] AcquireForm error.");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0800, EVENT_CODE_800, "");
    }
}
void FormAbilityDeleteForm::FMS_deleteForm_0900(std::string data)
{
    std::shared_ptr<AcquireFormCallback> callback =
        std::make_shared<AcquireFormCallback>(FORM_EVENT_RECV_DELETE_FORM_0900, data);
    callback->ability_ = this;
    // Set Want info begin
    Want want;
    want.SetParam(Constants::PARAM_FORM_DIMENSION_KEY, FORM_DIMENSION_1);
    want.SetParam(Constants::PARAM_FORM_NAME_KEY, PARAM_FORM_NAME1);
    want.SetParam(Constants::PARAM_MODULE_NAME_KEY, PARAM_PROVIDER_MODULE_NAME1);
    want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_FALSE);
    want.SetElementName(FORM_TEST_DEVICEID, FORM_PROVIDER_BUNDLE_NAME1, FORM_PROVIDER_ABILITY_NAME1);
    // Set Want info end
    bool bResult = AcquireForm(0, want, callback);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0900] AcquireForm ok.");
    } else {
        APP_LOGE("[FMS_deleteForm_0900] AcquireForm error.");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0900, EVENT_CODE_900, "");
    }
}

void FormAbilityDeleteForm::FMS_deleteForm_1000(std::string data)
{
    std::shared_ptr<AcquireFormCallback> callback =
        std::make_shared<AcquireFormCallback>(FORM_EVENT_RECV_DELETE_FORM_1000, data);
    callback->ability_ = this;
    // Set Want info begin
    Want want;
    want.SetParam(Constants::PARAM_FORM_DIMENSION_KEY, FORM_DIMENSION_1);
    want.SetParam(Constants::PARAM_FORM_NAME_KEY, PARAM_FORM_NAME1);
    want.SetParam(Constants::PARAM_MODULE_NAME_KEY, PARAM_PROVIDER_MODULE_NAME1);
    want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_FALSE);
    want.SetElementName(FORM_TEST_DEVICEID, FORM_PROVIDER_BUNDLE_NAME1, FORM_PROVIDER_ABILITY_NAME1);
    // Set Want info end
    bool bResult = AcquireForm(0, want, callback);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_1000] AcquireForm ok.");
    } else {
        APP_LOGE("[FMS_deleteForm_1000] AcquireForm error.");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_1000, EVENT_CODE_1000, "");
    }
}

void FormAbilityDeleteForm::FMS_deleteForm_1100(std::string data)
{
    std::shared_ptr<AcquireFormCallback> callback =
        std::make_shared<AcquireFormCallback>(FORM_EVENT_RECV_DELETE_FORM_1100, data);
    callback->ability_ = this;
    // Set Want info begin
    Want want;
    want.SetParam(Constants::PARAM_FORM_DIMENSION_KEY, FORM_DIMENSION_1);
    want.SetParam(Constants::PARAM_FORM_NAME_KEY, PARAM_FORM_NAME1);
    want.SetParam(Constants::PARAM_MODULE_NAME_KEY, PARAM_PROVIDER_MODULE_NAME1);
    want.SetParam(Constants::PARAM_FORM_TEMPORARY_KEY, FORM_TEMP_FORM_FLAG_TRUE);
    want.SetElementName(FORM_TEST_DEVICEID, FORM_PROVIDER_BUNDLE_NAME1, FORM_PROVIDER_ABILITY_NAME1);
    // Set Want info end
    bool bResult = AcquireForm(0, want, callback);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_1100] AcquireForm ok.");
    } else {
        APP_LOGE("[FMS_deleteForm_1100] AcquireForm error.");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_1100, EVENT_CODE_1100, "");
    }
}

void FormAbilityDeleteForm::FMS_deleteForm_1200(std::string data)
{}

void FormAbilityDeleteForm::FMS_deleteForm_1400(std::string data)
{}

void FormAbilityDeleteForm::FMS_deleteForm_1500(std::string data)
{}

void FormAbilityDeleteForm::FMS_deleteForm_1600(std::string data)
{}

void FormAbilityDeleteForm::FMS_deleteForm_1700(std::string data)
{}


void FormAbilityDeleteForm::DeleteForm_0300(int64_t form_id)
{
    bool bResult = DeleteForm(-1);
    Clear("FMS_deleteForm_0300", form_id); 
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0300] end");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0300, EVENT_CODE_300, "true");
    } else {
        APP_LOGE("[FMS_deleteForm_0300] error");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0300, EVENT_CODE_300, "false");
    }
}

void FormAbilityDeleteForm::DeleteForm_0400(int64_t form_id)
{
    bool bResult = DeleteForm(0); 
    Clear("FMS_deleteForm_0400", form_id); 
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0400] end");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0400, EVENT_CODE_400, "true");
    } else {
        APP_LOGE("[FMS_deleteForm_0400] error");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0400, EVENT_CODE_400, "false");
    }
}

void FormAbilityDeleteForm::DeleteForm_0500(int64_t form_id)
{}

void FormAbilityDeleteForm::DeleteForm_0600(int64_t form_id)
{
    bool bResult = DeleteForm(form_id);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0600] end");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0600, EVENT_CODE_600, "true");
    } else {
        APP_LOGE("[FMS_deleteForm_0600] error");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0600, EVENT_CODE_600, "false");
    }
}

void FormAbilityDeleteForm::DeleteForm_0700(int64_t form_id, std::string lastFormId)
{
    bool bResult = DeleteForm(form_id);
    // Clear
    FormTestUtils::PublishEvent(FORM_EVENT_RECV_ONE_NORMAL_FORM, EVENT_CODE_110, lastFormId);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0700] end");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0700, EVENT_CODE_700, "true");
    } else {
        APP_LOGE("[FMS_deleteForm_0700] error");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0700, EVENT_CODE_700, "false");
    }
}

void FormAbilityDeleteForm::DeleteForm_0800(int64_t form_id)
{
    bool bResult = DeleteForm(form_id); 
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_0800] end");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0800, EVENT_CODE_800, "true");
    } else {
        APP_LOGE("[FMS_deleteForm_0800] error");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0800, EVENT_CODE_800, "false");
    }
}

void FormAbilityDeleteForm::DeleteForm_0900(int64_t form_id)
{
    bool bResult = DeleteForm(form_id); 
    if (bResult) {
        bool realResult = DeleteForm(form_id); 
        if (realResult) {
            APP_LOGI("[FMS_deleteForm_0900] end");
            FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0900, EVENT_CODE_900, "true");
        } else {
            APP_LOGE("[FMS_deleteForm_0900] error");
            FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0900, EVENT_CODE_900, "false");
        }
    } else {
        APP_LOGE("[FMS_deleteForm_0900] error");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_0900, EVENT_CODE_900, "");
    } 
}

void FormAbilityDeleteForm::DeleteForm_1000(int64_t form_id)
{
    bool bResult = ReleaseForm(form_id); 
    if (bResult) {
        bool realResult = DeleteForm(form_id); 
        if (realResult) {
            APP_LOGI("[FMS_deleteForm_1000] end");
            FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_1000, EVENT_CODE_1000, "true");
        } else {
            APP_LOGE("[FMS_deleteForm_1000] error");
            FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_1000, EVENT_CODE_1000, "false");
        }
    } else {
        APP_LOGE("[FMS_deleteForm_1000] error");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_1000, EVENT_CODE_1000, "");
    } 
}
void FormAbilityDeleteForm::DeleteForm_1100(int64_t form_id, std::string lastFormId)
{
    bool bResult = DeleteForm(form_id);
    // Clear
    FormTestUtils::PublishEvent(FORM_EVENT_RECV_ONE_NORMAL_FORM, EVENT_CODE_110, lastFormId);
    if (bResult) {
        APP_LOGI("[FMS_deleteForm_1100] end");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_1100, EVENT_CODE_1100, "true");
    } else {
        APP_LOGE("[FMS_deleteForm_1100] error");
        FormTestUtils::PublishEvent(FORM_EVENT_RECV_DELETE_FORM_1100, EVENT_CODE_1100, "false");
    }
}
void FormAbilityDeleteForm::DeleteForm_1200(int64_t form_id)
{}
void FormAbilityDeleteForm::DeleteForm_1400(int64_t form_id)
{}
void FormAbilityDeleteForm::DeleteForm_1500(int64_t form_id)
{}
void FormAbilityDeleteForm::DeleteForm_1600(int64_t form_id)
{}
void FormAbilityDeleteForm::DeleteForm_1700(int64_t form_id)
{}

void FormAbilityDeleteForm::OnStart(const Want &want)
{
    APP_LOGI("FormAbilityDeleteForm::onStart");
    Ability::OnStart(want);

    std::vector<std::string> eventList = {
        FORM_EVENT_REQ_DELETE_FORM_0300,
        FORM_EVENT_REQ_DELETE_FORM_0400,
        FORM_EVENT_REQ_DELETE_FORM_0500,
        FORM_EVENT_REQ_DELETE_FORM_0600,
        FORM_EVENT_REQ_DELETE_FORM_0700,
        FORM_EVENT_REQ_DELETE_FORM_0800,
        FORM_EVENT_REQ_DELETE_FORM_0900,
        FORM_EVENT_REQ_DELETE_FORM_1000,
        FORM_EVENT_REQ_DELETE_FORM_1100,
        FORM_EVENT_REQ_DELETE_FORM_1200,
        FORM_EVENT_REQ_DELETE_FORM_1400,
        FORM_EVENT_REQ_DELETE_FORM_1500,
        FORM_EVENT_REQ_DELETE_FORM_1600,
        FORM_EVENT_REQ_DELETE_FORM_1700
    };
    SubscribeEvent(eventList);
}
void FormAbilityDeleteForm::OnActive()
{
    APP_LOGI("FormAbilityDeleteForm::OnActive");
    Ability::OnActive();
    std::string eventData = GetAbilityName() + FORM_ABILITY_STATE_ONACTIVE;
    FormTestUtils::PublishEvent(FORM_EVENT_ABILITY_ONACTIVED, 0, eventData);
}

void FormAbilityDeleteForm::OnStop()
{
    APP_LOGI("FormAbilityDeleteForm::OnStop");

    Ability::OnStop();
}
void FormAbilityDeleteForm::OnInactive()
{
    APP_LOGI("FormAbilityDeleteForm::OnInactive");

    Ability::OnInactive();
}
void FormAbilityDeleteForm::OnBackground()
{
    APP_LOGI("FormAbilityDeleteForm::OnBackground");

    Ability::OnBackground();
}
void FormAbilityDeleteForm::SubscribeEvent(const std::vector<std::string> &eventList)
{
    MatchingSkills matchingSkills;
    for (const auto &e : eventList) {
        matchingSkills.AddEvent(e);
    }
    CommonEventSubscribeInfo subscribeInfo(matchingSkills);
    subscribeInfo.SetPriority(1);
    subscriber_ = std::make_shared<FormEventSubscriberForDeleteForm>(subscribeInfo);
    subscriber_->ability_ = this;
    CommonEventManager::SubscribeCommonEvent(subscriber_);
}

// KitTest End
void FormAbilityDeleteForm::Init(const std::shared_ptr<AbilityInfo> &abilityInfo,
    const std::shared_ptr<OHOSApplication> &application, std::shared_ptr<AbilityHandler> &handler,
    const sptr<IRemoteObject> &token)
{
    APP_LOGI("FormAbilityDeleteForm::Init");
    Ability::Init(abilityInfo, application, handler, token);
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_0300] = &FormAbilityDeleteForm::FMS_deleteForm_0300;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_0400] = &FormAbilityDeleteForm::FMS_deleteForm_0400;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_0500] = &FormAbilityDeleteForm::FMS_deleteForm_0500;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_0600] = &FormAbilityDeleteForm::FMS_deleteForm_0600;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_0700] = &FormAbilityDeleteForm::FMS_deleteForm_0700;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_0800] = &FormAbilityDeleteForm::FMS_deleteForm_0800;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_0900] = &FormAbilityDeleteForm::FMS_deleteForm_0900;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_1000] = &FormAbilityDeleteForm::FMS_deleteForm_1000;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_1100] = &FormAbilityDeleteForm::FMS_deleteForm_1100;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_1200] = &FormAbilityDeleteForm::FMS_deleteForm_1200;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_1400] = &FormAbilityDeleteForm::FMS_deleteForm_1400;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_1500] = &FormAbilityDeleteForm::FMS_deleteForm_1500;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_1600] = &FormAbilityDeleteForm::FMS_deleteForm_1600;
    memberFuncMap_[FORM_EVENT_REQ_DELETE_FORM_1700] = &FormAbilityDeleteForm::FMS_deleteForm_1700;
}

void FormAbilityDeleteForm::handleEvent(std::string action, std::string data)
{
    APP_LOGI("%{public}s called", __func__);
    auto itFunc = memberFuncMap_.find(action);
    if (itFunc != memberFuncMap_.end()) {
        auto memberFunc = itFunc->second;
        if (memberFunc != nullptr) {
            return (this->*memberFunc)(data);
        }
    }
}

void FormAbilityDeleteForm::Clear(std::string case_id, int64_t form_id)
{
    bool bResult = DeleteForm(form_id);
    if (bResult) {
        APP_LOGI("[%{public}s] clear ok", case_id.c_str());
    } else {
        APP_LOGE("[%{public}s] clear error", case_id.c_str());
    }
}

void FormEventSubscriberForDeleteForm::OnReceiveEvent(const CommonEventData &data)
{
    APP_LOGI("FormEventSubscriberForDeleteForm::OnReceiveEvent:event=%{public}s", data.GetWant().GetAction().c_str());
    APP_LOGI("FormEventSubscriberForDeleteForm::OnReceiveEvent:code=%{public}d", data.GetCode());
    auto eventName = data.GetWant().GetAction();
    ability_->handleEvent(eventName, data.GetData());
    CommonEventManager::UnSubscribeCommonEvent(ability_->subscriber_);
}

void FormEventSubscriberForDeleteForm::KitTerminateAbility()
{
    if (ability_ != nullptr) {
        ability_->TerminateAbility();
    }
}

REGISTER_AA(FormAbilityDeleteForm)
}  // namespace AppExecFwk
}  // namespace OHOS