(function() {
  "use strict";
  Object.defineProperty(exports, "__esModule", {
    value: true
  });
  var e = globalThis.requireNapi("hilog");
  var a = {
    onCreate() {
      e.info(0, "testTag", "%{public}s", "Application onCreate");
    },
    onDestroy() {
      e.info(0, "testTag", "%{public}s", "Application onDestroy");
    }
  };
  exports.default = a;
  globalThis["app.js_a0dbf063839c1c369e07ff30fbeffc9d4de97ee822fe2cbce57da85277d5353a"] = globalThis["app.js_a0dbf063839c1c369e07ff30fbeffc9d4de97ee822fe2cbce57da85277d5353a"] || {
    default: a
  };
})();
//# sourceMappingURL=app.js.map
