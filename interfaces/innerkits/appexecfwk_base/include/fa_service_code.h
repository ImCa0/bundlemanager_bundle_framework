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
#ifndef FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_BASE_INCLUDE_FA_SERVICE_CODE_H
#define FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_BASE_INCLUDE_FA_SERVICE_CODE_H
namespace OHOS {
enum {
    FA_SERVICE_CONNECT_SILENT_INSTALL = 0,
    FA_SERVICE_CONNECT_UPGRADE_CHECK = 1,
    APPEXECFWK_MODULE_UPGRADE_INSTALL = 2,
};

enum {
    FREE_INSTALL_UNDEFINED_ERROR = -1,
    FREE_INSTALL_OK = 0,
    FREE_INSTALL_QUERY_ERROR = 1,
    FREE_INSTALL_INTERNET_ERROR = 2,
    FREE_INSTALL_SERVICE_ERROR = 3,
    FREE_INSTALL_INSTALL_ERROR = 4,
    FREE_INSTALL_TASK_BLOCK = 5,
    FREE_INSTALL_NOT_SUPPORT = 6,
    FREE_INSTALL_QUERY_ERROR_WITH_THIRD_PARTY = 7,
    FREE_INSTALL_PERMISSION_ERROR = 8,
    FREE_INSTALL_PARAM_ERROR = 9,
    FREE_INSTALL_DMS_ERROR = 10,
};

}
#endif  // FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_BASE_INCLUDE_FA_SERVICE_CODE_H