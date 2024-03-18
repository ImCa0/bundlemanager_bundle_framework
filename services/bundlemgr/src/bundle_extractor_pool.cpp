/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "bundle_extractor_pool.h"

#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
BundleExtractorPool::BundleExtractorPool(const std::vector<std::string> &paths)
{
    std::lock_guard<std::mutex> guard(mutex_);
    for (const auto &path : paths) {
        std::shared_ptr<BundleExtractor> bundleExtractor = std::make_shared<BundleExtractor>(path);
        if (!bundleExtractor->Init()) {
            APP_LOGE("BundleExtractor init failed, path : %{private}s", path.c_str());
            continue;
        }
        bundleExtractors_.emplace(path, bundleExtractor);
    }
}

std::shared_ptr<BundleExtractor> BundleExtractorPool::Get(const std::string &path)
{
    if (path.empty()) {
        APP_LOGE("path empty");
        return nullptr;
    }
    std::lock_guard<std::mutex> guard(mutex_);
    auto item = bundleExtractors_.find(path);
    if (item != bundleExtractors_.end()) {
        return item->second;
    }
    std::shared_ptr<BundleExtractor> bundleExtractor = std::make_shared<BundleExtractor>(path);
    if (!bundleExtractor->Init()) {
        APP_LOGE("BundleExtractor init failed, path : %{private}s", path.c_str());
        return nullptr;
    }
    bundleExtractors_.emplace(path, bundleExtractor);
    return bundleExtractor;
}
}  // namespace AppExecFwk
}  // namespace OHOS