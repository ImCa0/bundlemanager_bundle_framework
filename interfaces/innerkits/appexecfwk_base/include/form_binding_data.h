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

#ifndef FOUNDATION_APPEXECFWK_OHOS_FORM_BINDING_DATA_H
#define FOUNDATION_APPEXECFWK_OHOS_FORM_BINDING_DATA_H

#include "ashmem.h"
#include "parcel.h"
#include "json/json.h"

namespace OHOS {
namespace AppExecFwk {

class FormBindingData final : public Parcelable {
public:
    static const int32_t IMAGE_DATA_STATE_REMOVED = -1;
    static const int32_t IMAGE_DATA_STATE_NO_OPERATION = 0;
    static const int32_t IMAGE_DATA_STATE_ADDED = 1;

    FormBindingData();
    FormBindingData(const std::string& data);
    FormBindingData(const Json::Value& data);
    ~FormBindingData() = default;

    void UpdateData(const Json::Value& data);
    std::string GetDataString() const;
    void MergeData(const Json::Value& addData);
    int GetImageDataState() const;
    void SetImageDataState(int imageDataState);
    std::map<std::string, std::pair<sptr<Ashmem>, int>> GetImageDataMap() const;
    void SetImageDataMap(const std::map<std::string, std::pair<sptr<Ashmem>, int>>& map);
    void AddImageData(const std::string& picName, std::byte* buffer);
    void RemoveImageData(const std::string& picName);
    virtual bool Marshalling(Parcel &parcel) const;
    static FormBindingData *Unmarshalling(Parcel &parcel);

private:
    Json::Value formBindingData_;
    int imageDataState_ = 0;
    std::map<std::string, std::byte*> rawImageMap_;
    std::map<std::string, std::pair<sptr<Ashmem>, int>> imageDataMap_;
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_OHOS_FORM_BINDING_DATA_H
