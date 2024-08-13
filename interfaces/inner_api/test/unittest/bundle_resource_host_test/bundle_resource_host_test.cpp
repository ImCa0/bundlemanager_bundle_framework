/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#define protected public

#include <gtest/gtest.h>
#include <vector>
#include <memory>

#include "bundle_resource_host.h"
#include "bundle_resource_interface.h"
#include "iremote_stub.h"
#include "ability_info.h"
#include "json_serializer.h"

using namespace testing::ext;

namespace OHOS {
namespace AppExecFwk {

class MockBundleResourceHostImpl : public BundleResourceHost {
public:
    MockBundleResourceHostImpl() = default;
    virtual ~MockBundleResourceHostImpl() = default;

    virtual ErrCode GetBundleResourceInfo(const std::string &bundleName, const uint32_t flags,
        BundleResourceInfo &bundleResourceInfo, const int32_t appIndex = 0) override
        {
            return ERR_OK;
        }

    virtual ErrCode GetLauncherAbilityResourceInfo(const std::string &bundleName, const uint32_t flags,
        std::vector<LauncherAbilityResourceInfo> &launcherAbilityResourceInfo, const int32_t appIndex = 0) override
        {
            return ERR_OK;
        }

    virtual ErrCode GetAllBundleResourceInfo(const uint32_t flags,
        std::vector<BundleResourceInfo> &bundleResourceInfos) override
        {
            BundleResourceInfo temp;
            bundleResourceInfos.push_back(temp);
            bundleResourceInfos.push_back(temp);
            return ERR_OK;
        }

