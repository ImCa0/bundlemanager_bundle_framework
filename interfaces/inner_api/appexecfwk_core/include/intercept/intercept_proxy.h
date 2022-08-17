/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_INTERCEPT_PROXY_H
#define FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_INTERCEPT_PROXY_H

#include "intercept_interface.h"
#include "iremote_proxy.h"
#include "want.h"

namespace OHOS {
namespace AppExecFwk {
class InterceptProxy : public IRemoteProxy<IIntercept> {
public:
    explicit InterceptProxy(const sptr<IRemoteObject>& object);
    virtual ~InterceptProxy();

    virtual bool GetDisposedStatus(const std::string& appId, Want& disposedWant) override;
    virtual bool SetDisposedStatus(const std::string& appId, const Want& disposedWant) override;
    virtual bool DeleteDisposedStatus(const std::string& addId) override;
};
}
}
#endif