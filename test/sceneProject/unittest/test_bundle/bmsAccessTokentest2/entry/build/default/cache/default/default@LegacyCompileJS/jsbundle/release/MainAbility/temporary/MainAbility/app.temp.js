(global.___mainEntry___ = function (globalObjects) {
  var define = globalObjects.define;
  var require = globalObjects.require;
  var bootstrap = globalObjects.bootstrap;
  var register = globalObjects.register;
  var render = globalObjects.render;
  var $app_define$ = globalObjects.$app_define$;
  var $app_bootstrap$ = globalObjects.$app_bootstrap$;
  var $app_require$ = globalObjects.$app_require$;
  var history = globalObjects.history;
  var Image = globalObjects.Image;
  var OffscreenCanvas = globalObjects.OffscreenCanvas;
  (function(global) {
    "use strict";
var _7926e2dd02c0e1b0f3a7a580d4fc3b94;

(() => {
  var e = {
    653: (e, a, o) => {
      var i = o(113);
      $app_define$("@app-application/app", [], (function(e, a, o) {
        i(o, a, e);
        if (a.__esModule && a.default) {
          o.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    113: (e, a, o) => {
      e.exports = function(e, a, i) {
        "use strict";
        var t = o(555);
        Object.defineProperty(a, "__esModule", {
          value: true
        });
        a.default = void 0;
        var r = t(function(e) {
          var a = "";
          if ([ "system.router", "system.app", "system.prompt", "system.configuration", "system.image", "system.device", "system.mediaquery", "ohos.animator", "system.grid", "system.resource" ].includes(e.replace("@", ""))) {
            return a = i("@app-module/" + e.substring(1));
          }
          var o = e.replace(/@[^.]+.([^.]+)/, "$1");
          if ("undefined" !== typeof (a = requireNapi(o)) && /@ohos/.test(e)) {
            return a;
          }
          if ("undefined" !== typeof ohosplugin && /@ohos/.test(e)) {
            a = ohosplugin;
            for (let e of o.split(".")) {
              if (!(a = a[e])) {
                break;
              }
            }
            if ("undefined" !== typeof a) {
              return a;
            }
          }
          if ("undefined" !== typeof systemplugin) {
            a = systemplugin;
            for (let e of o.split(".")) {
              if (!(a = a[e])) {
                break;
              }
            }
            if ("undefined" !== typeof a) {
              return a;
            }
          }
          return a;
        }("@ohos.hilog"));
        var s = {
          onCreate() {
            r.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            r.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = s;
        (a.default || e.exports).manifest = o(812);
      };
    },
    812: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.bmsaccesstoken1","versionName":"2.0","versionCode":2,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["tablet","default"],"window":{"autoDesignWidth":false,"designWidth":720},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function o(i) {
    var t = globalThis["__common_module_cache___7926e2dd02c0e1b0f3a7a580d4fc3b94"] ? globalThis["__common_module_cache___7926e2dd02c0e1b0f3a7a580d4fc3b94"][i] : null;
    if (t) {
      return t.exports;
    }
    var r = a[i];
    if (void 0 !== r) {
      return r.exports;
    }
    var s = a[i] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___7926e2dd02c0e1b0f3a7a580d4fc3b94"] && String(i).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_7926e2dd02c0e1b0f3a7a580d4fc3b94"]) {
        switch (globalThis["webpackChunk_7926e2dd02c0e1b0f3a7a580d4fc3b94"].length) {
         case 1:
          return globalThis["webpackChunk_7926e2dd02c0e1b0f3a7a580d4fc3b94"][0][1][e];

         case 2:
          return globalThis["webpackChunk_7926e2dd02c0e1b0f3a7a580d4fc3b94"][0][1][e] || globalThis["webpackChunk_7926e2dd02c0e1b0f3a7a580d4fc3b94"][1][1][e];
        }
      }
    }(i)) {
      globalThis["__common_module_cache___7926e2dd02c0e1b0f3a7a580d4fc3b94"][i] = s;
    }
    e[i](s, s.exports, o);
    return s.exports;
  }
  o.m = e;
  (() => {
    var e = [];
    o.O = (a, i, t, r) => {
      if (!i) {
        var s = 1 / 0;
        for (l = 0; l < e.length; l++) {
          var [i, t, r] = e[l];
          var n = true;
          for (var f = 0; f < i.length; f++) {
            if ((r & 1 === 0 || s >= r) && Object.keys(o.O).every((e => o.O[e](i[f])))) {
              i.splice(f--, 1);
            } else {
              n = false;
              if (r < s) {
                s = r;
              }
            }
          }
          if (n) {
            e.splice(l--, 1);
            var d = t();
            if (void 0 !== d) {
              a = d;
            }
          }
        }
        return a;
      } else {
        r = r || 0;
        for (var l = e.length; l > 0 && e[l - 1][2] > r; l--) {
          e[l] = e[l - 1];
        }
        e[l] = [ i, t, r ];
      }
    };
  })();
  (() => {
    o.o = (e, a) => Object.prototype.hasOwnProperty.call(e, a);
  })();
  (() => {
    var e = {
      920: 0
    };
    o.O.j = a => 0 === e[a];
    var a = (a, i) => {
      var [t, r, s] = i;
      var n, f, d = 0;
      for (n in r) {
        if (o.o(r, n)) {
          o.m[n] = r[n];
        }
      }
      if (s) {
        var l = s(o);
      }
      if (a) {
        a(i);
      }
      for (;d < t.length; d++) {
        f = t[d];
        if (o.o(e, f) && e[f]) {
          e[f][0]();
        }
        e[t[d]] = 0;
      }
      return o.O(l);
    };
    var i = globalThis["webpackChunk_7926e2dd02c0e1b0f3a7a580d4fc3b94"] = globalThis["webpackChunk_7926e2dd02c0e1b0f3a7a580d4fc3b94"] || [];
    i.forEach(a.bind(null, 0));
    i.push = a.bind(null, i.push.bind(i));
  })();
  var i = o.O(void 0, [ 216 ], (() => o(653)));
  i = o.O(i);
  _7926e2dd02c0e1b0f3a7a580d4fc3b94 = i;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})