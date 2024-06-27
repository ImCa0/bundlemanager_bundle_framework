/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "default_app.h"
#include "../bundle_manager_ffi.h"
#include "../bundle_error.h"
#include "cj_common_ffi.h"

namespace OHOS {
namespace AppExecFwk {

static const std::unordered_map<std::string, std::string> TYPE_MAPPING = {
    {"Web Browser", "BROWSER"},
    {"Image Gallery", "IMAGE"},
    {"Audio Player", "AUDIO"},
    {"Video Player", "VIDEO"},
    {"PDF Viewer", "PDF"},
    {"Word Viewer", "WORD"},
    {"Excel Viewer", "EXCEL"},
    {"PPT Viewer", "PPT"}
};

static bool ParseType(std::string& result)
{
    if (TYPE_MAPPING.find(result) != TYPE_MAPPING.end()) {
        result = TYPE_MAPPING.at(result);
    }
    return true;
}

ErrCode ParamsProcessIsDefaultApplicationSync(std::string& type)
{
    if (!ParseType(type)) {
        LOGE("type %{public}s invalid", type.c_str());
        return ERROR_PARAM_CHECK_ERROR;
    }
    return SUCCESS_CODE;
}

extern "C" {
    RetDataBool FFiOHOSIsDefaultApplicationSync(std::string type)
    {
        LOGI("begin to FFiOHOSIsDefaultApplicationSync");
        RetDataBool nRet = {.code = -1, .data = false};
        bool isDefaultApp = false;
        std::string type;
        if (ParamsProcessIsDefaultApplicationSync(type) != SUCCESS_CODE) {
            return nRet;
        }

        auto defaultAppProxy = GetDefaultAppProxy();
        if (defaultAppProxy == nullptr) {
            nRet = ERROR_BUNDLE_SERVICE_EXCEPTION;
            return nRet;
        }

        ErrCode ret = defaultAppProxy->IsDefaultApplication(type, isDefaultApp);
        ret = CommonFunc::ConvertErrCode(ret);
        if (ret != SUCCESS_CODE) {
            LOGE("FFiOHOSIsDefaultApplicationSync failed: %{public}d", ret);
            nRet.code = ret;
            return nRet;
        }
        nRet.data = isDefaultApp;
        LODI("call FFiOHOSIsDefaultApplicationSync done.");
        return nRet;
    }
}

}
}