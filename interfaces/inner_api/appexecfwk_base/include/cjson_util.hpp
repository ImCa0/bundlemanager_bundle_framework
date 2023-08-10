/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_BASE_INCLUDE_CJSON_UTIL_HPP
#define FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_BASE_INCLUDE_CJSON_UTIL_HPP

#include <string>
#include <map>

#include "cJson.h"
#include "appexecfwk_errors.h"
#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
constexpr uint8_t MAX_JSON_ELEMENT_LENGTH = 512;
#define PRINT_MISSING_LOG(propertyName)                                        \
    do {                                                                       \
        APP_LOGE("property :%{public}s is missing", propertyName);             \
    } while (0)

class CJsonUtil {
public:
    bool CheckElementLength(cJSON* json)
    {
        auto size = cJSON_GetArraySize(json);
        if (size > MAX_JSON_ELEMENT_LENGTH) {
            APP_LOGE("json element is overmuch, size is:%{public}d", size);
            return false;
        }
        return true;
    }

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::string& value, int32_t& parseResult, bool isNecessary)
    {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}

		if (valueJson->type == cJSON_String) {
			value = std::string(valueJson->valuestring);
		}
		else {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
	}

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::vector<std::string>& value, int32_t &parseResult, bool isNecessary)
    {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || !cJSON_IsArray(valueJson)) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
        if (!CheckElementLength(valueJson)) {
            APP_LOGE(check json size failed.);
            parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
        }

		int size = cJSON_GetArraySize(valueJson);
		for (int i = 0; i < size; i++) {
			cJSON* item = cJSON_GetArrayItem(valueJson, i);
			value.push_back(std::string(cJSON_GetStringValue(item)));
		}
		return;
	}

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::map<std::string, std::string>& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || !cJSON_IsObject(valueJson)) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		cJSON* node = valueJson->child;
		while (node != NULL) {
			value.emplace(std::string(node->string), std::string(cJSON_GetStringValue(node)));
			node = node->next;
		}
	}

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::map<std::string, std::vector<std::string>>& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || !cJSON_IsObject(valueJson)) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		cJSON* node = valueJson->child;
		while (node != NULL) {
			std::vector<std::string> infos;
			int size = cJSON_GetArraySize(node);
			for (int i = 0; i < size; i++) {
				infos.emplace_back(std::string(cJSON_GetStringValue(cJSON_GetArrayItem(node, i))));
			}
			value.emplace(std::string(node->string), infos);
			node = node->next;
		}
	}

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, bool& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || !cJSON_IsBool(valueJson)) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}

		value = cJSON_IsTrue(valueJson);
		return;
	}

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::vector<bool>& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || !cJSON_IsArray(valueJson)) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}

		value.clear();
		int size = cJSON_GetArraySize(valueJson);
		for (int index = 0; index < size; index++) {
			cJSON* curJson = cJSON_GetArrayItem(valueJson, index);
			if (!cJSON_IsBool(curJson)) {
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
				return;
			}
			bool curValue = cJSON_IsTrue(curJson);
			value.push_back(curValue);
		}
		return;
	}

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::map<std::string, bool>& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || !cJSON_IsObject(valueJson)) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		cJSON* node = valueJson->child;
		while (node != NULL) {
			value.emplace(std::string(node->string), cJSON_IsTrue(node));
			node = node->next;
		}
	}

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, int& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		if (valueJson->type == cJSON_Number) {
			value = valueJson->valueint;
		}
		else {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
	}

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::map<std::string, int>& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || !cJSON_IsObject(valueJson)) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		cJSON* node = valueJson->child;
		while (node != NULL) {
			value.emplace(std::string(node->string), static_cast<int>(cJSON_GetNumberValue(node)));
			node = node->next;
		}
	}

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::vector<int>& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		value.clear();
		int size = cJSON_GetArraySize(valueJson);
		for (int index = 0; index < size; index++) {
			cJSON* curJson = cJSON_GetArrayItem(valueJson, index);
			if (!cJSON_IsNumber(curJson)) {
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
				return;
			}
			int curValue = static_cast<int>(cJSON_GetNumberValue(curJson));
			value.push_back(curValue);
		}
	}

	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::map<std::string, std::vector<int>>& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || !cJSON_IsObject(valueJson)) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		cJSON* node = valueJson->child;
		while (node != NULL) {
			std::vector<int> infos;
			int size = cJSON_GetArraySize(node);
			for (int i = 0; i < size; i++) {
				infos.emplace_back(static_cast<int>(cJSON_GetNumberValue(cJSON_GetArrayItem(node, i))));
			}
			value.emplace(std::string(node->string), infos);
			node = node->next;
		}
	}

	template<typename T>
	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, T& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || valueJson->type != cJSON_Object) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		value.FromCJson(valueJson);
	}

	template<typename T>
	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::map<std::string, T>& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || !cJSON_IsObject(valueJson)) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		cJSON* node = valueJson->child;
		while (node != NULL) {
			T info;
			info.FromCJson(node);
			value.insert(std::make_pair(std::string(node->string), info));
			node = node->next;
		}
	}

	template<typename T>
	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::vector<T>& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || valueJson->type != cJSON_Array) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		value.clear();
		int size = cJSON_GetArraySize(valueJson);
		for (int index = 0; index < size; index++) {
			cJSON* curJson = cJSON_GetArrayItem(valueJson, index);
			if (!cJSON_IsObject(curJson)) {
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
				return;
			}
			T curValue;
			curValue.FromCJson(curJson);
			value.push_back(curValue);
		}
	}

	template<typename T>
	static void GetValueIfFindKey(const cJSON* const json, const std::string& keyName, std::map<std::string, std::vector<T>>& value, int32_t &parseResult, bool isNecessary) {
		if (!cJSON_HasObjectItem(json, keyName.c_str())) {
			if (isNecessary) {
                PRINT_MISSING_LOG(keyName.c_str());
				parseResult = ERR_APPEXECFWK_PARSE_PROFILE_MISSING_PROP;
			}
			return;
		}

		cJSON* valueJson = cJSON_GetObjectItemCaseSensitive(json, keyName.c_str());
		if (!valueJson || !cJSON_IsObject(valueJson)) {
			parseResult = ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
			return;
		}
		cJSON* node = valueJson->child;
		while (node != NULL) {
			std::vector<T> infos;
			int size = cJSON_GetArraySize(node);
			for (int i = 0; i < size; i++) {
				T info;
				info.FromCJson(cJSON_GetArrayItem(node, i));
				infos.emplace_back(info);
			}
			value.insert(std::make_pair(std::string(node->string), infos));
			node = node->next;
		}
	}

	static void ToCJSON(cJSON* const json, const std::string &keyName, const std::string& value, bool& result) {
		if (cJSON_IsInvalid(json) || !cJSON_AddItemToObject(json, keyName.c_str(), cJSON_CreateString(value.c_str()))) {
			result = false;
			return;
		}
	}

	static void ToCJSON(cJSON* const json, const std::string& keyName, const std::map<std::string, std::string>& inputMap, bool& result) {
		if (cJSON_IsInvalid(json)) {
			result = false;
			return;
		}
		cJSON* jsonObject = cJSON_CreateObject();
		for (const auto& pair : inputMap) {
			cJSON* valueItem = cJSON_CreateString(pair.second.c_str());
			if (!cJSON_AddItemToObject(jsonObject, pair.first.c_str(), valueItem)) {
				result = false;
				return;
			}
		}
		if (!cJSON_AddItemToObject(json, keyName.c_str(), jsonObject)) {
			result = false;
			return;
		}
	}

	static void ToCJSON(cJSON* const json, const std::string& keyName, const std::map<std::string, std::vector<std::string>>& inputMap, bool& result) {
		if (cJSON_IsInvalid(json)) {
			result = false;
			return;
		}
		cJSON* jsonObject = cJSON_CreateObject();
		for (const auto& pair : inputMap) {
			cJSON* valueItem = cJSON_CreateArray();
			for (const auto& cur : pair.second) {
				cJSON_AddItemToArray(valueItem, cJSON_CreateString(cur.c_str()));
			}
			if (!cJSON_AddItemToObject(jsonObject, pair.first.c_str(), valueItem)) {
				result = false;
				return;
			}
		}
		if (!cJSON_AddItemToObject(json, keyName.c_str(), jsonObject)) {
			result = false;
			return;
		}
	}

	static void ToCJSON(cJSON* const json, const std::string& keyName, const bool &value, bool& result) {
		if (cJSON_IsInvalid(json) || !cJSON_AddItemToObject(json, keyName.c_str(), cJSON_CreateBool(value))) {
			result = false;
			return;
		}
	}

	static void ToCJSON(cJSON* const json, const std::string& keyName, const int &value, bool& result) {
		if (cJSON_IsInvalid(json) || !cJSON_AddItemToObject(json, keyName.c_str(), cJSON_CreateNumber(value))) {
			result = false;
			return;
		}
	}

	static void ToCJSON(cJSON* const json, const std::string& keyName, const std::map<std::string, int>& inputMap, bool& result) {
		if (cJSON_IsInvalid(json)) {
			result = false;
			return;
		}
		cJSON* jsonObject = cJSON_CreateObject();
		for (const auto& pair : inputMap) {
			cJSON* valueItem = cJSON_CreateNumber(pair.second);
			if (!cJSON_AddItemToObject(jsonObject, pair.first.c_str(), valueItem)) {
				result = false;
				return;
			}
		}
		if (!cJSON_AddItemToObject(json, keyName.c_str(), jsonObject)) {
			result = false;
			return;
		}
	}

	static void ToCJSON(cJSON* const json, const std::string& keyName, const std::vector<std::string>& value, bool& result) {
		if (cJSON_IsInvalid(json)) {
			result = false;
			return;
		}
		cJSON* value_json = cJSON_CreateArray();
		for (const std::string& str : value) {
			if (!cJSON_AddItemToArray(value_json, cJSON_CreateString(str.c_str()))) {
				result = false;
				return;
			}
		}
		if (!cJSON_AddItemToObject(json, keyName.c_str(), value_json)) {
			result = false;
			return;
		}
	}

	template<typename T>
	static void ToCJSON(cJSON* const json, const std::string& keyName, const T& value, bool& result) {
		if (cJSON_IsInvalid(json) || !cJSON_AddItemToObject(json, keyName.c_str(), value.ToCJson())) {
			result = false;
			return;
		}
	}

	template<typename T>
	static void ToCJSON(cJSON* const json, const std::string& keyName, const std::vector<T>& value, bool& result) {
		if (cJSON_IsInvalid(json)) {
			result = false;
			return;
		}
		cJSON* value_json = cJSON_CreateArray();
		for (const std::string& str : value) {
			if (!cJSON_AddItemToArray(value_json, cJSON_CreateString(str.c_str()))) {
				result = false;
				return;
			}
		}
		if (!cJSON_AddItemToObject(json, keyName.c_str(), value_json)) {
			result = false;
			return;
		}
	}

	template<typename T>
	static void ToCJSON(cJSON* const json, const std::string& keyName, const std::map<std::string,T>& inputMap, bool& result) {
		if (cJSON_IsInvalid(json)) {
			result = false;
			return;
		}
		cJSON* jsonObject = cJSON_CreateObject();

		for (const auto& pair : inputMap) {
			if (!cJSON_AddItemToObject(jsonObject, pair.first.c_str(), pair.second.ToCJson())) {
				result = false;
				return;
			}
		}
		if (!cJSON_AddItemToObject(json, keyName.c_str(), jsonObject)) {
			result = false;
			return;
		}
	}

	template<typename T>
	static void ToCJSON(cJSON* const json, const std::string& keyName, const std::map<std::string, std::vector<T>>& inputMap, bool& result) {
		if (cJSON_IsInvalid(json)) {
			result = false;
			return;
		}
		cJSON* jsonObject = cJSON_CreateObject();

		for (const auto& pair : inputMap) {
			cJSON* value_json = cJSON_CreateArray();
			for (const auto& info : pair.second) {
				if (!cJSON_AddItemToArray(value_json, info.ToCJson())) {
					result = false;
					return;
				}
			}
			if (!cJSON_AddItemToObject(jsonObject, pair.first.c_str(), value_json)) {
				result = false;
				return;
			}
		}
		if (!cJSON_AddItemToObject(json, keyName.c_str(), jsonObject)) {
			result = false;
			return;
		}
	}
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_BASE_INCLUDE_CJSON_UTIL_HPP