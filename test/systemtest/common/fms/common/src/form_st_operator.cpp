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
#include "form_st_operator.h"

namespace OHOS {
namespace STtools {
using std::string;

int FormStOperator::countChild = 0;

FormStOperator::FormStOperator()
    : gParentOperator(nullptr), gAbilityType("0"), gBundleName(""), 
    gAbilityName(""), gOperatorName(""), gMessage("")
{
    gChildOperator.clear();
    FormStOperator::countChild++;
}

FormStOperator::FormStOperator(
    const string &type, const string &bundle, const string &ability, const string &operatorName, const string &message)
    : gParentOperator(nullptr),
      gAbilityType(type),
      gBundleName(bundle),
      gAbilityName(ability),
      gOperatorName(operatorName),
      gMessage(message)
{
    gChildOperator.clear();
    FormStOperator::countChild++;
}

FormStOperator::~FormStOperator()
{
    gChildOperator.clear();
    FormStOperator::countChild--;
}

int FormStOperator::GetCountChild()
{
    return FormStOperator::countChild;
}

string FormStOperator::GetAbilityType()
{
    return gAbilityType;
}

FormStOperator &FormStOperator::SetAbilityType(const string &type)
{
    gAbilityType = type;
    return *this;
}

string FormStOperator::GetBundleName()
{
    return gBundleName;
}

FormStOperator &FormStOperator::SetBundleName(const string &bundleName)
{
    gBundleName = bundleName;
    return *this;
}

string FormStOperator::GetAbilityName()
{
    return gAbilityName;
}

FormStOperator &FormStOperator::SetAbilityName(const string &abilityName)
{
    gAbilityName = abilityName;
    return *this;
}

string FormStOperator::GetOperatorName()
{
    return gOperatorName;
}

FormStOperator &FormStOperator::SetOperatorName(const string &operatorName)
{
    gOperatorName = operatorName;
    return *this;
}

string FormStOperator::GetMessage()
{
    return gMessage;
}

FormStOperator &FormStOperator::SetMessage(const string &message)
{
    gMessage = message;
    return *this;
}

FormStOperator &FormStOperator::AddChildOperator(std::shared_ptr<FormStOperator> childOperator)
{
    if (childOperator == nullptr) {
        return *this;
    }
    childOperator->gParentOperator = std::make_shared<FormStOperator>(*this);
    gChildOperator.emplace_back(childOperator);
    return *this;
}

std::vector<std::shared_ptr<FormStOperator>> FormStOperator::GetChildOperator()
{
    return gChildOperator;
}
}  // namespace STtools
}  // namespace OHOS