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

#include "default_app_data.h"

#include "app_log_wrapper.h"
#include "appexecfwk_errors.h"
#include "nlohmann/json.hpp"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string INFOS = "infos";
}

void DefaultAppData::ToJson() const
{
    APP_LOGD("DefaultAppData ToJson begin.");
    jsonObject[INFOS] = infos;
}

int32_t DefaultAppData::FromJson(const nlohmann::json &jsonObject)
{
    APP_LOGD("DefaultAppData FromJson begin.");
    const auto& jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<std::map<std::string, Element>>(jsonObject,
        jsonObjectEnd,
        INFOS,
        infos,
        JsonType::OBJECT,
        true,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("DefaultAppData FromJson failed, error code : %{public}d", parseResult);
    }
}

}
}
#endif
