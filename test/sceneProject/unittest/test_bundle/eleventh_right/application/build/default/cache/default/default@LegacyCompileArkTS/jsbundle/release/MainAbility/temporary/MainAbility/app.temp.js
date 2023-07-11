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
  globalThis["app.js_04b1f52c92a6aa66208b596620c30ce523c27f71f8335946f87d7ebcfb6786d8"] = globalThis["app.js_04b1f52c92a6aa66208b596620c30ce523c27f71f8335946f87d7ebcfb6786d8"] || {
    default: a
  };
})();
//# sourceMappingURL=app.js.map
