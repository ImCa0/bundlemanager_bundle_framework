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

#ifndef OHOS_APPEXECFWK_FA_SERVICE_STATUS_CALLBACK_PROXY_H
#define OHOS_APPEXECFWK_FA_SERVICE_STATUS_CALLBACK_PROXY_H

#include <string>

#include <iremote_broker.h>
#include <iremote_object.h>
#include <iremote_proxy.h>

#include "fa_service_status_callback_interface.h"

namespace OHOS {
namespace AppExecFwk {
/**
 * interface for FAServiceStatusCallbackProxy.
 */
class FAServiceStatusCallbackProxy : public IRemoteProxy<IFAServiceStatusCallback> {
public:
    explicit FAServiceStatusCallbackProxy(const sptr<IRemoteObject>& impl);

    /**
     * @brief OnRemoteInstallFinished, Download hap is complete.
     * 
     * @param installResult 
     */

    void OnRemoteInstallFinished(std::string installResult) override;


private:
    void SendRequestCommon(int32_t errcode);

private:
    static inline BrokerDelegator<FAServiceStatusCallbackProxy> delegator_;
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // OHOS_APPEXECFWK_FA_SERVICE_STATUS_CALLBACK_PROXY_H
