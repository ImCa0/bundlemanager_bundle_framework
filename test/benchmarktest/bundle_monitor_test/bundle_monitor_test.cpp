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

#include "bundle_monitor.h"

#include <benchmark/benchmark.h>

namespace OHOS {
namespace AppExecFwk {
class MonitorBundleStatusCallback : public IBundleStatusCallback {
        public:
            MonitorBundleStatusCallback() = default;
            explicit MonitorBundleStatusCallback(std::string code) : testCode_(code)
            {}
            ~MonitorBundleStatusCallback() = default;
            virtual void OnBundleStateChanged(const uint8_t installType, const int32_t resultCode, const std::string &resultMsg,
                const std::string &bundleName) override;
            virtual void OnBundleAdded(const std::string &bundleName, const int userId) override;
            virtual void OnBundleUpdated(const std::string &bundleName, const int userId) override;
            virtual void OnBundleRemoved(const std::string &bundleName, const int userId) override;
            virtual sptr<IRemoteObject> AsObject() override;

        private:
            std::string testCode_ {};
        };
        void MonitorBundleStatusCallback::OnBundleStateChanged(
        const uint8_t installType, const int32_t resultCode, const std::string &resultMsg, const std::string &bundleName)
        {
        }
        void MonitorBundleStatusCallback::OnBundleAdded(const std::string &bundleName, const int userId)
        {
        }

        void MonitorBundleStatusCallback::OnBundleUpdated(const std::string &bundleName, const int userId)
        {
        }

        void MonitorBundleStatusCallback::OnBundleRemoved(const std::string &bundleName, const int userId)
        {
        }

        sptr<IRemoteObject> MonitorBundleStatusCallback::AsObject()
        {
            return nullptr;
        }
    }
}

using namespace std;
using namespace OHOS;
using namespace OHOS::AppExecFwk;

namespace {
    /**
     * @tc.name: BenchmarkTestForSubscribe
     * @tc.desc: Testcase for testing 'Subscribe' function.
     * @tc.type: FUNC
     * @tc.require: Issue Number
     */
    static void BenchmarkTestForSubscribe(benchmark::State &state)
    {
        EventFwk::CommonEventSubscribeInfo subscribeInfo;
        BundleMonitor monitor(subscribeInfo);
        sptr<MonitorBundleStatusCallback> callback = new MonitorBundleStatusCallback();
        for (auto _ : state) {
            /* @tc.steps: step1.call Subscribe in loop */
            monitor.Subscribe(callback);
        }
    }

    /**
     * @tc.name: BenchmarkTestForUnSubscribe
     * @tc.desc: Testcase for testing 'UnSubscribe' function.
     * @tc.type: FUNC
     * @tc.require: Issue Number
     */
    static void BenchmarkTestForUnSubscribe(benchmark::State &state)
    {
        EventFwk::CommonEventSubscribeInfo subscribeInfo;
        BundleMonitor monitor(subscribeInfo);
        for (auto _ : state) {
            /* @tc.steps: step1.call UnSubscribe in loop */
            monitor.UnSubscribe();
        }
    }

    /**
     * @tc.name: BenchmarkTestForOnReceiveEvent
     * @tc.desc: Testcase for testing 'OnReceiveEvent' function.
     * @tc.type: FUNC
     * @tc.require: Issue Number
     */
    static void BenchmarkTestForOnReceiveEvent(benchmark::State &state)
    {
        EventFwk::CommonEventSubscribeInfo subscribeInfo;
        BundleMonitor monitor(subscribeInfo);
        std::string bundleName = "ohos.global.systemres";
        std::string abilityName = "ohos.global.systemres.MainAbility";
        int32_t uid = 100;
        OHOS::AAFwk::Want want;
        want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_ADDED);
        ElementName element;
        element.SetBundleName(bundleName);
        element.SetAbilityName(abilityName);
        want.SetElement(element);
        want.SetParam(Constants::UID, uid);
        EventFwk::CommonEventData eventData { want };
        for (auto _ : state) {
            /* @tc.steps: step1.call OnReceiveEvent in loop */
            monitor.OnReceiveEvent(eventData);
        }
    }

    BENCHMARK(BenchmarkTestForSubscribe)->Iterations(1000);
    BENCHMARK(BenchmarkTestForUnSubscribe)->Iterations(1000);
    BENCHMARK(BenchmarkTestForOnReceiveEvent)->Iterations(1000);
}

BENCHMARK_MAIN();