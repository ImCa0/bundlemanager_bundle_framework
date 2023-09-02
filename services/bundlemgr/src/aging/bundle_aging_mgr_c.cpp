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

#include "aging/bundle_aging_mgr_c.h"

#include "aging/bundle_aging_mgr.h"

static OHOS::AppExecFwk::BundleAgingMgr g_bundleAgingMgr;

void Start(int32_t type)
{
    g_bundleAgingMgr.Start(static_cast<OHOS::AppExecFwk::BundleAgingMgr::AgingTriggertype>(type));
}

void InitAgingtTimer()
{
    g_bundleAgingMgr.InitAgingtTimer();
}