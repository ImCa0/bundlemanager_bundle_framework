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

#include "business_error.h"

#include <sstream>
#include <unordered_map>

#include "bundle_errors.h"
namespace OHOS {
namespace AppExecFwk {
namespace {
constexpr const char* ERR_MSG_INVALID_USER_ID = "The specified user id was not found.";
constexpr const char* ERR_MSG_BUNDLE_NOT_EXIST = "The specified bundle name was not found.";
constexpr const char* ERR_MSG_MODULE_NOT_EXIST = "The specified module name was not found.";
constexpr const char* ERR_MSG_ABILITY_NOT_EXIST = "The specified ability name was not found.";
constexpr const char* ERR_MSG_PERMISSION_NOT_EXIST = "The specified permission was not found.";
constexpr const char* ERR_MSG_BUNDLE_SERVICE_EXCEPTION = "";
constexpr const char* ERR_MSG_PARAM_CHECK_ERROR = "BusinessError 401: Parameter error.";
constexpr const char* ERR_MSG_PERMISSION_DENIED_ERROR = "BusinessError: 201: Permission denied. An attempt was made to";
constexpr const char* THE_TYPE_OF = "The type of ";
constexpr const char* MUST_BE = "must be ";
constexpr const char* FORBIDDEN_BY_PERMISSION = "forbidden by permission: ";
constexpr const char* TOO_FEW_ARGUMENTS = "Too few arguments, ";
constexpr const char* REQUIRED = "required ";
constexpr const char* COMMA = ", ";
constexpr const char* GOT = "got ";
static std::unordered_map<int32_t, const char*> errCodeToErrMsg = {
    {ERROR_INVALID_USER_ID, ERR_MSG_INVALID_USER_ID}, {ERROR_BUNDLE_NOT_EXIST, ERR_MSG_BUNDLE_NOT_EXIST},
    {ERROR_MODULE_NOT_EXIST, ERR_MSG_MODULE_NOT_EXIST}, {ERROR_ABILITY_NOT_EXIST, ERR_MSG_ABILITY_NOT_EXIST},
    {ERROR_PERMISSION_NOT_EXIST, ERR_MSG_PERMISSION_NOT_EXIST}, {ERROR_BUNDLE_SERVICE_EXCEPTION, ERR_MSG_BUNDLE_SERVICE_EXCEPTION}
};
}
napi_value BusinessError::CreateError(napi_env env, int32_t err, const std::string& msg)
{
    napi_value businessError = nullptr;
    napi_value errorCode = nullptr;
    NAPI_CALL(env, napi_create_int32(env, err, &errorCode));
    napi_value errorMessage = nullptr;
    NAPI_CALL(env, napi_create_string_utf8(env, msg.c_str(), NAPI_AUTO_LENGTH, &errorMessage));
    napi_create_error(env, nullptr, errorMessage, &businessError);
    napi_set_named_property(env, businessError, "code", errorCode);
    return businessError;
}

napi_value BusinessError::CreateError(napi_env env, int32_t err)
{
    auto msg = errCodeToErrMsg[err];
    return CreateError(env, err, msg);
}

napi_value BusinessError::CreateError(napi_env env, int32_t err,
    const std::string& msgPartOne, const std::string& msgPartTwo)
{
    auto msg = GenerateErrorMessage(err, msgPartOne, msgPartTwo);
    return CreateError(env, err, msg);
}

napi_value BusinessError::CreateError(napi_env env, int32_t err, size_t requiredArgc, size_t inputArgc)
{
    auto msg = GenerateTooFewArgumentMsg(requiredArgc, inputArgc);
    return CreateError(env, err, msg);
}

std::string BusinessError::GenerateTooFewArgumentMsg(size_t requiredArgc, size_t inputArgc)
{
    std::stringstream stringStream;
    stringStream << ERR_MSG_PARAM_CHECK_ERROR << TOO_FEW_ARGUMENTS << REQUIRED << requiredArgc << COMMA << GOT << inputArgc;
    return stringStream.str();
}

std::string BusinessError::GenerateErrorMessage(int32_t err, const std::string& msgPartOne, const std::string& msgPartTwo)
{
    std::stringstream stringStream;
    switch (err)
    {
    case ERROR_PERMISSION_DENIED_ERROR:
        stringStream << ERR_MSG_PERMISSION_DENIED_ERROR << THE_TYPE_OF << msgPartOne << MUST_BE << msgPartTwo;
        break;
    case ERROR_PARAM_CHECK_ERROR:
        stringStream << ERR_MSG_PARAM_CHECK_ERROR << msgPartOne << FORBIDDEN_BY_PERMISSION << msgPartTwo;
        break;
    default:
        stringStream << msgPartOne << " " << msgPartTwo;
        break;
    }
    return stringStream.str();
}
}
}