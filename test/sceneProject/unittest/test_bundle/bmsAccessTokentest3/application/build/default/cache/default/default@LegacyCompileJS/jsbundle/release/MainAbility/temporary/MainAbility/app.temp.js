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
var _1f238d5ac21f56105304067776e79835;

(() => {
  var e = {
    118: (e, a, o) => {
      var i = o(349);
      $app_define$("@app-application/app", [], (function(e, a, o) {
        i(o, a, e);
        if (a.__esModule && a.default) {
          o.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    349: (e, a, o) => {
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
        var s = {
          onCreate() {
            t.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            t.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = s;
        (a.default || e.exports).manifest = o(584);
      };
    },
    584: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.bmsaccesstoken1","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":"$string:MainAbility_label","deviceType":["default"],"window":{"autoDesignWidth":false,"designWidth":720},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function o(i) {
    var r = globalThis["__common_module_cache___1f238d5ac21f56105304067776e79835"] ? globalThis["__common_module_cache___1f238d5ac21f56105304067776e79835"][i] : null;
    if (r) {
      return r.exports;
    }
    var t = a[i];
    if (void 0 !== t) {
      return t.exports;
    }
    var s = a[i] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___1f238d5ac21f56105304067776e79835"] && String(i).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_1f238d5ac21f56105304067776e79835"]) {
        switch (globalThis["webpackChunk_1f238d5ac21f56105304067776e79835"].length) {
         case 1:
          return globalThis["webpackChunk_1f238d5ac21f56105304067776e79835"][0][1][e];

         case 2:
          return globalThis["webpackChunk_1f238d5ac21f56105304067776e79835"][0][1][e] || globalThis["webpackChunk_1f238d5ac21f56105304067776e79835"][1][1][e];
        }
      }
    }(i)) {
      globalThis["__common_module_cache___1f238d5ac21f56105304067776e79835"][i] = s;
    }
    e[i](s, s.exports, o);
    return s.exports;
  }
  o.m = e;
  (() => {
    var e = [];
    o.O = (a, i, r, t) => {
      if (!i) {
        var s = 1 / 0;
        for (p = 0; p < e.length; p++) {
          var [i, r, t] = e[p];
          var n = true;
          for (var f = 0; f < i.length; f++) {
            if ((t & 1 === 0 || s >= t) && Object.keys(o.O).every((e => o.O[e](i[f])))) {
              i.splice(f--, 1);
            } else {
              n = false;
              if (t < s) {
                s = t;
              }
            }
          }
          if (n) {
            e.splice(p--, 1);
            var l = r();
            if (void 0 !== l) {
              a = l;
            }
          }
        }
        return a;
      } else {
        t = t || 0;
        for (var p = e.length; p > 0 && e[p - 1][2] > t; p--) {
          e[p] = e[p - 1];
        }
        e[p] = [ i, r, t ];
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
      var [r, t, s] = i;
      var n, f, l = 0;
      for (n in t) {
        if (o.o(t, n)) {
          o.m[n] = t[n];
        }
      }
      if (s) {
        var p = s(o);
      }
      if (a) {
        a(i);
      }
      for (;l < r.length; l++) {
        f = r[l];
        if (o.o(e, f) && e[f]) {
          e[f][0]();
        }
        e[r[l]] = 0;
      }
      return o.O(p);
    };
    var i = globalThis["webpackChunk_1f238d5ac21f56105304067776e79835"] = globalThis["webpackChunk_1f238d5ac21f56105304067776e79835"] || [];
    i.forEach(a.bind(null, 0));
    i.push = a.bind(null, i.push.bind(i));
  })();
  var i = o.O(void 0, [ 216 ], (() => o(118)));
  i = o.O(i);
  _1f238d5ac21f56105304067776e79835 = i;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})