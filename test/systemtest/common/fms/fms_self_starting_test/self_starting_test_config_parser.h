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
#ifndef STRESS_TEST_CONFIG_PARSER_H
#define STRESS_TEST_CONFIG_PARSER_H

#include <fstream>
#include <iostream>
#include <string>

#include "nlohmann/json.hpp"

namespace OHOS {
namespace AppExecFwk {
const std::string FMS_TEST_CONFIG_FILE_PATH {"/data/formmgr/fms_self_starting_test_config.json"};
const std::string STRESS_TEST_EXECUTION_TIMES_KEY {"AddForm"};
const std::string STRESS_TEST_SLEEP_TIME_KEY {"DeleteForm"};

struct SelfStartingTestInfo {
    int32_t addFormStatus {true};
    int32_t deleteFormStatus {false};
};

class SelfStartingTestConfigParser {
public:
    void ParseForSelfStartingTest(const std::string &path, SelfStartingTestInfo &selfStarting)
    {
        std::ifstream jf(path);
        if (!jf.is_open()) {
            std::cout << "json file can not open!" << std::endl;
            return;
        }
        nlohmann::json jsonObj;
        jf >> jsonObj;
        const auto &jsonObjEnd = jsonObj.end();
        if (jsonObj.find(STRESS_TEST_EXECUTION_TIMES_KEY) != jsonObjEnd) {
            jsonObj.at(STRESS_TEST_EXECUTION_TIMES_KEY).get_to(selfStarting.addFormStatus);
        }

        if (jsonObj.find(STRESS_TEST_SLEEP_TIME_KEY) != jsonObjEnd) {
            jsonObj.at(STRESS_TEST_SLEEP_TIME_KEY).get_to(selfStarting.deleteFormStatus);
        }
    }
};
}  // namespace AppExecFwk
}  // namespace OHOS

#endif  // STRESS_TEST_CONFIG_PARSER_H
