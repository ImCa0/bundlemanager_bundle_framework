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
var _810d2d355ca1ce7c9cc49939814b8f3a;

(() => {
  var e = {
    20: (e, a, c) => {
      var i = c(797);
      $app_define$("@app-application/app", [], (function(e, a, c) {
        i(c, a, e);
        if (a.__esModule && a.default) {
          c.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    797: (e, a, c) => {
      e.exports = function(e, a, i) {
        "use strict";
        var o = c(555);
        Object.defineProperty(a, "__esModule", {
          value: true
        });
        a.default = void 0;
        var r = o(function(e) {
          var a = "";
          if ([ "system.router", "system.app", "system.prompt", "system.configuration", "system.image", "system.device", "system.mediaquery", "ohos.animator", "system.grid", "system.resource" ].includes(e.replace("@", ""))) {
            return a = i("@app-module/" + e.substring(1));
          }
          var c = e.replace(/@[^.]+.([^.]+)/, "$1");
          if ("undefined" !== typeof (a = requireNapi(c)) && /@ohos/.test(e)) {
            return a;
          }
          if ("undefined" !== typeof ohosplugin && /@ohos/.test(e)) {
            a = ohosplugin;
            for (let e of c.split(".")) {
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
            for (let e of c.split(".")) {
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
        var t = {
          onCreate() {
            r.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            r.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = t;
        (a.default || e.exports).manifest = c(492);
      };
    },
    492: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.bmsgrantpermission","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["tablet","default"],"window":{"designWidth":720,"autoDesignWidth":false},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function c(i) {
    var o = globalThis["__common_module_cache___810d2d355ca1ce7c9cc49939814b8f3a"] ? globalThis["__common_module_cache___810d2d355ca1ce7c9cc49939814b8f3a"][i] : null;
    if (o) {
      return o.exports;
    }
    var r = a[i];
    if (void 0 !== r) {
      return r.exports;
    }
    var t = a[i] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___810d2d355ca1ce7c9cc49939814b8f3a"] && String(i).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"]) {
        switch (globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"].length) {
         case 1:
          return globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"][0][1][e];

         case 2:
          return globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"][0][1][e] || globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"][1][1][e];
        }
      }
    }(i)) {
      globalThis["__common_module_cache___810d2d355ca1ce7c9cc49939814b8f3a"][i] = t;
    }
    e[i](t, t.exports, c);
    return t.exports;
  }
  c.m = e;
  (() => {
    var e = [];
    c.O = (a, i, o, r) => {
      if (!i) {
        var t = 1 / 0;
        for (f = 0; f < e.length; f++) {
          var [i, o, r] = e[f];
          var s = true;
          for (var n = 0; n < i.length; n++) {
            if ((r & 1 === 0 || t >= r) && Object.keys(c.O).every((e => c.O[e](i[n])))) {
              i.splice(n--, 1);
            } else {
              s = false;
              if (r < t) {
                t = r;
              }
            }
          }
          if (s) {
            e.splice(f--, 1);
            var l = o();
            if (void 0 !== l) {
              a = l;
            }
          }
        }
        return a;
      } else {
        r = r || 0;
        for (var f = e.length; f > 0 && e[f - 1][2] > r; f--) {
          e[f] = e[f - 1];
        }
        e[f] = [ i, o, r ];
      }
    };
  })();
  (() => {
    c.o = (e, a) => Object.prototype.hasOwnProperty.call(e, a);
  })();
  (() => {
    var e = {
      920: 0
    };
    c.O.j = a => 0 === e[a];
    var a = (a, i) => {
      var [o, r, t] = i;
      var s, n, l = 0;
      for (s in r) {
        if (c.o(r, s)) {
          c.m[s] = r[s];
        }
      }
      if (t) {
        var f = t(c);
      }
      if (a) {
        a(i);
      }
      for (;l < o.length; l++) {
        n = o[l];
        if (c.o(e, n) && e[n]) {
          e[n][0]();
        }
        e[o[l]] = 0;
      }
      return c.O(f);
    };
    var i = globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"] = globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"] || [];
    i.forEach(a.bind(null, 0));
    i.push = a.bind(null, i.push.bind(i));
  })();
  var i = c.O(void 0, [ 216 ], (() => c(20)));
  i = c.O(i);
  _810d2d355ca1ce7c9cc49939814b8f3a = i;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})