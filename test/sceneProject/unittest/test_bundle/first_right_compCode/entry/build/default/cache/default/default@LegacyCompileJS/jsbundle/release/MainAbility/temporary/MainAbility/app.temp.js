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
var _735049e65aa574a26a50a499995befc0;

(() => {
  var e = {
    563: (e, a, o) => {
      var i = o(810);
      $app_define$("@app-application/app", [], (function(e, a, o) {
        i(o, a, e);
        if (a.__esModule && a.default) {
          o.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    810: (e, a, o) => {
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
        var n = {
          onCreate() {
            r.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            r.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = n;
        (a.default || e.exports).manifest = o(73);
      };
    },
    73: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.l3jsdemo","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["tablet","default"],"window":{"designWidth":720,"autoDesignWidth":true},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function o(i) {
    var t = globalThis["__common_module_cache___735049e65aa574a26a50a499995befc0"] ? globalThis["__common_module_cache___735049e65aa574a26a50a499995befc0"][i] : null;
    if (t) {
      return t.exports;
    }
    var r = a[i];
    if (void 0 !== r) {
      return r.exports;
    }
    var n = a[i] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___735049e65aa574a26a50a499995befc0"] && String(i).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_735049e65aa574a26a50a499995befc0"]) {
        switch (globalThis["webpackChunk_735049e65aa574a26a50a499995befc0"].length) {
         case 1:
          return globalThis["webpackChunk_735049e65aa574a26a50a499995befc0"][0][1][e];

         case 2:
          return globalThis["webpackChunk_735049e65aa574a26a50a499995befc0"][0][1][e] || globalThis["webpackChunk_735049e65aa574a26a50a499995befc0"][1][1][e];
        }
      }
    }(i)) {
      globalThis["__common_module_cache___735049e65aa574a26a50a499995befc0"][i] = n;
    }
    e[i](n, n.exports, o);
    return n.exports;
  }
  o.m = e;
  (() => {
    var e = [];
    o.O = (a, i, t, r) => {
      if (!i) {
        var n = 1 / 0;
        for (p = 0; p < e.length; p++) {
          var [i, t, r] = e[p];
          var s = true;
          for (var l = 0; l < i.length; l++) {
            if ((r & 1 === 0 || n >= r) && Object.keys(o.O).every((e => o.O[e](i[l])))) {
              i.splice(l--, 1);
            } else {
              s = false;
              if (r < n) {
                n = r;
              }
            }
          }
          if (s) {
            e.splice(p--, 1);
            var f = t();
            if (void 0 !== f) {
              a = f;
            }
          }
        }
        return a;
      } else {
        r = r || 0;
        for (var p = e.length; p > 0 && e[p - 1][2] > r; p--) {
          e[p] = e[p - 1];
        }
        e[p] = [ i, t, r ];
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
      var [t, r, n] = i;
      var s, l, f = 0;
      for (s in r) {
        if (o.o(r, s)) {
          o.m[s] = r[s];
        }
      }
      if (n) {
        var p = n(o);
      }
      if (a) {
        a(i);
      }
      for (;f < t.length; f++) {
        l = t[f];
        if (o.o(e, l) && e[l]) {
          e[l][0]();
        }
        e[t[f]] = 0;
      }
      return o.O(p);
    };
    var i = globalThis["webpackChunk_735049e65aa574a26a50a499995befc0"] = globalThis["webpackChunk_735049e65aa574a26a50a499995befc0"] || [];
    i.forEach(a.bind(null, 0));
    i.push = a.bind(null, i.push.bind(i));
  })();
  var i = o.O(void 0, [ 216 ], (() => o(563)));
  i = o.O(i);
  _735049e65aa574a26a50a499995befc0 = i;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})