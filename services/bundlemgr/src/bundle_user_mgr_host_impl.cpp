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

#include "bundle_user_mgr_host_impl.h"

#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
void BundleUserMgrHostImpl::CreateNewUser(int32_t userId)
{
    APP_LOGD("CreateNewUser user(%{public}d).", userId);
}

void BundleUserMgrHostImpl::RemoveUser(int32_t userId)
{
    APP_LOGD("RemoveUser user(%{public}d) start.", userId);
}
}  // namespace AppExecFwk
}  // namespace OHOS
