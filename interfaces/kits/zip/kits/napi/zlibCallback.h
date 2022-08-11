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
#ifndef OHOS_APPEXECFWK_ZLIB_CALLBACK_H
#define OHOS_APPEXECFWK_ZLIB_CALLBACK_H
#include <future>
#include <uv.h>

#include "napi/native_api.h"
#include "napi/native_node_api.h"

namespace OHOS {
namespace AppExecFwk {
namespace LIBZIP {
class ZlibCallback {
public:
    explicit ZlibCallback(int32_t err);
    virtual ~ZlibCallback();

    void OnZlibUnzlibFinished(int32_t err);
    
    int32_t GetErr() const
    {
        return err_;
    }
    uv_sem_t uvSem_;
private:
    int32_t err_;
};
}
}
}

#endif  // OHOS_APPEXECFWK_ZLIB_CALLBACK_H