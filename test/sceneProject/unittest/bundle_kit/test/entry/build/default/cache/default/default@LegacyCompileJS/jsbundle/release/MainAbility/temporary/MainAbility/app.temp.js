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
var _1aac31354980823655ecee73a0232f45;

(() => {
  var e = {
    626: (e, a, i) => {
      var o = i(1);
      $app_define$("@app-application/app", [], (function(e, a, i) {
        o(i, a, e);
        if (a.__esModule && a.default) {
          i.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    1: (e, a, i) => {
      e.exports = function(e, a, o) {
        "use strict";
        var t = i(555);
        Object.defineProperty(a, "__esModule", {
          value: true
        });
        a.default = void 0;
        var r = t(function(e) {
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
            r.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            r.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = n;
        (a.default || e.exports).manifest = i(898);
      };
    },
    898: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.bundlekit.test","versionName":"1.0.0.1","versionCode":1001,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["tablet","default"],"window":{"autoDesignWidth":false,"designWidth":720},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function i(o) {
    var t = globalThis["__common_module_cache___1aac31354980823655ecee73a0232f45"] ? globalThis["__common_module_cache___1aac31354980823655ecee73a0232f45"][o] : null;
    if (t) {
      return t.exports;
    }
    var r = a[o];
    if (void 0 !== r) {
      return r.exports;
    }
    var n = a[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___1aac31354980823655ecee73a0232f45"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_1aac31354980823655ecee73a0232f45"]) {
        switch (globalThis["webpackChunk_1aac31354980823655ecee73a0232f45"].length) {
         case 1:
          return globalThis["webpackChunk_1aac31354980823655ecee73a0232f45"][0][1][e];

         case 2:
          return globalThis["webpackChunk_1aac31354980823655ecee73a0232f45"][0][1][e] || globalThis["webpackChunk_1aac31354980823655ecee73a0232f45"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___1aac31354980823655ecee73a0232f45"][o] = n;
    }
    e[o](n, n.exports, i);
    return n.exports;
  }
  i.m = e;
  (() => {
    var e = [];
    i.O = (a, o, t, r) => {
      if (!o) {
        var n = 1 / 0;
        for (c = 0; c < e.length; c++) {
          var [o, t, r] = e[c];
          var s = true;
          for (var l = 0; l < o.length; l++) {
            if ((r & 1 === 0 || n >= r) && Object.keys(i.O).every((e => i.O[e](o[l])))) {
              o.splice(l--, 1);
            } else {
              s = false;
              if (r < n) {
                n = r;
              }
            }
          }
          if (s) {
            e.splice(c--, 1);
            var f = t();
            if (void 0 !== f) {
              a = f;
            }
          }
        }
        return a;
      } else {
        r = r || 0;
        for (var c = e.length; c > 0 && e[c - 1][2] > r; c--) {
          e[c] = e[c - 1];
        }
        e[c] = [ o, t, r ];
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
      var [t, r, n] = o;
      var s, l, f = 0;
      for (s in r) {
        if (i.o(r, s)) {
          i.m[s] = r[s];
        }
      }
      if (n) {
        var c = n(i);
      }
      if (a) {
        a(o);
      }
      for (;f < t.length; f++) {
        l = t[f];
        if (i.o(e, l) && e[l]) {
          e[l][0]();
        }
        e[t[f]] = 0;
      }
      return i.O(c);
    };
    var o = globalThis["webpackChunk_1aac31354980823655ecee73a0232f45"] = globalThis["webpackChunk_1aac31354980823655ecee73a0232f45"] || [];
    o.forEach(a.bind(null, 0));
    o.push = a.bind(null, o.push.bind(o));
  })();
  var o = i.O(void 0, [ 216 ], (() => i(626)));
  o = i.O(o);
  _1aac31354980823655ecee73a0232f45 = o;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})