#ifndef INTERCEPTOR_H
#define INTERCEPTOR_H
#include <vector>

#include "napi/native_api.h"
#include "napi/native_common.h"
#include "napi/native_node_api.h"

#include "want.h"

namespace OHOS {
namespace AppExecFwk {
struct DisposedStatus {
    explicit DisposedStatus(napi_env napiEnv);
    ~DisposedStatus();

    std::string appId;
    OHOS::AAFwk::Want want;
    std::string errMsg;
    napi_env env = nullptr;
    napi_async_work asyncWork = nullptr;
    napi_deferred deferred = nullptr;
    napi_ref callback = nullptr;
};



napi_value GetDisposedStatus(napi_env env, napi_callback_info info);
napi_value SetDisposedStatus(napi_env env, napi_callback_info info);
napi_value DeketeDisposedStatus(napi_env env, napi_callback_info info);
}  // namespace AppExecFwk
}  // namespace OHOS
#endif /* INTERCEPTOR_H */