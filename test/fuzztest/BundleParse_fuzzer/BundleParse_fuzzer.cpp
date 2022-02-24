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

#include "BundleParse_fuzzer.h"

#include <ctime>
#include <iostream>
#include <stddef.h>
#include <stdint.h>

#include "bundle_parser.h"
#include "securec.h"

using namespace std;
using namespace OHOS::AppExecFwk;

const char FUZZTEST_HAP[] = "fuzz.hap";
const size_t ITEM_SIZE = 1;

namespace OHOS {
    bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
    {
        FILE *pFile = nullptr;
        pFile = fopen(FUZZTEST_HAP, "w+");
        if (pFile == nullptr) {
            std::cout << "[fuzz] open file fuzz.hap failed";
            return false;
        }

        if (fwrite(data, ITEM_SIZE, size, pFile) != size) {
            std::cout << "[fuzz] write data to fuzz.hap failed";
            (void)fclose(pFile);
            return false;
        }

        (void)fclose(pFile);
        BundleParser bundleParser;
        InnerBundleInfo innerBundleInfo;
        ErrCode result = bundleParser.Parse(FUZZTEST_HAP, innerBundleInfo);
        if (result != ERR_OK) {
            std::cout << "[fuzz] Parse fuzz.hap failed";
            return false;
        }

        std::cout << "[fuzz] Parse fuzz.hap success";
        return true;
    }
}

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}