    virtual ErrCode GetAllLauncherAbilityResourceInfo(const uint32_t flags,
        std::vector<LauncherAbilityResourceInfo> &launcherAbilityResourceInfos) override
        {
            LauncherAbilityResourceInfo temp;
            launcherAbilityResourceInfos.push_back(temp);
            launcherAbilityResourceInfos.push_back(temp);
            return ERR_OK;
        }
};

class BundleResourceHostTest : public testing::Test {
public:
    BundleResourceHostTest() = default;
    ~BundleResourceHostTest() = default;
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

private:
};

void BundleResourceHostTest::SetUpTestCase()
{}

void BundleResourceHostTest::TearDownTestCase()
{
}

void BundleResourceHostTest::SetUp()
{}

void BundleResourceHostTest::TearDown()
{
}

HWTEST_F(BundleResourceHostTest, GetBundleResourceInfo_0100, Function | SmallTest | Level0)
{
    GTEST_LOG_(INFO) << "GetBundleResourceInfo_0100 start";
    sptr<MockBundleResourceHostImpl> stub = new MockBundleResourceHostImpl();
    sptr<BundleResourceProxy> proxy = new BundleResourceProxy(stub->AsObject());
    BundleResourceInfo info;
    ErrCode ret = proxy->GetBundleResourceInfo("com.test.empty", 0, info, 1);
    GTEST_LOG_(INFO) << "GetBundleResourceInfo_0100 end, " << ret;
    ASSERT_EQ(ret, ERR_OK);
}

HWTEST_F(BundleResourceHostTest, GetLauncherAbilityResourceInfo_0100, Function | SmallTest | Level0)
{
    GTEST_LOG_(INFO) << "GetLauncherAbilityResourceInfo_0100 start";
    sptr<MockBundleResourceHostImpl> stub = new MockBundleResourceHostImpl();
    sptr<BundleResourceProxy> proxy = new BundleResourceProxy(stub->AsObject());
    std::vector<LauncherAbilityResourceInfo> info;
    ErrCode ret = proxy->GetLauncherAbilityResourceInfo("com.test.empty", 0, info, 1);
    GTEST_LOG_(INFO) << "GetLauncherAbilityResourceInfo_0100 end, " << ret;
    ASSERT_EQ(ret, ERR_OK);
}

HWTEST_F(BundleResourceHostTest, GetAllBundleResourceInfo_0100, Function | SmallTest | Level0)
{
    GTEST_LOG_(INFO) << "GetAllBundleResourceInfo_0100 start";
    sptr<MockBundleResourceHostImpl> stub = new MockBundleResourceHostImpl();
    sptr<BundleResourceProxy> proxy = new BundleResourceProxy(stub->AsObject());
    std::vector<BundleResourceInfo> info;
    ErrCode ret = proxy->GetAllBundleResourceInfo(0, info);
    GTEST_LOG_(INFO) << "GetAllBundleResourceInfo_0100 end, " << ret;
    ASSERT_EQ(ret, ERR_OK);
}

HWTEST_F(BundleResourceHostTest, GetAllLauncherAbilityResourceInfo_0100, Function | SmallTest | Level0)
{
    GTEST_LOG_(INFO) << "GetAllLauncherAbilityResourceInfo_0100 start";
    sptr<MockBundleResourceHostImpl> stub = new MockBundleResourceHostImpl();
    sptr<BundleResourceProxy> proxy = new BundleResourceProxy(stub->AsObject());
    std::vector<LauncherAbilityResourceInfo> info;
    ErrCode ret = proxy->GetAllLauncherAbilityResourceInfo(0, info);
    GTEST_LOG_(INFO) << "GetAllLauncherAbilityResourceInfo_0100 end, " << ret;
    ASSERT_EQ(ret, ERR_OK);
}

/**
 * @tc.number: ReadFromParcel_0001
 * @tc.name: ReadFromParcel_0001
 * @tc.desc: test AbilityInfo::ReadFromParcel(Parcel &parcel)
 */
HWTEST_F(BundleResourceHostTest, ReadFromParcel_0001, Function | SmallTest | Level1)
{
    AbilityInfo localAbilityInfo;
    Parcel parcel{};
    auto ret = localAbilityInfo.ReadFromParcel(parcel);
    ASSERT_EQ(ret, false);
}

/**
 * @tc.number: Unmarshalling_0001
 * @tc.name: Unmarshalling_0001
 * @tc.desc: test AbilityInfo::Unmarshalling(Parcel &parcel)
 */
HWTEST_F(BundleResourceHostTest, Unmarshalling_0001, Function | SmallTest | Level1)
{
    AbilityInfo localAbilityInfo;
    Parcel parcel{};

    auto ret = localAbilityInfo.Unmarshalling(parcel);
    ASSERT_EQ(ret, nullptr);
}

/**
 * @tc.number: Marshalling_0001
 * @tc.name: Marshalling_0001
 * @tc.desc: test AbilityInfo::Marshalling(Parcel &parcel)
 */
HWTEST_F(BundleResourceHostTest, Marshalling_0001, Function | SmallTest | Level1)
{
    AbilityInfo localAbilityInfo;
    Parcel parcel{};

    auto ret = localAbilityInfo.Marshalling(parcel);
    ASSERT_EQ(ret, true);
}

/**
 * @tc.number: Dump_0001
 * @tc.name: Dump_0001
 * @tc.desc: test AbilityInfo::Dump(std::string prefix, int fd)
 */
HWTEST_F(BundleResourceHostTest, Dump_0001, Function | SmallTest | Level1)
{
    AbilityInfo localAbilityInfo;
    std::string prefix = "localPrefix";
    int fd = -1;

    localAbilityInfo.Dump(prefix, fd);
    ASSERT_EQ(fd, -1);

    fd = 2;
    localAbilityInfo.Dump(prefix, fd);
    ASSERT_EQ(prefix, "localPrefix");
}

/**
 * @tc.number: ConvertToCompatiableAbilityInfo_0001
 * @tc.name: ConvertToCompatiableAbilityInfo_0001
 * @tc.desc: test AbilityInfo::ConvertToCompatiableAbilityInfo(CompatibleAbilityInfo& compatibleAbilityInfo)
 */
HWTEST_F(BundleResourceHostTest, ConvertToCompatiableAbilityInfo_0001, Function | SmallTest | Level1)
{
    AbilityInfo localAbilityInfo;
    localAbilityInfo.enabled = true;
    CompatibleAbilityInfo compatibleAbilityInfo{};

    localAbilityInfo.ConvertToCompatiableAbilityInfo(compatibleAbilityInfo);
    ASSERT_EQ(compatibleAbilityInfo.enabled, localAbilityInfo.enabled);
}
}
}