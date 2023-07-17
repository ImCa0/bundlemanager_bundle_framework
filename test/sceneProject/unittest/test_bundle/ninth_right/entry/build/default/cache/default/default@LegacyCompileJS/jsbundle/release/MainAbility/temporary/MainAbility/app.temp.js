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
var _939c3ead4a1ce8f80e06aadf8771ae31;

(() => {
  var e = {
    9: (e, a, o) => {
      var i = o(244);
      $app_define$("@app-application/app", [], (function(e, a, o) {
        i(o, a, e);
        if (a.__esModule && a.default) {
          o.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    244: (e, a, o) => {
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
        (a.default || e.exports).manifest = o(699);
      };
    },
    699: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.l3jsdemo","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["default"],"window":{"designWidth":720,"autoDesignWidth":false},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function o(i) {
    var r = globalThis["__common_module_cache___939c3ead4a1ce8f80e06aadf8771ae31"] ? globalThis["__common_module_cache___939c3ead4a1ce8f80e06aadf8771ae31"][i] : null;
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
    if (globalThis["__common_module_cache___939c3ead4a1ce8f80e06aadf8771ae31"] && String(i).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"]) {
        switch (globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"].length) {
         case 1:
          return globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"][0][1][e];

         case 2:
          return globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"][0][1][e] || globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"][1][1][e];
        }
      }
    }(i)) {
      globalThis["__common_module_cache___939c3ead4a1ce8f80e06aadf8771ae31"][i] = s;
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
        for (c = 0; c < e.length; c++) {
          var [i, r, t] = e[c];
          var f = true;
          for (var n = 0; n < i.length; n++) {
            if ((t & 1 === 0 || s >= t) && Object.keys(o.O).every((e => o.O[e](i[n])))) {
              i.splice(n--, 1);
            } else {
              f = false;
              if (t < s) {
                s = t;
              }
            }
          }
          if (f) {
            e.splice(c--, 1);
            var l = r();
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
        e[c] = [ i, r, t ];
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
      var f, n, l = 0;
      for (f in t) {
        if (o.o(t, f)) {
          o.m[f] = t[f];
        }
      }
      if (s) {
        var c = s(o);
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
      return o.O(c);
    };
    var i = globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"] = globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"] || [];
    i.forEach(a.bind(null, 0));
    i.push = a.bind(null, i.push.bind(i));
  })();
  var i = o.O(void 0, [ 216 ], (() => o(9)));
  i = o.O(i);
  _939c3ead4a1ce8f80e06aadf8771ae31 = i;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})