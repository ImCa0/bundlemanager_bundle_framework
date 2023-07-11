import UIAbility from "@ohos:app.ability.UIAbility";

import hilog from "@ohos:hilog";

export default class ApplicationAbility extends UIAbility {
  onCreate(i, o) {
    hilog.info(0, "testTag", "%{public}s", "Ability onCreate");
  }
  onDestroy() {
    hilog.info(0, "testTag", "%{public}s", "Ability onDestroy");
  }
  onWindowStageCreate(i) {
    hilog.info(0, "testTag", "%{public}s", "Ability onWindowStageCreate");
    i.loadContent("pages/Index", ((i, o) => {
      var t, e;
      i.code ? hilog.error(0, "testTag", "Failed to load the content. Cause: %{public}s", null !== (t = JSON.stringify(i)) && void 0 !== t ? t : "") : hilog.info(0, "testTag", "Succeeded in loading the content. Data: %{public}s", null !== (e = JSON.stringify(o)) && void 0 !== e ? e : "");
    }));
  }
  onWindowStageDestroy() {
    hilog.info(0, "testTag", "%{public}s", "Ability onWindowStageDestroy");
  }
  onForeground() {
    hilog.info(0, "testTag", "%{public}s", "Ability onForeground");
  }
  onBackground() {
    hilog.info(0, "testTag", "%{public}s", "Ability onBackground");
  }
}