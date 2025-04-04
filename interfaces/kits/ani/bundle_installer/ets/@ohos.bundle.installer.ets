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

/**
 * @file
 * @kit AbilityKit
 */

import { AsyncCallback, BusinessError } from '@ohos.base';

namespace installer {
  loadLibrary("ani_bundle_installer.z");

  function getBundleInstaller(callback: AsyncCallback<BundleInstaller>): void {
    let execFun = (): BundleInstaller => {
      return installer.getBundleInstallerSync();
    };
    let p1 = taskpool.execute(execFun);
    p1.then((e: NullishType) => {
      let installer: BundleInstaller = e as BundleInstaller;
      let r: BusinessError = { code: 0, name: "noerror", message: "noerror", data: undefined };
      callback(r, installer);
    }, (err: Object): void => {
    });
  }

  function getBundleInstaller(): Promise<BundleInstaller> {
    let p = new Promise<BundleInstaller>((resolve: (bundleInstaller: BundleInstaller) => void, reject: (error: Object) => void) => {
      let execFun = (): BundleInstaller => {
        return installer.getBundleInstallerSync();
      };
      let p1 = taskpool.execute(execFun);
        p1.then((e: NullishType) => {
          let installer: BundleInstaller = e as BundleInstaller;
          resolve(installer);
        }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
        });
    });
    return p;
  }

  export native function getBundleInstallerSync(): BundleInstaller;

  interface BundleInstaller {
   
    install(hapFilePaths: Array<string>, installParam: InstallParam, callback: AsyncCallback<void>): void;

    install(hapFilePaths: Array<string>, callback: AsyncCallback<void>): void;
    
    install(hapFilePaths: Array<string>, installParam?: InstallParam): Promise<void>;

    uninstall(bundleName: string, installParam: InstallParam, callback: AsyncCallback<void>): void;
   
    uninstall(bundleName: string, callback: AsyncCallback<void>): void;

    uninstall(bundleName: string, installParam?: InstallParam): Promise<void>;

    recover(bundleName: string, installParam: InstallParam, callback: AsyncCallback<void>): void;

    recover(bundleName: string, callback: AsyncCallback<void>): void;

    recover(bundleName: string, installParam?: InstallParam): Promise<void>;

    uninstall(uninstallParam: UninstallParam, callback: AsyncCallback<void>): void;

    uninstall(uninstallParam: UninstallParam): Promise<void>;

    updateBundleForSelf(hapFilePaths: Array<string>, installParam: InstallParam, callback: AsyncCallback<void>): void;

    updateBundleForSelf(hapFilePaths: Array<string>, callback: AsyncCallback<void>): void;

    updateBundleForSelf(hapFilePaths: Array<string>, installParam?: InstallParam): Promise<void>;

    uninstallUpdates(bundleName: string, installParam?: InstallParam): Promise<void>;

    addExtResource(bundleName: string, filePaths: Array<string>): Promise<void>;

    removeExtResource(bundleName: string, moduleNames: Array<string>): Promise<void>;

    createAppClone(bundleName: string, createAppCloneParam?: CreateAppCloneParam): Promise<number>;

    destroyAppClone(bundleName: string, appIndex: number, userId?: number): Promise<void>;

    installPreexistingApp(bundleName: string, userId?: number): Promise<void>;
  }

  export interface HashParam {
    moduleName: string;
    hashValue: string;
  }

  export interface VerifyCodeParam {
    moduleName: string;
    signatureFilePath: string;
  }

  export interface PGOParam {
    moduleName: string;
    pgoFilePath: string;
  }

  export interface InstallParam {
    userId?: number;
    installFlag?: number;
    isKeepData?: boolean;
    hashParams?: Array<HashParam>;
    crowdtestDeadline?: number;
    sharedBundleDirPaths?: Array<String>;
    specifiedDistributionType?: string;
    additionalInfo?: string;
    verifyCodeParams?: Array<VerifyCodeParam>;
    pgoParams?: Array<PGOParam>;
  }

  export interface UninstallParam {
    bundleName: string;
    versionCode?: number;
  }

  export interface CreateAppCloneParam {
    userId?: number;
    appIndex?: number;
  }

  export class HashParamInner implements HashParam {
    moduleName: string = "";
    hashValue: string = "";
  }

  export class VerifyCodeParamInner implements VerifyCodeParam {
    moduleName: string = "";
    signatureFilePath: string = "";
  }

  export class PGOParamInner implements PGOParam {
    moduleName: string = "";
    pgoFilePath: string = "";
  }

  export class InstallParamInner implements InstallParam {
    userId?: number;
    installFlag?: number;
    isKeepData?: boolean;
    hashParams?: Array<HashParam>;
    crowdtestDeadline?: number;
    sharedBundleDirPaths?: Array<String>;
    specifiedDistributionType?: string;
    additionalInfo?: string;
    verifyCodeParams?: Array<VerifyCodeParam>;
    pgoParams?: Array<PGOParam>;
  }

  export class UninstallParamInner implements UninstallParam {
    bundleName: string = "";
    versionCode?: number;
  }

  export class CreateAppCloneParamInner implements CreateAppCloneParam {
    userId?: number;
    appIndex?: number;
  }

  export class BundleInstallerInner implements BundleInstaller {
    native installNative(hapFilePaths: Array<string>, installParam: InstallParam): void;
    native uninstallNative(bundleName: string, installParam: InstallParam): void;
    native recoverNative(bundleName: string, installParam: InstallParam): void;
    native uninstallByOwnParam(uninstallParam: UninstallParam): void;
    native updateBundleForSelfNative(hapFilePaths: Array<string>, installParam: InstallParam): void;
    native uninstallUpdatesNative(bundleName: string, installParam: InstallParam): void;
    native addExtResourceNative(bundleName: string, filePaths: Array<string>): void;
    native removeExtResourceNative(bundleName: string, moduleNames: Array<string>): void;
    native createAppCloneNative(bundleName: string, createAppCloneParam: CreateAppCloneParam): number;
    native destroyAppCloneNative(bundleName: string, appIndex: number, userId: number): void;
    native installPreexistingAppNative(bundleName: string, userId: number): void;
    
    install(hapFilePaths: Array<string>, installParam?: InstallParam): Promise<void> {
        let emptyParam = new InstallParamInner();
        let params = installParam ?? emptyParam;
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
        let execFun = ():NullishType=>{ this.installNative(hapFilePaths, params); }
        let p1 = taskpool.execute(execFun);
        p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }

    install(hapFilePaths: Array<string>, installParam: InstallParam, callback: AsyncCallback<void>): void {
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
            let execFun = ():NullishType=>{ this.installNative(hapFilePaths, installParam); }
            
            let p1 = taskpool.execute(execFun);
            p1.then(() => {
                let r: BusinessError = { code: 0, name: "noerror", message: "noerror", data: undefined };
                callback(r, undefined);
            }, (err: Object): void => {
            });
        });
    }

    install(hapFilePaths: Array<string>, callback: AsyncCallback<void>): void {
        let emptyParam = new InstallParamInner();
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
            let execFun = ():NullishType=>{ this.installNative(hapFilePaths, emptyParam); }
            
            let p1 = taskpool.execute(execFun);
            p1.then(() => {
                let r: BusinessError = { code: 0, name: "noerror", message: "noerror", data: undefined };
                callback(r, undefined);
            }, (err: Object): void => {
            });
        });
    }

    uninstall(bundleName: string, installParam?: InstallParam): Promise<void> {
        let emptyParam = new InstallParamInner();
        let params = installParam ?? emptyParam;
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
        let execFun = ():NullishType=>{ this.uninstallNative(bundleName, params); }
        let p1 = taskpool.execute(execFun);
        p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }

    uninstall(bundleName: string, installParam: InstallParam, callback: AsyncCallback<void>): void {
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
            let execFun = ():NullishType=>{ this.uninstallNative(bundleName, installParam); }
            
            let p1 = taskpool.execute(execFun);
            p1.then(() => {
                let r: BusinessError = { code: 0, name: "noerror", message: "noerror", data: undefined };
                callback(r, undefined);
            }, (err: Object): void => {
            });
        });
    }

    uninstall(bundleName: string, callback: AsyncCallback<void>): void {
        let emptyParam = new InstallParamInner();
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
            let execFun = ():NullishType=>{ this.uninstallNative(bundleName, emptyParam); }
            
            let p1 = taskpool.execute(execFun);
            p1.then(() => {
                let r: BusinessError = { code: 0, name: "noerror", message: "noerror", data: undefined };
                callback(r, undefined);
            }, (err: Object): void => {
            });
        });
    }

    recover(bundleName: string, installParam?: InstallParam): Promise<void> {
        let emptyParam = new InstallParamInner();
        let params = installParam ?? emptyParam;
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
        let execFun = ():NullishType=>{ this.recoverNative(bundleName, params); }
        let p1 = taskpool.execute(execFun);
        p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }

    recover(bundleName: string, installParam: InstallParam, callback: AsyncCallback<void>): void {
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
            let execFun = ():NullishType=>{ this.recoverNative(bundleName, installParam); }
            
            let p1 = taskpool.execute(execFun);
            p1.then(() => {
                let r: BusinessError = { code: 0, name: "noerror", message: "noerror", data: undefined };
                callback(r, undefined);
            }, (err: Object): void => {
            });
        });
    }

    recover(bundleName: string, callback: AsyncCallback<void>): void {
        let emptyParam = new InstallParamInner();
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
            let execFun = ():NullishType=>{ this.recoverNative(bundleName, emptyParam); }
            let p1 = taskpool.execute(execFun);
            p1.then(() => {
                let r: BusinessError = { code: 0, name: "noerror", message: "noerror", data: undefined };
                callback(r, undefined);
            }, (err: Object): void => {
            });
        });
    }

    uninstall(uninstallParam: UninstallParam): Promise<void> {
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
        let execFun = ():NullishType=>{ this.uninstallByOwnParam(uninstallParam); }
        let p1 = taskpool.execute(execFun);
        p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }

    uninstall(uninstallParam: UninstallParam, callback: AsyncCallback<void>): void {
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
            let execFun = ():NullishType=>{ this.uninstallByOwnParam(uninstallParam); }
            let p1 = taskpool.execute(execFun);
            p1.then(() => {
                let r: BusinessError = { code: 0, name: "noerror", message: "noerror", data: undefined };
                callback(r, undefined);
            }, (err: Object): void => {
            });
        });
    }

    updateBundleForSelf(hapFilePaths: Array<string>, installParam?: InstallParam): Promise<void> {
        let emptyParam = new InstallParamInner();
        let params = installParam ?? emptyParam;
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
        let execFun = ():NullishType=>{ this.updateBundleForSelfNative(hapFilePaths, params); }
        let p1 = taskpool.execute(execFun);
        p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }

    updateBundleForSelf(hapFilePaths: Array<string>, installParam: InstallParam, callback: AsyncCallback<void>): void {
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
            let execFun = ():NullishType=>{ this.updateBundleForSelfNative(hapFilePaths, installParam); }
            let p1 = taskpool.execute(execFun);
            p1.then(() => {
                let r: BusinessError = { code: 0, name: "noerror", message: "noerror", data: undefined };
                callback(r, undefined);
            }, (err: Object): void => {
            });
        });
    }

    updateBundleForSelf(hapFilePaths: Array<string>, callback: AsyncCallback<void>): void {
        let emptyParam = new InstallParamInner();
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
            let execFun = ():NullishType=>{ this.updateBundleForSelfNative(hapFilePaths, emptyParam); }
            
            let p1 = taskpool.execute(execFun);
            p1.then(() => {
                let r: BusinessError = { code: 0, name: "noerror", message: "noerror", data: undefined };
                callback(r, undefined);
            }, (err: Object): void => {
            });
        });
    }

    uninstallUpdates(bundleName: string, installParam?: InstallParam): Promise<void> {
        let emptyParam = new InstallParamInner();
        let params = installParam ?? emptyParam;
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
        let execFun = ():NullishType=>{ this.uninstallUpdatesNative(bundleName, params); }
        let p1 = taskpool.execute(execFun);
        p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }

    addExtResource(bundleName: string, filePaths: Array<string>): Promise<void> {
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
        let execFun = ():NullishType=>{ this.addExtResourceNative(bundleName, filePaths); }
        let p1 = taskpool.execute(execFun);
        p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }

    removeExtResource(bundleName: string, moduleNames: Array<string>): Promise<void> {
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
        let execFun = ():NullishType=>{ this.removeExtResourceNative(bundleName, moduleNames); }
        let p1 = taskpool.execute(execFun);
        p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }

    createAppClone(bundleName: string, createAppCloneParam?: CreateAppCloneParam): Promise<number> {
        let emptyParam = new CreateAppCloneParamInner();
        let params = createAppCloneParam ?? emptyParam;
        let p = new Promise<number>((resolve: (v:number) => void, reject: (error: Object) => void):void => {
        let execFun = ():number=>{ return this.createAppCloneNative(bundleName, emptyParam); }
        let p1 = taskpool.execute(execFun);
        p1.then((e: NullishType) => {
            resolve(e as number);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }

    destroyAppClone(bundleName: string, appIndex: number, userId?: number): Promise<void> {
        let userIdNum = userId ?? -500;
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
        let execFun = ():NullishType=>{ this.destroyAppCloneNative(bundleName, appIndex, userIdNum); }
        let p1 = taskpool.execute(execFun);
        p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }

    installPreexistingApp(bundleName: string, userId?: number): Promise<void> {
        let userIdNum = userId ?? -500;
        let p = new Promise<void>((resolve: (v:undefined) => void, reject: (error: Object) => void):void => {
        let execFun = ():NullishType=>{ this.installPreexistingAppNative(bundleName, userIdNum); }
        let p1 = taskpool.execute(execFun);
        p1.then(():void =>  {
            resolve(undefined);
          }, (err: Object): void => {
            let br = err as BusinessError<void>;
            reject(br);
          });
        });
        return p;
    }
  }
}

export default installer;
