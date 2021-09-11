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

#include "form_binding_data.h"

namespace OHOS {
namespace AppExecFwk {

FormBindingData::FormBindingData()
{
}

FormBindingData::FormBindingData(const std::string& data)
{
    Json::Value value;
    Json::String err;
    Json::CharReaderBuilder reader;
    std::unique_ptr<Json::CharReader>const jsonRead(reader.newCharReader());
    jsonRead->parse(data.c_str(), data.c_str() + data.length(), &value, &err);
    formBindingData_ = value;
}

FormBindingData::FormBindingData(const Json::Value& data)
{
    formBindingData_ = data;
}

void FormBindingData::UpdateData(const Json::Value& data)
{
    formBindingData_ = data;
}

std::string FormBindingData::GetDataString() const
{
    Json::StreamWriterBuilder writerBuilder;
    std::unique_ptr<Json::StreamWriter> jsonWrite(writerBuilder.newStreamWriter());
    std::ostringstream ss;
    jsonWrite->write(formBindingData_, &ss);
    return ss.str();
}

void FormBindingData::MergeData(const Json::Value& addData)
{
    formBindingData_ = formBindingData_.append(addData);
}

int FormBindingData::GetImageDataState() const
{
    return imageDataState_;
}

void FormBindingData::SetImageDataState(int imageDataState)
{
    imageDataState_ = imageDataState;
}

std::map<std::string, std::pair<sptr<Ashmem>, int>> FormBindingData::GetImageDataMap() const
{
    return imageDataMap_;
}

void FormBindingData::SetImageDataMap(const std::map<std::string, std::pair<sptr<Ashmem>, int>>& map)
{
    imageDataMap_ = map;
}

void FormBindingData::AddImageData(const std::string& picName, std::byte* buffer)
{
    if (picName.empty() || buffer == nullptr) {
        return;
    }
    rawImageMap_[picName] = buffer;
}

void FormBindingData::RemoveImageData(const std::string& picName)
{
    rawImageMap_.erase(picName);
}

bool FormBindingData::Marshalling(Parcel &parcel) const
{
    return false;
}

FormBindingData* FormBindingData::Unmarshalling(Parcel &parcel)
{
    return nullptr;
}

}  // namespace AppExecFwk
}  // namespace OHOS
