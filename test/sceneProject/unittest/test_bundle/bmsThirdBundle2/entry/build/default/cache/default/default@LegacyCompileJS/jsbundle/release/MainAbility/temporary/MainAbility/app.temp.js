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
var _26ebfae4cf7ae6592bb31004b374e460;

(() => {
  var e = {
    74: (e, a, i) => {
      var o = i(564);
      $app_define$("@app-application/app", [], (function(e, a, i) {
        o(i, a, e);
        if (a.__esModule && a.default) {
          i.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    564: (e, a, i) => {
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
        (a.default || e.exports).manifest = i(621);
      };
    },
    621: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.third.hiworld.example1","versionName":"1.0","versionCode":1,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["tablet","default","tv","car"],"window":{"designWidth":720,"autoDesignWidth":true},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function i(o) {
    var r = globalThis["__common_module_cache___26ebfae4cf7ae6592bb31004b374e460"] ? globalThis["__common_module_cache___26ebfae4cf7ae6592bb31004b374e460"][o] : null;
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
    if (globalThis["__common_module_cache___26ebfae4cf7ae6592bb31004b374e460"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_26ebfae4cf7ae6592bb31004b374e460"]) {
        switch (globalThis["webpackChunk_26ebfae4cf7ae6592bb31004b374e460"].length) {
         case 1:
          return globalThis["webpackChunk_26ebfae4cf7ae6592bb31004b374e460"][0][1][e];

         case 2:
          return globalThis["webpackChunk_26ebfae4cf7ae6592bb31004b374e460"][0][1][e] || globalThis["webpackChunk_26ebfae4cf7ae6592bb31004b374e460"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___26ebfae4cf7ae6592bb31004b374e460"][o] = n;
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
          var f = true;
          for (var s = 0; s < o.length; s++) {
            if ((t & 1 === 0 || n >= t) && Object.keys(i.O).every((e => i.O[e](o[s])))) {
              o.splice(s--, 1);
            } else {
              f = false;
              if (t < n) {
                n = t;
              }
            }
          }
          if (f) {
            e.splice(l--, 1);
            var b = r();
            if (void 0 !== b) {
              a = b;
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
      var f, s, b = 0;
      for (f in t) {
        if (i.o(t, f)) {
          i.m[f] = t[f];
        }
      }
      if (n) {
        var l = n(i);
      }
      if (a) {
        a(o);
      }
      for (;b < r.length; b++) {
        s = r[b];
        if (i.o(e, s) && e[s]) {
          e[s][0]();
        }
        e[r[b]] = 0;
      }
      return i.O(l);
    };
    var o = globalThis["webpackChunk_26ebfae4cf7ae6592bb31004b374e460"] = globalThis["webpackChunk_26ebfae4cf7ae6592bb31004b374e460"] || [];
    o.forEach(a.bind(null, 0));
    o.push = a.bind(null, o.push.bind(o));
  })();
  var o = i.O(void 0, [ 216 ], (() => i(74)));
  o = i.O(o);
  _26ebfae4cf7ae6592bb31004b374e460 = o;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})