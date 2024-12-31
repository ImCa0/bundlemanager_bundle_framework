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

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#define private public
#include "bundle_stream_installer_host_impl.h"
#include "bundle_mgr_service.h"
#undef private
#include "bundle_service_constants.h"
#include "status_receiver_host.h"
using namespace OHOS;
using namespace testing::ext;
using namespace AppExecFwk;

namespace OHOS {
namespace {
const std::string BUNDLE_NAME = "bundlename";
const std::string FILE_NAME = "fileName";
const std::string ILLEGAL_PATH_FIELD = "../";
const uint32_t INDEX = 1;

class bundle_stream_installer_host_impl_test : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
    std::shared_ptr<AppExecFwk::BundleStreamInstallerHostImpl> bundleStreamInstaller_;
};

void bundle_stream_installer_host_impl_test::SetUpTestCase()
{
}

void bundle_stream_installer_host_impl_test::TearDownTestCase()
{
}

void bundle_stream_installer_host_impl_test::SetUp()
{
}

void bundle_stream_installer_host_impl_test::TearDown()
{
}

class MOCKStatusReceiver : public StatusReceiverHost
{
public:
    virtual void OnStatusNotify(const int32_t progress) override {};
    virtual void OnFinished(const int32_t resultCode, [[maybe_unused]] const std::string &resultMsg) override {};
};

/**
 * @tc.number: test_GetInstallerId_0100
 * @tc.name: test the GetInstallerId ID.
 * @tc.desc: test the GetInstallerId ID will be correct.
 */
HWTEST_F(bundle_stream_installer_host_impl_test, test_GetInstallerId_0100, Function | SmallTest | Level2)
{
    uint32_t installerId = 1;
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(1, 1);
    bundleStreamInstaller_->SetInstallerId(installerId);
    uint32_t result = bundleStreamInstaller_->GetInstallerId();
    EXPECT_EQ(installerId, result);
}

/**
 * @tc.number: test_CreateStream_0100
 * @tc.name: test the CreateStream is successful.
 * @tc.desc: create stream by install_file's haps
 */
HWTEST_F(bundle_stream_installer_host_impl_test, test_CreateStream_0100, Function | SmallTest | Level2)
{
    std::string fileName = "/data/entry-default-signed.hap";
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    int32_t state = bundleStreamInstaller_->CreateStream(fileName);
    EXPECT_TRUE(state > 0);
}

/**
 * @tc.number: test_CreatePgoFileStream_0100
 * @tc.name: test BundleStreamInstallerHostImpl
 * @tc.desc: 1. test CreatePgoFileStream_0100
 */
HWTEST_F(bundle_stream_installer_host_impl_test, test_CreatePgoFileStream_0100, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    auto state = bundleStreamInstaller_->CreatePgoFileStream("", FILE_NAME);
    EXPECT_EQ(state, Constants::DEFAULT_STREAM_FD);
    state = bundleStreamInstaller_->CreatePgoFileStream(BUNDLE_NAME, "");
    EXPECT_EQ(state, Constants::DEFAULT_STREAM_FD);
    state = bundleStreamInstaller_->CreatePgoFileStream(BUNDLE_NAME, FILE_NAME);
    EXPECT_EQ(state, Constants::DEFAULT_STREAM_FD);
}

/**
 * @tc.number: test_Init_0100
 * @tc.name:  Init
 * @tc.desc: 1. test Init
 */
HWTEST_F(bundle_stream_installer_host_impl_test, test_Init_0100, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    InstallParam installParam;
    installParam.sharedBundleDirPaths.push_back(BUNDLE_NAME);
    std::vector<std::string> originHapPaths;
    bundleStreamInstaller_->installParam_.sharedBundleDirPaths.clear();
    bundleStreamInstaller_->Init(installParam, nullptr, originHapPaths);
    EXPECT_FALSE(bundleStreamInstaller_->installParam_.sharedBundleDirPaths.empty());
}

/**
 * @tc.number: CreateStream_0200
 * @tc.name:  CreateStream
 * @tc.desc: 1. test CreateStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreateStream_0200, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    auto ret = bundleStreamInstaller_->CreateStream("");
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreateStream_0300
 * @tc.name:  CreateStream
 * @tc.desc: 1. test CreateStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreateStream_0300, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    auto ret = bundleStreamInstaller_->CreateStream(FILE_NAME);
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreateSignatureFileStream_0100
 * @tc.name:  CreateSignatureFileStream
 * @tc.desc: 1. test CreateSignatureFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreateSignatureFileStream_0100, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(1, 1);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    auto ret = bundleStreamInstaller_->CreateSignatureFileStream(BUNDLE_NAME, FILE_NAME);
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreateSignatureFileStream_0200
 * @tc.name:  CreateSignatureFileStream
 * @tc.desc: 1. test CreateSignatureFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreateSignatureFileStream_0200, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    bundleStreamInstaller_->installParam_.verifyCodeParams.clear();
    std::string filename = FILE_NAME + ServiceConstants::CODE_SIGNATURE_FILE_SUFFIX;
    auto ret = bundleStreamInstaller_->CreateSignatureFileStream(BUNDLE_NAME, filename);
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreateSignatureFileStream_0300
 * @tc.name:  CreateSignatureFileStream
 * @tc.desc: 1. test CreateSignatureFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreateSignatureFileStream_0300, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    std::string filename = ILLEGAL_PATH_FIELD + FILE_NAME + ServiceConstants::CODE_SIGNATURE_FILE_SUFFIX;
    bundleStreamInstaller_->installParam_.verifyCodeParams[BUNDLE_NAME] = filename;
    auto ret = bundleStreamInstaller_->CreateSignatureFileStream(BUNDLE_NAME, filename);
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreateSignatureFileStream_0400
 * @tc.name:  CreateSignatureFileStream
 * @tc.desc: 1. test CreateSignatureFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreateSignatureFileStream_0400, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    bundleStreamInstaller_->streamFdVec_.clear();
    std::string filename = FILE_NAME + ServiceConstants::CODE_SIGNATURE_FILE_SUFFIX;
    bundleStreamInstaller_->installParam_.verifyCodeParams[BUNDLE_NAME] = filename;
    auto ret = bundleStreamInstaller_->CreateSignatureFileStream(BUNDLE_NAME, filename);
    EXPECT_FALSE(bundleStreamInstaller_->streamFdVec_.empty());
}

/**
 * @tc.number: CreateSharedBundleStream_0100
 * @tc.name:  CreateSharedBundleStream
 * @tc.desc: 1. test CreateSharedBundleStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreateSharedBundleStream_0100, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    auto ret = bundleStreamInstaller_->CreateSharedBundleStream(FILE_NAME, INDEX);
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreateSharedBundleStream_0200
 * @tc.name:  CreateSharedBundleStream
 * @tc.desc: 1. test CreateSharedBundleStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreateSharedBundleStream_0200, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    std::string filename = ILLEGAL_PATH_FIELD + FILE_NAME + ServiceConstants::INSTALL_FILE_SUFFIX;
    auto ret = bundleStreamInstaller_->CreateSharedBundleStream(filename, INDEX);
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreateSharedBundleStream_0300
 * @tc.name:  CreateSharedBundleStream
 * @tc.desc: 1. test CreateSharedBundleStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreateSharedBundleStream_0300, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    bundleStreamInstaller_->installParam_.sharedBundleDirPaths.clear();
    std::string filename = FILE_NAME + ServiceConstants::INSTALL_FILE_SUFFIX;
    auto ret = bundleStreamInstaller_->CreateSharedBundleStream(filename, INDEX);
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreateSharedBundleStream_0400
 * @tc.name:  CreateSharedBundleStream
 * @tc.desc: 1. test CreateSharedBundleStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreateSharedBundleStream_0400, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    bundleStreamInstaller_->streamFdVec_.clear();
    bundleStreamInstaller_->installParam_.sharedBundleDirPaths.push_back(BUNDLE_NAME);
    std::string filename = FILE_NAME + ServiceConstants::INSTALL_FILE_SUFFIX;
    auto ret = bundleStreamInstaller_->CreateSharedBundleStream(filename, 0);
    EXPECT_FALSE(bundleStreamInstaller_->streamFdVec_.empty());
}

/**
 * @tc.number: CreatePgoFileStream_0100
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreatePgoFileStream_0100, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    auto ret = bundleStreamInstaller_->CreatePgoFileStream("", "");
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreatePgoFileStream_0200
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreatePgoFileStream_0200, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    auto ret = bundleStreamInstaller_->CreatePgoFileStream(BUNDLE_NAME, "");
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreatePgoFileStream_0300
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreatePgoFileStream_0300, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(1, 1);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    auto ret = bundleStreamInstaller_->CreatePgoFileStream(BUNDLE_NAME, FILE_NAME);
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreatePgoFileStream_0400
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreatePgoFileStream_0400, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    auto ret = bundleStreamInstaller_->CreatePgoFileStream(BUNDLE_NAME, FILE_NAME);
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreatePgoFileStream_0500
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreatePgoFileStream_0500, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    std::string filename = ILLEGAL_PATH_FIELD + FILE_NAME + ServiceConstants::PGO_FILE_SUFFIX;
    auto ret = bundleStreamInstaller_->CreatePgoFileStream(BUNDLE_NAME, filename);
    EXPECT_EQ(Constants::DEFAULT_STREAM_FD, ret);
}

/**
 * @tc.number: CreatePgoFileStream_0600
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, CreatePgoFileStream_0600, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    bundleStreamInstaller_->streamFdVec_.clear();
    std::string filename = FILE_NAME + ServiceConstants::PGO_FILE_SUFFIX;
    auto ret = bundleStreamInstaller_->CreatePgoFileStream(BUNDLE_NAME, filename);
    EXPECT_FALSE(bundleStreamInstaller_->streamFdVec_.empty());
}

/**
 * @tc.number: Install_0100
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, Install_0100, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    bundleStreamInstaller_->receiver_ = new (std::nothrow) MOCKStatusReceiver();
    auto mgr = DelayedSingleton<BundleMgrService>::GetInstance();
    ASSERT_NE(mgr, nullptr);
    mgr->installer_ = nullptr;
    auto ret = bundleStreamInstaller_->Install();
    EXPECT_FALSE(ret);
}

/**
 * @tc.number: Install_0200
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, Install_0200, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    bundleStreamInstaller_->receiver_ = new (std::nothrow) MOCKStatusReceiver();
    DelayedSingleton<BundleMgrService>::GetInstance()->InitBundleInstaller();
    bundleStreamInstaller_->installParam_.parameters[AppExecFwk::InstallParam::RENAME_INSTALL_KEY] =
        AppExecFwk::InstallParam::RENAME_INSTALL_ENABLE_VALUE;
    auto ret = bundleStreamInstaller_->Install();
    EXPECT_TRUE(ret);
}

/**
 * @tc.number: Install_0300
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, Install_0300, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    bundleStreamInstaller_->receiver_ = new (std::nothrow) MOCKStatusReceiver();
    bundleStreamInstaller_->isInstallSharedBundlesOnly_ = false;
    auto ret = bundleStreamInstaller_->Install();
    EXPECT_TRUE(ret);
}

/**
 * @tc.number: Install_0400
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, Install_0400, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    bundleStreamInstaller_->receiver_ = new (std::nothrow) MOCKStatusReceiver();
    bundleStreamInstaller_->installParam_.isSelfUpdate = true;
    auto ret = bundleStreamInstaller_->Install();
    EXPECT_TRUE(ret);
}

/**
 * @tc.number: Install_0500
 * @tc.name:  CreatePgoFileStream
 * @tc.desc: 1. test CreatePgoFileStream
 */
HWTEST_F(bundle_stream_installer_host_impl_test, Install_0500, Function | SmallTest | Level0)
{
    bundleStreamInstaller_ = std::make_shared<BundleStreamInstallerHostImpl>(0, 0);
    ASSERT_NE(bundleStreamInstaller_, nullptr);
    bundleStreamInstaller_->receiver_ = new (std::nothrow) MOCKStatusReceiver();
    auto installer = DelayedSingleton<BundleMgrService>::GetInstance()->GetBundleInstaller();
    ASSERT_NE(installer, nullptr);
    installer->manager_ = nullptr;
    bundleStreamInstaller_->installParam_.isSelfUpdate = true;
    auto ret = bundleStreamInstaller_->Install();
    EXPECT_FALSE(ret);
}
}
}