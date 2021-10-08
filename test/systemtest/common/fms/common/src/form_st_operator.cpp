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
    : g_parentOperator(nullptr), g_abilityType("0"), g_bundleName(""), 
    g_abilityName(""), g_operatorName(""), g_message("")
{
    g_childOperator.clear();
    FormStOperator::countChild++;
}

FormStOperator::FormStOperator(
    const string &type, const string &bundle, const string &ability, const string &operatorName, const string &message)
    : g_parentOperator(nullptr),
      g_abilityType(type),
      g_bundleName(bundle),
      g_abilityName(ability),
      g_operatorName(operatorName),
      g_message(message)
{
    g_childOperator.clear();
    FormStOperator::countChild++;
}

FormStOperator::~FormStOperator()
{
    g_childOperator.clear();
    FormStOperator::countChild--;
}

int FormStOperator::GetCountChild()
{
    return FormStOperator::countChild;
}

string FormStOperator::GetAbilityType()
{
    return g_abilityType;
}

FormStOperator &FormStOperator::SetAbilityType(const string &type)
{
    g_abilityType = type;
    return *this;
}

string FormStOperator::GetBundleName()
{
    return g_bundleName;
}

FormStOperator &FormStOperator::SetBundleName(const string &bundleName)
{
    g_bundleName = bundleName;
    return *this;
}

string FormStOperator::GetAbilityName()
{
    return g_abilityName;
}

FormStOperator &FormStOperator::SetAbilityName(const string &abilityName)
{
    g_abilityName = abilityName;
    return *this;
}

string FormStOperator::GetOperatorName()
{
    return g_operatorName;
}

FormStOperator &FormStOperator::SetOperatorName(const string &operatorName)
{
    g_operatorName = operatorName;
    return *this;
}

string FormStOperator::GetMessage()
{
    return g_message;
}

FormStOperator &FormStOperator::SetMessage(const string &message)
{
    g_message = message;
    return *this;
}

FormStOperator &FormStOperator::AddChildOperator(std::shared_ptr<FormStOperator> childOperator)
{
    if (childOperator == nullptr) {
        return *this;
    }
    childOperator->g_parentOperator = std::make_shared<FormStOperator>(*this);
    g_childOperator.emplace_back(childOperator);
    return *this;
}

std::vector<std::shared_ptr<FormStOperator>> FormStOperator::GetChildOperator()
{
    return g_childOperator;
}
}  // namespace STtools
}  // namespace OHOS