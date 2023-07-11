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
var _bf8db24bff18514cba5fdd6429655f89;

(() => {
  var e = {
    654: (e, f, a) => {
      var o = a(625);
      $app_define$("@app-application/app", [], (function(e, f, a) {
        o(a, f, e);
        if (f.__esModule && f.default) {
          a.exports = f.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    625: (e, f, a) => {
      e.exports = function(e, f, o) {
        "use strict";
        var i = a(555);
        Object.defineProperty(f, "__esModule", {
          value: true
        });
        f.default = void 0;
        var r = i(function(e) {
          var f = "";
          if ([ "system.router", "system.app", "system.prompt", "system.configuration", "system.image", "system.device", "system.mediaquery", "ohos.animator", "system.grid", "system.resource" ].includes(e.replace("@", ""))) {
            return f = o("@app-module/" + e.substring(1));
          }
          var a = e.replace(/@[^.]+.([^.]+)/, "$1");
          if ("undefined" !== typeof (f = requireNapi(a)) && /@ohos/.test(e)) {
            return f;
          }
          if ("undefined" !== typeof ohosplugin && /@ohos/.test(e)) {
            f = ohosplugin;
            for (let e of a.split(".")) {
              if (!(f = f[e])) {
                break;
              }
            }
            if ("undefined" !== typeof f) {
              return f;
            }
          }
          if ("undefined" !== typeof systemplugin) {
            f = systemplugin;
            for (let e of a.split(".")) {
              if (!(f = f[e])) {
                break;
              }
            }
            if ("undefined" !== typeof f) {
              return f;
            }
          }
          return f;
        }("@ohos.hilog"));
        var t = {
          onCreate() {
            r.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            r.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        f.default = t;
        (f.default || e.exports).manifest = a(61);
      };
    },
    61: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.l3jsdemo","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["default"],"window":{"designWidth":720,"autoDesignWidth":false},"pages":["pages/index/index"]}');
    }
  };
  var f = {};
  function a(o) {
    var i = globalThis["__common_module_cache___bf8db24bff18514cba5fdd6429655f89"] ? globalThis["__common_module_cache___bf8db24bff18514cba5fdd6429655f89"][o] : null;
    if (i) {
      return i.exports;
    }
    var r = f[o];
    if (void 0 !== r) {
      return r.exports;
    }
    var t = f[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___bf8db24bff18514cba5fdd6429655f89"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_bf8db24bff18514cba5fdd6429655f89"]) {
        switch (globalThis["webpackChunk_bf8db24bff18514cba5fdd6429655f89"].length) {
         case 1:
          return globalThis["webpackChunk_bf8db24bff18514cba5fdd6429655f89"][0][1][e];

         case 2:
          return globalThis["webpackChunk_bf8db24bff18514cba5fdd6429655f89"][0][1][e] || globalThis["webpackChunk_bf8db24bff18514cba5fdd6429655f89"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___bf8db24bff18514cba5fdd6429655f89"][o] = t;
    }
    e[o](t, t.exports, a);
    return t.exports;
  }
  a.m = e;
  (() => {
    var e = [];
    a.O = (f, o, i, r) => {
      if (!o) {
        var t = 1 / 0;
        for (b = 0; b < e.length; b++) {
          var [o, i, r] = e[b];
          var s = true;
          for (var n = 0; n < o.length; n++) {
            if ((r & 1 === 0 || t >= r) && Object.keys(a.O).every((e => a.O[e](o[n])))) {
              o.splice(n--, 1);
            } else {
              s = false;
              if (r < t) {
                t = r;
              }
            }
          }
          if (s) {
            e.splice(b--, 1);
            var d = i();
            if (void 0 !== d) {
              f = d;
            }
          }
        }
        return f;
      } else {
        r = r || 0;
        for (var b = e.length; b > 0 && e[b - 1][2] > r; b--) {
          e[b] = e[b - 1];
        }
        e[b] = [ o, i, r ];
      }
    };
  })();
  (() => {
    a.o = (e, f) => Object.prototype.hasOwnProperty.call(e, f);
  })();
  (() => {
    var e = {
      920: 0
    };
    a.O.j = f => 0 === e[f];
    var f = (f, o) => {
      var [i, r, t] = o;
      var s, n, d = 0;
      for (s in r) {
        if (a.o(r, s)) {
          a.m[s] = r[s];
        }
      }
      if (t) {
        var b = t(a);
      }
      if (f) {
        f(o);
      }
      for (;d < i.length; d++) {
        n = i[d];
        if (a.o(e, n) && e[n]) {
          e[n][0]();
        }
        e[i[d]] = 0;
      }
      return a.O(b);
    };
    var o = globalThis["webpackChunk_bf8db24bff18514cba5fdd6429655f89"] = globalThis["webpackChunk_bf8db24bff18514cba5fdd6429655f89"] || [];
    o.forEach(f.bind(null, 0));
    o.push = f.bind(null, o.push.bind(o));
  })();
  var o = a.O(void 0, [ 216 ], (() => a(654)));
  o = a.O(o);
  _bf8db24bff18514cba5fdd6429655f89 = o;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})