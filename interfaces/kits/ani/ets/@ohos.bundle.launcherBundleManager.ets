/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import { AsyncCallback, BusinessError } from './@ohos.base';
import { ShortcutInfo } from './ShortcutInfo';



namespace launcherBundleManager {
    loadLibrary("ani_luncher_bundle_manager_lib.z");

    export native function startShortcutSync(shortcutInfo: ShortcutInfo): void;

    export native function getShortcutInfoSync(bundleName: string, userId: int) : Array<ShortcutInfo>

    export function startShortcut(shortcutInfo: ShortcutInfo): Promise<void> {
      let p:Promise<void> = new Promise<void>((resolve:(v:undefined) =>void, reject: (error: Object) => void):void=> {
          let cb = ():NullishType=>{ launcherBundleManager.startShortcutSync(shortcutInfo); return undefined; }
          let p1 = taskpool.execute(cb);
          p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
      return p;
    }

    export function getShortcutInfoSync(bundleName: string): Array<ShortcutInfo>{
        return launcherBundleManager.getShortcutInfoSync(bundleName, -500);
    }
}

export default launcherBundleManager;