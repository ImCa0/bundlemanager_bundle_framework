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
var _2cdfebd06b147aab6ab9bb2c54eb192d;

(() => {
  var e = {
    896: (e, a, b) => {
      var o = b(133);
      $app_define$("@app-application/app", [], (function(e, a, b) {
        o(b, a, e);
        if (a.__esModule && a.default) {
          b.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    133: (e, a, b) => {
      e.exports = function(e, a, o) {
        "use strict";
        var i = b(555);
        Object.defineProperty(a, "__esModule", {
          value: true
        });
        a.default = void 0;
        var r = i(function(e) {
          var a = "";
          if ([ "system.router", "system.app", "system.prompt", "system.configuration", "system.image", "system.device", "system.mediaquery", "ohos.animator", "system.grid", "system.resource" ].includes(e.replace("@", ""))) {
            return a = o("@app-module/" + e.substring(1));
          }
          var b = e.replace(/@[^.]+.([^.]+)/, "$1");
          if ("undefined" !== typeof (a = requireNapi(b)) && /@ohos/.test(e)) {
            return a;
          }
          if ("undefined" !== typeof ohosplugin && /@ohos/.test(e)) {
            a = ohosplugin;
            for (let e of b.split(".")) {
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
            for (let e of b.split(".")) {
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
        var t = {
          onCreate() {
            r.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            r.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = t;
        (a.default || e.exports).manifest = b(995);
      };
    },
    995: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.l3jsdemo","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["default"],"window":{"designWidth":720,"autoDesignWidth":false},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function b(o) {
    var i = globalThis["__common_module_cache___2cdfebd06b147aab6ab9bb2c54eb192d"] ? globalThis["__common_module_cache___2cdfebd06b147aab6ab9bb2c54eb192d"][o] : null;
    if (i) {
      return i.exports;
    }
    var r = a[o];
    if (void 0 !== r) {
      return r.exports;
    }
    var t = a[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___2cdfebd06b147aab6ab9bb2c54eb192d"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_2cdfebd06b147aab6ab9bb2c54eb192d"]) {
        switch (globalThis["webpackChunk_2cdfebd06b147aab6ab9bb2c54eb192d"].length) {
         case 1:
          return globalThis["webpackChunk_2cdfebd06b147aab6ab9bb2c54eb192d"][0][1][e];

         case 2:
          return globalThis["webpackChunk_2cdfebd06b147aab6ab9bb2c54eb192d"][0][1][e] || globalThis["webpackChunk_2cdfebd06b147aab6ab9bb2c54eb192d"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___2cdfebd06b147aab6ab9bb2c54eb192d"][o] = t;
    }
    e[o](t, t.exports, b);
    return t.exports;
  }
  b.m = e;
  (() => {
    var e = [];
    b.O = (a, o, i, r) => {
      if (!o) {
        var t = 1 / 0;
        for (l = 0; l < e.length; l++) {
          var [o, i, r] = e[l];
          var s = true;
          for (var n = 0; n < o.length; n++) {
            if ((r & 1 === 0 || t >= r) && Object.keys(b.O).every((e => b.O[e](o[n])))) {
              o.splice(n--, 1);
            } else {
              s = false;
              if (r < t) {
                t = r;
              }
            }
          }
          if (s) {
            e.splice(l--, 1);
            var d = i();
            if (void 0 !== d) {
              a = d;
            }
          }
        }
        return a;
      } else {
        r = r || 0;
        for (var l = e.length; l > 0 && e[l - 1][2] > r; l--) {
          e[l] = e[l - 1];
        }
        e[l] = [ o, i, r ];
      }
    };
  })();
  (() => {
    b.o = (e, a) => Object.prototype.hasOwnProperty.call(e, a);
  })();
  (() => {
    var e = {
      920: 0
    };
    b.O.j = a => 0 === e[a];
    var a = (a, o) => {
      var [i, r, t] = o;
      var s, n, d = 0;
      for (s in r) {
        if (b.o(r, s)) {
          b.m[s] = r[s];
        }
      }
      if (t) {
        var l = t(b);
      }
      if (a) {
        a(o);
      }
      for (;d < i.length; d++) {
        n = i[d];
        if (b.o(e, n) && e[n]) {
          e[n][0]();
        }
        e[i[d]] = 0;
      }
      return b.O(l);
    };
    var o = globalThis["webpackChunk_2cdfebd06b147aab6ab9bb2c54eb192d"] = globalThis["webpackChunk_2cdfebd06b147aab6ab9bb2c54eb192d"] || [];
    o.forEach(a.bind(null, 0));
    o.push = a.bind(null, o.push.bind(o));
  })();
  var o = b.O(void 0, [ 216 ], (() => b(896)));
  o = b.O(o);
  _2cdfebd06b147aab6ab9bb2c54eb192d = o;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})