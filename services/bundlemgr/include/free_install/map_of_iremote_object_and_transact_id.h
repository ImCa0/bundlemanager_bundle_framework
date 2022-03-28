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

#ifndef FOUNDATION_APPEXECFWK_MAP_OF_IREMOTEOBJECT_AND_TRANSACTID_H
#define FOUNDATION_APPEXECFWK_MAP_OF_IREMOTEOBJECT_AND_TRANSACTID_H

#include <map>
#include <string>

#include "singleton.h"
#include "iremote_object.h"

namespace OHOS {
namespace AppExecFwk {
class MapOfIRemoteObjectAndTransatId  {
    DECLARE_DELAYED_SINGLETON(MapOfIRemoteObjectAndTransatId);

public:
    /**
    * @brief Start the bundle manager service.
    * @return
    */
    std::map<std::string, sptr<IRemoteObject>> GetMap() ;

private:
    std::map<std::string, sptr<IRemoteObject>> metaData;
    DISALLOW_COPY_AND_MOVE(MapOfIRemoteObjectAndTransatId);
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // #ifndef FOUNDATION_APPEXECFWK_MAP_OF_IREMOTEOBJECT_AND_TRANSACTID_H
