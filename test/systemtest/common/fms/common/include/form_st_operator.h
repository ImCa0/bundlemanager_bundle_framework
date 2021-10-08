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
#ifndef OHOS_SYSTEM_TEST_ST_FROM_OPERATORTREE_H
#define OHOS_SYSTEM_TEST_ST_FROM_OPERATORTREE_H

#include <cstring>
#include <string>
#include <memory>
#include <vector>

namespace OHOS {
namespace STtools {
using std::string;

class FormStOperator {
private:
    std::vector<std::shared_ptr<FormStOperator>> g_childOperator;
    std::shared_ptr<FormStOperator> g_parentOperator;
    string g_abilityType;
    string g_bundleName;
    string g_abilityName;
    string g_operatorName;  // data ability
    string g_message;
    /* data */
    static int countChild;

public:
    FormStOperator();
    FormStOperator(const string &type, const string &bundle, const string &ability, const string &operatorName = "",
        const string &message = "r");
    ~FormStOperator();
    static int GetCountChild();
    string GetAbilityType();
    FormStOperator &SetAbilityType(const string &type);
    string GetBundleName();
    FormStOperator &SetBundleName(const string &bundleName);
    string GetAbilityName();
    FormStOperator &SetAbilityName(const string &abilityName);
    string GetOperatorName();
    FormStOperator &SetOperatorName(const string &operatorName);
    string GetMessage();
    FormStOperator &SetMessage(const string &message);
    FormStOperator &AddChildOperator(std::shared_ptr<FormStOperator> childOperator);
    std::vector<std::shared_ptr<FormStOperator>> GetChildOperator();
};
}  // namespace STtools
}  // namespace OHOS
#endif  // OHOS_SYSTEM_TEST_ST_FROM_OPERATORTREE_H