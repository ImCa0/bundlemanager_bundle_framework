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
var _2ad5ef4853129daf9cffc6997b6ab6a3;

(() => {
  var e = {
    964: (e, a, f) => {
      var o = f(775);
      $app_define$("@app-application/app", [], (function(e, a, f) {
        o(f, a, e);
        if (a.__esModule && a.default) {
          f.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    775: (e, a, f) => {
      e.exports = function(e, a, o) {
        "use strict";
        var i = f(555);
        Object.defineProperty(a, "__esModule", {
          value: true
        });
        a.default = void 0;
        var t = i(function(e) {
          var a = "";
          if ([ "system.router", "system.app", "system.prompt", "system.configuration", "system.image", "system.device", "system.mediaquery", "ohos.animator", "system.grid", "system.resource" ].includes(e.replace("@", ""))) {
            return a = o("@app-module/" + e.substring(1));
          }
          var f = e.replace(/@[^.]+.([^.]+)/, "$1");
          if ("undefined" !== typeof (a = requireNapi(f)) && /@ohos/.test(e)) {
            return a;
          }
          if ("undefined" !== typeof ohosplugin && /@ohos/.test(e)) {
            a = ohosplugin;
            for (let e of f.split(".")) {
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
            for (let e of f.split(".")) {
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
        var r = {
          onCreate() {
            t.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            t.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = r;
        (a.default || e.exports).manifest = f(313);
      };
    },
    313: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.l3jsdemo","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":"$string:MainAbility_label","deviceType":["default","tablet"],"window":{"designWidth":720,"autoDesignWidth":true},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function f(o) {
    var i = globalThis["__common_module_cache___2ad5ef4853129daf9cffc6997b6ab6a3"] ? globalThis["__common_module_cache___2ad5ef4853129daf9cffc6997b6ab6a3"][o] : null;
    if (i) {
      return i.exports;
    }
    var t = a[o];
    if (void 0 !== t) {
      return t.exports;
    }
    var r = a[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___2ad5ef4853129daf9cffc6997b6ab6a3"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_2ad5ef4853129daf9cffc6997b6ab6a3"]) {
        switch (globalThis["webpackChunk_2ad5ef4853129daf9cffc6997b6ab6a3"].length) {
         case 1:
          return globalThis["webpackChunk_2ad5ef4853129daf9cffc6997b6ab6a3"][0][1][e];

         case 2:
          return globalThis["webpackChunk_2ad5ef4853129daf9cffc6997b6ab6a3"][0][1][e] || globalThis["webpackChunk_2ad5ef4853129daf9cffc6997b6ab6a3"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___2ad5ef4853129daf9cffc6997b6ab6a3"][o] = r;
    }
    e[o](r, r.exports, f);
    return r.exports;
  }
  f.m = e;
  (() => {
    var e = [];
    f.O = (a, o, i, t) => {
      if (!o) {
        var r = 1 / 0;
        for (c = 0; c < e.length; c++) {
          var [o, i, t] = e[c];
          var n = true;
          for (var s = 0; s < o.length; s++) {
            if ((t & 1 === 0 || r >= t) && Object.keys(f.O).every((e => f.O[e](o[s])))) {
              o.splice(s--, 1);
            } else {
              n = false;
              if (t < r) {
                r = t;
              }
            }
          }
          if (n) {
            e.splice(c--, 1);
            var l = i();
            if (void 0 !== l) {
              a = l;
            }
          }
        }
        return a;
      } else {
        t = t || 0;
        for (var c = e.length; c > 0 && e[c - 1][2] > t; c--) {
          e[c] = e[c - 1];
        }
        e[c] = [ o, i, t ];
      }
    };
  })();
  (() => {
    f.o = (e, a) => Object.prototype.hasOwnProperty.call(e, a);
  })();
  (() => {
    var e = {
      920: 0
    };
    f.O.j = a => 0 === e[a];
    var a = (a, o) => {
      var [i, t, r] = o;
      var n, s, l = 0;
      for (n in t) {
        if (f.o(t, n)) {
          f.m[n] = t[n];
        }
      }
      if (r) {
        var c = r(f);
      }
      if (a) {
        a(o);
      }
      for (;l < i.length; l++) {
        s = i[l];
        if (f.o(e, s) && e[s]) {
          e[s][0]();
        }
        e[i[l]] = 0;
      }
      return f.O(c);
    };
    var o = globalThis["webpackChunk_2ad5ef4853129daf9cffc6997b6ab6a3"] = globalThis["webpackChunk_2ad5ef4853129daf9cffc6997b6ab6a3"] || [];
    o.forEach(a.bind(null, 0));
    o.push = a.bind(null, o.push.bind(o));
  })();
  var o = f.O(void 0, [ 216 ], (() => f(964)));
  o = f.O(o);
  _2ad5ef4853129daf9cffc6997b6ab6a3 = o;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})