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
var _dc683a0bd8af304990525ca57cc87b42;

(() => {
  var e = {
    483: (e, a, o) => {
      var i = o(605);
      $app_define$("@app-application/app", [], (function(e, a, o) {
        i(o, a, e);
        if (a.__esModule && a.default) {
          o.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    605: (e, a, o) => {
      e.exports = function(e, a, i) {
        "use strict";
        var r = o(555);
        Object.defineProperty(a, "__esModule", {
          value: true
        });
        a.default = void 0;
        var t = r(function(e) {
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
        var c = {
          onCreate() {
            t.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            t.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = c;
        (a.default || e.exports).manifest = o(343);
      };
    },
    343: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.l3jsdemo","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["default"],"window":{"designWidth":720,"autoDesignWidth":false},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function o(i) {
    var r = globalThis["__common_module_cache___dc683a0bd8af304990525ca57cc87b42"] ? globalThis["__common_module_cache___dc683a0bd8af304990525ca57cc87b42"][i] : null;
    if (r) {
      return r.exports;
    }
    var t = a[i];
    if (void 0 !== t) {
      return t.exports;
    }
    var c = a[i] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___dc683a0bd8af304990525ca57cc87b42"] && String(i).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"]) {
        switch (globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"].length) {
         case 1:
          return globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"][0][1][e];

         case 2:
          return globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"][0][1][e] || globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"][1][1][e];
        }
      }
    }(i)) {
      globalThis["__common_module_cache___dc683a0bd8af304990525ca57cc87b42"][i] = c;
    }
    e[i](c, c.exports, o);
    return c.exports;
  }
  o.m = e;
  (() => {
    var e = [];
    o.O = (a, i, r, t) => {
      if (!i) {
        var c = 1 / 0;
        for (f = 0; f < e.length; f++) {
          var [i, r, t] = e[f];
          var s = true;
          for (var n = 0; n < i.length; n++) {
            if ((t & 1 === 0 || c >= t) && Object.keys(o.O).every((e => o.O[e](i[n])))) {
              i.splice(n--, 1);
            } else {
              s = false;
              if (t < c) {
                c = t;
              }
            }
          }
          if (s) {
            e.splice(f--, 1);
            var l = r();
            if (void 0 !== l) {
              a = l;
            }
          }
        }
        return a;
      } else {
        t = t || 0;
        for (var f = e.length; f > 0 && e[f - 1][2] > t; f--) {
          e[f] = e[f - 1];
        }
        e[f] = [ i, r, t ];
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
      var [r, t, c] = i;
      var s, n, l = 0;
      for (s in t) {
        if (o.o(t, s)) {
          o.m[s] = t[s];
        }
      }
      if (c) {
        var f = c(o);
      }
      if (a) {
        a(i);
      }
      for (;l < r.length; l++) {
        n = r[l];
        if (o.o(e, n) && e[n]) {
          e[n][0]();
        }
        e[r[l]] = 0;
      }
      return o.O(f);
    };
    var i = globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"] = globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"] || [];
    i.forEach(a.bind(null, 0));
    i.push = a.bind(null, i.push.bind(i));
  })();
  var i = o.O(void 0, [ 216 ], (() => o(483)));
  i = o.O(i);
  _dc683a0bd8af304990525ca57cc87b42 = i;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})