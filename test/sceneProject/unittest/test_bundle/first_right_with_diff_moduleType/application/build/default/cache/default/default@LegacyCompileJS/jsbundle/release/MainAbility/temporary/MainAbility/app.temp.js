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
var _029944bb00e0eb429f0b99d4e7b9548f;

(() => {
  var e = {
    207: (e, o, i) => {
      var a = i(106);
      $app_define$("@app-application/app", [], (function(e, o, i) {
        a(i, o, e);
        if (o.__esModule && o.default) {
          i.exports = o.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    106: (e, o, i) => {
      e.exports = function(e, o, a) {
        "use strict";
        var r = i(555);
        Object.defineProperty(o, "__esModule", {
          value: true
        });
        o.default = void 0;
        var t = r(function(e) {
          var o = "";
          if ([ "system.router", "system.app", "system.prompt", "system.configuration", "system.image", "system.device", "system.mediaquery", "ohos.animator", "system.grid", "system.resource" ].includes(e.replace("@", ""))) {
            return o = a("@app-module/" + e.substring(1));
          }
          var i = e.replace(/@[^.]+.([^.]+)/, "$1");
          if ("undefined" !== typeof (o = requireNapi(i)) && /@ohos/.test(e)) {
            return o;
          }
          if ("undefined" !== typeof ohosplugin && /@ohos/.test(e)) {
            o = ohosplugin;
            for (let e of i.split(".")) {
              if (!(o = o[e])) {
                break;
              }
            }
            if ("undefined" !== typeof o) {
              return o;
            }
          }
          if ("undefined" !== typeof systemplugin) {
            o = systemplugin;
            for (let e of i.split(".")) {
              if (!(o = o[e])) {
                break;
              }
            }
            if ("undefined" !== typeof o) {
              return o;
            }
          }
          return o;
        }("@ohos.hilog"));
        var b = {
          onCreate() {
            t.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            t.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        o.default = b;
        (o.default || e.exports).manifest = i(440);
      };
    },
    440: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.l3jsdemo","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":"$string:MainAbility_label","deviceType":["default"],"window":{"designWidth":720,"autoDesignWidth":true},"pages":["pages/index/index"]}');
    }
  };
  var o = {};
  function i(a) {
    var r = globalThis["__common_module_cache___029944bb00e0eb429f0b99d4e7b9548f"] ? globalThis["__common_module_cache___029944bb00e0eb429f0b99d4e7b9548f"][a] : null;
    if (r) {
      return r.exports;
    }
    var t = o[a];
    if (void 0 !== t) {
      return t.exports;
    }
    var b = o[a] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___029944bb00e0eb429f0b99d4e7b9548f"] && String(a).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_029944bb00e0eb429f0b99d4e7b9548f"]) {
        switch (globalThis["webpackChunk_029944bb00e0eb429f0b99d4e7b9548f"].length) {
         case 1:
          return globalThis["webpackChunk_029944bb00e0eb429f0b99d4e7b9548f"][0][1][e];

         case 2:
          return globalThis["webpackChunk_029944bb00e0eb429f0b99d4e7b9548f"][0][1][e] || globalThis["webpackChunk_029944bb00e0eb429f0b99d4e7b9548f"][1][1][e];
        }
      }
    }(a)) {
      globalThis["__common_module_cache___029944bb00e0eb429f0b99d4e7b9548f"][a] = b;
    }
    e[a](b, b.exports, i);
    return b.exports;
  }
  i.m = e;
  (() => {
    var e = [];
    i.O = (o, a, r, t) => {
      if (!a) {
        var b = 1 / 0;
        for (l = 0; l < e.length; l++) {
          var [a, r, t] = e[l];
          var n = true;
          for (var s = 0; s < a.length; s++) {
            if ((t & 1 === 0 || b >= t) && Object.keys(i.O).every((e => i.O[e](a[s])))) {
              a.splice(s--, 1);
            } else {
              n = false;
              if (t < b) {
                b = t;
              }
            }
          }
          if (n) {
            e.splice(l--, 1);
            var f = r();
            if (void 0 !== f) {
              o = f;
            }
          }
        }
        return o;
      } else {
        t = t || 0;
        for (var l = e.length; l > 0 && e[l - 1][2] > t; l--) {
          e[l] = e[l - 1];
        }
        e[l] = [ a, r, t ];
      }
    };
  })();
  (() => {
    i.o = (e, o) => Object.prototype.hasOwnProperty.call(e, o);
  })();
  (() => {
    var e = {
      920: 0
    };
    i.O.j = o => 0 === e[o];
    var o = (o, a) => {
      var [r, t, b] = a;
      var n, s, f = 0;
      for (n in t) {
        if (i.o(t, n)) {
          i.m[n] = t[n];
        }
      }
      if (b) {
        var l = b(i);
      }
      if (o) {
        o(a);
      }
      for (;f < r.length; f++) {
        s = r[f];
        if (i.o(e, s) && e[s]) {
          e[s][0]();
        }
        e[r[f]] = 0;
      }
      return i.O(l);
    };
    var a = globalThis["webpackChunk_029944bb00e0eb429f0b99d4e7b9548f"] = globalThis["webpackChunk_029944bb00e0eb429f0b99d4e7b9548f"] || [];
    a.forEach(o.bind(null, 0));
    a.push = o.bind(null, a.push.bind(a));
  })();
  var a = i.O(void 0, [ 216 ], (() => i(207)));
  a = i.O(a);
  _029944bb00e0eb429f0b99d4e7b9548f = a;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})