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
var _3df8f690494081d6db5ec78661bcae6c;

(() => {
  var e = {
    912: (e, a, i) => {
      var o = i(290);
      $app_define$("@app-application/app", [], (function(e, a, i) {
        o(i, a, e);
        if (a.__esModule && a.default) {
          i.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    290: (e, a, i) => {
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
        var s = {
          onCreate() {
            t.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            t.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = s;
        (a.default || e.exports).manifest = i(64);
      };
    },
    64: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.bmsgrantpermission","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["tablet","default"],"window":{"designWidth":720,"autoDesignWidth":false},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function i(o) {
    var r = globalThis["__common_module_cache___3df8f690494081d6db5ec78661bcae6c"] ? globalThis["__common_module_cache___3df8f690494081d6db5ec78661bcae6c"][o] : null;
    if (r) {
      return r.exports;
    }
    var t = a[o];
    if (void 0 !== t) {
      return t.exports;
    }
    var s = a[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___3df8f690494081d6db5ec78661bcae6c"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_3df8f690494081d6db5ec78661bcae6c"]) {
        switch (globalThis["webpackChunk_3df8f690494081d6db5ec78661bcae6c"].length) {
         case 1:
          return globalThis["webpackChunk_3df8f690494081d6db5ec78661bcae6c"][0][1][e];

         case 2:
          return globalThis["webpackChunk_3df8f690494081d6db5ec78661bcae6c"][0][1][e] || globalThis["webpackChunk_3df8f690494081d6db5ec78661bcae6c"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___3df8f690494081d6db5ec78661bcae6c"][o] = s;
    }
    e[o](s, s.exports, i);
    return s.exports;
  }
  i.m = e;
  (() => {
    var e = [];
    i.O = (a, o, r, t) => {
      if (!o) {
        var s = 1 / 0;
        for (d = 0; d < e.length; d++) {
          var [o, r, t] = e[d];
          var n = true;
          for (var f = 0; f < o.length; f++) {
            if ((t & 1 === 0 || s >= t) && Object.keys(i.O).every((e => i.O[e](o[f])))) {
              o.splice(f--, 1);
            } else {
              n = false;
              if (t < s) {
                s = t;
              }
            }
          }
          if (n) {
            e.splice(d--, 1);
            var c = r();
            if (void 0 !== c) {
              a = c;
            }
          }
        }
        return a;
      } else {
        t = t || 0;
        for (var d = e.length; d > 0 && e[d - 1][2] > t; d--) {
          e[d] = e[d - 1];
        }
        e[d] = [ o, r, t ];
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
      var [r, t, s] = o;
      var n, f, c = 0;
      for (n in t) {
        if (i.o(t, n)) {
          i.m[n] = t[n];
        }
      }
      if (s) {
        var d = s(i);
      }
      if (a) {
        a(o);
      }
      for (;c < r.length; c++) {
        f = r[c];
        if (i.o(e, f) && e[f]) {
          e[f][0]();
        }
        e[r[c]] = 0;
      }
      return i.O(d);
    };
    var o = globalThis["webpackChunk_3df8f690494081d6db5ec78661bcae6c"] = globalThis["webpackChunk_3df8f690494081d6db5ec78661bcae6c"] || [];
    o.forEach(a.bind(null, 0));
    o.push = a.bind(null, o.push.bind(o));
  })();
  var o = i.O(void 0, [ 216 ], (() => i(912)));
  o = i.O(o);
  _3df8f690494081d6db5ec78661bcae6c = o;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})