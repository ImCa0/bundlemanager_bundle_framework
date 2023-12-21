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

#include "mock_native_token.h"

namespace OHOS {
namespace AppExecFwk {
void MockNativeToken::SetNativeToken(bool flag)
{
    if (flag) {
        uint64_t tokenId;
        const char* perms[] = {
            "ohos.permission.GET_BUNDLE_INFO_PRIVILEGED",
            "ohos.permission.GET_INSTALLED_BUNDLE_LIST",
            "ohos.permission.LISTEN_BUNDLE_CHANGE",
            "ohos.permission.REMOVE_CACHE_FILES"
        };

        NativeTokenInfoParams infoInstance = {
            .dcapsNum = 0,
            .permsNum = static_cast<int32_t>(sizeof(perms)/sizeof(perms[0])),
            .aclsNum = 0,
            .dcaps = nullptr,
            .perms = perms,
            .acls = nullptr,
            .aplStr = "system_core",
        };

        infoInstance.processName = "SetUpTestCase";
        tokenId = GetAccessTokenId(&infoInstance);
        SetSelfTokenID(tokenId);
    } else {
        uint64_t tokenId;
        NativeTokenInfoParams infoInstance = {
            .dcapsNum = 0,
            .permsNum = 0,
            .aclsNum = 0,
            .dcaps = nullptr,
            .perms = nullptr,
            .acls = nullptr,
            .aplStr = "system_core",
        };

        infoInstance.processName = "SetUpTestCase";
        tokenId = GetAccessTokenId(&infoInstance);
        SetSelfTokenID(tokenId);
    }
}
}  // namespace AppExecFwk
}  // namespace OHOS