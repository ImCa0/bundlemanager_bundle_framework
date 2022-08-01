#include "quick_fix/patch_parser.h"

#include <fstream>
#include <sstream>
#include <unistd.h>

#include "app_log_wrapper.h"
#include "patch_extractor.h"
#include "patch_profile.h"

namespace OHOS {
namespace AppExecFwk {
ErrCode BundleParser::ParsePatchInfo(const std::string &pathName, AppQuickFix &appQuickFix) const
{
    APP_LOGD("Parse patch.json from %{private}s", pathName.c_str());
    PatchExtractor patchExtractor(pathName);
    if (!patchExtractor.Init()) {
        APP_LOGE("bundle extractor init failed");
        return ERR_APPEXECFWK_PARSE_UNEXPECTED;
    }
    
    std::ostringstream outStreamForHatchInfo;
    if (!patchExtractor.ExtractPatchProfile(outStreamForHatchInfo)) {
        APP_LOGE("extract patch.json failed");
        return ERR_APPEXECFWK_PARSE_NO_PROFILE;
    }
    APP_LOGD("bundle extractor complete");

    PatchProfile patchProfile;
    ErrCode ret = patchProfile.TransformTo(outStreamForHatchInfo, appQuickFix);
    if (ret != ERR_OK) {
        APP_LOGE("transform stream to patchInfo failed %{public}d", ret);
        return ret;
    }
    return ERR_OK;
}
} // namespace AppExecFwk
} // namespace OHOS