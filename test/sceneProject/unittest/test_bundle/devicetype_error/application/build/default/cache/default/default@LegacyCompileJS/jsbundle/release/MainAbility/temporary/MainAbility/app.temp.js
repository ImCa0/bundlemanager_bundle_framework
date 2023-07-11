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
var _aa0f16e52a2bd3d223fbb950593c06d5;

(() => {
  var e = {
    154: (e, a, i) => {
      var o = i(981);
      $app_define$("@app-application/app", [], (function(e, a, i) {
        o(i, a, e);
        if (a.__esModule && a.default) {
          i.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    981: (e, a, i) => {
      e.exports = function(e, a, o) {
        "use strict";
        var r = i(555);
        Object.defineProperty(a, "__esModule", {
          value: true
        });
        a.default = void 0;
        var t = r(function(e) {
          var a = "";
          if ([ "system.router", "system.app", "system.prompt", "system.configuration", "system.image", "system.device", "system.mediaquery", "ohos.animator", "system.grid", "system.resource" ].includes(e.replace("@", ""))) {
            return a = o("@app-module/" + e.substring(1));
          }
          var i = e.replace(/@[^.]+.([^.]+)/, "$1");
          if ("undefined" !== typeof (a = requireNapi(i)) && /@ohos/.test(e)) {
            return a;
          }
          if ("undefined" !== typeof ohosplugin && /@ohos/.test(e)) {
            a = ohosplugin;
            for (let e of i.split(".")) {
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
            for (let e of i.split(".")) {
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
        var n = {
          onCreate() {
            t.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            t.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = n;
        (a.default || e.exports).manifest = i(59);
      };
    },
    59: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.devicetype","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":"$string:MainAbility_label","deviceType":["default"],"window":{"designWidth":720,"autoDesignWidth":true},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function i(o) {
    var r = globalThis["__common_module_cache___aa0f16e52a2bd3d223fbb950593c06d5"] ? globalThis["__common_module_cache___aa0f16e52a2bd3d223fbb950593c06d5"][o] : null;
    if (r) {
      return r.exports;
    }
    var t = a[o];
    if (void 0 !== t) {
      return t.exports;
    }
    var n = a[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___aa0f16e52a2bd3d223fbb950593c06d5"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_aa0f16e52a2bd3d223fbb950593c06d5"]) {
        switch (globalThis["webpackChunk_aa0f16e52a2bd3d223fbb950593c06d5"].length) {
         case 1:
          return globalThis["webpackChunk_aa0f16e52a2bd3d223fbb950593c06d5"][0][1][e];

         case 2:
          return globalThis["webpackChunk_aa0f16e52a2bd3d223fbb950593c06d5"][0][1][e] || globalThis["webpackChunk_aa0f16e52a2bd3d223fbb950593c06d5"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___aa0f16e52a2bd3d223fbb950593c06d5"][o] = n;
    }
    e[o](n, n.exports, i);
    return n.exports;
  }
  i.m = e;
  (() => {
    var e = [];
    i.O = (a, o, r, t) => {
      if (!o) {
        var n = 1 / 0;
        for (l = 0; l < e.length; l++) {
          var [o, r, t] = e[l];
          var s = true;
          for (var f = 0; f < o.length; f++) {
            if ((t & 1 === 0 || n >= t) && Object.keys(i.O).every((e => i.O[e](o[f])))) {
              o.splice(f--, 1);
            } else {
              s = false;
              if (t < n) {
                n = t;
              }
            }
          }
          if (s) {
            e.splice(l--, 1);
            var d = r();
            if (void 0 !== d) {
              a = d;
            }
          }
        }
        return a;
      } else {
        t = t || 0;
        for (var l = e.length; l > 0 && e[l - 1][2] > t; l--) {
          e[l] = e[l - 1];
        }
        e[l] = [ o, r, t ];
      }
    };
  })();
  (() => {
    i.o = (e, a) => Object.prototype.hasOwnProperty.call(e, a);
  })();
  (() => {
    var e = {
      920: 0
    };
    i.O.j = a => 0 === e[a];
    var a = (a, o) => {
      var [r, t, n] = o;
      var s, f, d = 0;
      for (s in t) {
        if (i.o(t, s)) {
          i.m[s] = t[s];
        }
      }
      if (n) {
        var l = n(i);
      }
      if (a) {
        a(o);
      }
      for (;d < r.length; d++) {
        f = r[d];
        if (i.o(e, f) && e[f]) {
          e[f][0]();
        }
        e[r[d]] = 0;
      }
      return i.O(l);
    };
    var o = globalThis["webpackChunk_aa0f16e52a2bd3d223fbb950593c06d5"] = globalThis["webpackChunk_aa0f16e52a2bd3d223fbb950593c06d5"] || [];
    o.forEach(a.bind(null, 0));
    o.push = a.bind(null, o.push.bind(o));
  })();
  var o = i.O(void 0, [ 216 ], (() => i(154)));
  o = i.O(o);
  _aa0f16e52a2bd3d223fbb950593c06d5 = o;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})