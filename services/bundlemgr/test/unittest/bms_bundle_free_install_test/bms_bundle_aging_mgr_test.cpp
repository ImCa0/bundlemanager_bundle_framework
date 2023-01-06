/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#define private public

#include <fstream>
#include <gtest/gtest.h>
#include <sstream>
#include <string>

#include "aging/aging_handler_chain.h"
#include "aging/aging_request.h"

using namespace testing::ext;
using namespace std::chrono_literals;
using namespace OHOS::AppExecFwk;

namespace OHOS {
namespace {
const int32_t DATA_SIZE = 100;
}
class BmsBundleAgingMgrTest : public testing::Test {
public:
    BmsBundleAgingMgrTest();
    ~BmsBundleAgingMgrTest();
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

private:

};

BmsBundleAgingMgrTest::BmsBundleAgingMgrTest()
{}

BmsBundleAgingMgrTest::~BmsBundleAgingMgrTest()
{}

void BmsBundleAgingMgrTest::SetUpTestCase()
{}

void BmsBundleAgingMgrTest::TearDownTestCase()
{}

void BmsBundleAgingMgrTest::SetUp()
{}

void BmsBundleAgingMgrTest::TearDown()
{}

/**
 * @tc.number: AgingHandlerChainTest_0001
 * Function: AddHandler
 * @tc.name: test AddHandler
 * @tc.desc: AddHandler
 */
HWTEST_F(BmsBundleAgingMgrTest, AgingHandlerChainTest_0001, Function | SmallTest | Level0)
{
    AgingHandlerChain agingHandlerChain;
    agingHandlerChain.AddHandler(nullptr);
    EXPECT_TRUE(agingHandlerChain.handlers_.empty());
}

/**
 * @tc.number: AgingHandlerChainTest_0002
 * Function: Process
 * @tc.name: test Process
 * @tc.desc: Process
 */
HWTEST_F(BmsBundleAgingMgrTest, AgingHandlerChainTest_0002, Function | SmallTest | Level0)
{
    AgingHandlerChain agingHandlerChain;
    agingHandlerChain.AddHandler(std::make_shared<Over30DaysUnusedBundleAgingHandler>());
    agingHandlerChain.AddHandler(std::make_shared<Over20DaysUnusedBundleAgingHandler>());
    agingHandlerChain.AddHandler(std::make_shared<Over10DaysUnusedBundleAgingHandler>());
    agingHandlerChain.AddHandler(std::make_shared<BundleDataSizeAgingHandler>());
    EXPECT_TRUE(agingHandlerChain.handlers_.empty());

    AgingRequest agingRequest;
    bool ret = agingHandlerChain.Process(agingRequest);
    EXPECT_TRUE(ret);
    int64_t totalDataBytesThreshold = agingRequest.GetTotalDataBytesThreshold();
    if (totalDataBytesThreshold <= 0) {
        return;
    }

    int64_t totalDataBytes = totalDataBytesThreshold + DATA_SIZE;
    agingRequest.SetTotalDataBytes(totalDataBytes);
    ret = agingHandlerChain.Process(agingRequest);
    EXPECT_FALSE(ret);
}

/**
 * @tc.number: BmsBundleAgingMgrTest_0002
 * Function: IsModuleRemovable
 * @tc.name: test IsModuleRemovable
 * @tc.require: issueI5MZ7R
 * @tc.desc: bundleName does not exist
 */
HWTEST_F(BmsBundleAgingMgrTest, BmsBundleAgingMgrTest_0001, Function | SmallTest | Level0)
{
}
} // OHOS