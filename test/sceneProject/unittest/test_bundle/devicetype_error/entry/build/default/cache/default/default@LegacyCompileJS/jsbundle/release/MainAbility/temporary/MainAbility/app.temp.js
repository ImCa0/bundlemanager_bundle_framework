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
var _003d7de521aca788dc7f5c480802869a;

(() => {
  var e = {
    830: (e, a, i) => {
      var o = i(776);
      $app_define$("@app-application/app", [], (function(e, a, i) {
        o(i, a, e);
        if (a.__esModule && a.default) {
          i.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    776: (e, a, i) => {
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
        (a.default || e.exports).manifest = i(994);
      };
    },
    994: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.devicetype","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["default"],"window":{"designWidth":720,"autoDesignWidth":false},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function i(o) {
    var r = globalThis["__common_module_cache___003d7de521aca788dc7f5c480802869a"] ? globalThis["__common_module_cache___003d7de521aca788dc7f5c480802869a"][o] : null;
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
    if (globalThis["__common_module_cache___003d7de521aca788dc7f5c480802869a"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_003d7de521aca788dc7f5c480802869a"]) {
        switch (globalThis["webpackChunk_003d7de521aca788dc7f5c480802869a"].length) {
         case 1:
          return globalThis["webpackChunk_003d7de521aca788dc7f5c480802869a"][0][1][e];

         case 2:
          return globalThis["webpackChunk_003d7de521aca788dc7f5c480802869a"][0][1][e] || globalThis["webpackChunk_003d7de521aca788dc7f5c480802869a"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___003d7de521aca788dc7f5c480802869a"][o] = n;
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
        for (f = 0; f < e.length; f++) {
          var [o, r, t] = e[f];
          var s = true;
          for (var c = 0; c < o.length; c++) {
            if ((t & 1 === 0 || n >= t) && Object.keys(i.O).every((e => i.O[e](o[c])))) {
              o.splice(c--, 1);
            } else {
              s = false;
              if (t < n) {
                n = t;
              }
            }
          }
          if (s) {
            e.splice(f--, 1);
            var d = r();
            if (void 0 !== d) {
              a = d;
            }
          }
        }
        return a;
      } else {
        t = t || 0;
        for (var f = e.length; f > 0 && e[f - 1][2] > t; f--) {
          e[f] = e[f - 1];
        }
        e[f] = [ o, r, t ];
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
      var s, c, d = 0;
      for (s in t) {
        if (i.o(t, s)) {
          i.m[s] = t[s];
        }
      }
      if (n) {
        var f = n(i);
      }
      if (a) {
        a(o);
      }
      for (;d < r.length; d++) {
        c = r[d];
        if (i.o(e, c) && e[c]) {
          e[c][0]();
        }
        e[r[d]] = 0;
      }
      return i.O(f);
    };
    var o = globalThis["webpackChunk_003d7de521aca788dc7f5c480802869a"] = globalThis["webpackChunk_003d7de521aca788dc7f5c480802869a"] || [];
    o.forEach(a.bind(null, 0));
    o.push = a.bind(null, o.push.bind(o));
  })();
  var o = i.O(void 0, [ 216 ], (() => i(830)));
  o = i.O(o);
  _003d7de521aca788dc7f5c480802869a = o;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})