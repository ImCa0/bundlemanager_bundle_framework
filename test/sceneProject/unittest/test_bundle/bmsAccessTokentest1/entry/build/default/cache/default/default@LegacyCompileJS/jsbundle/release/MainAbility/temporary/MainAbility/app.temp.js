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
var _3fa14e4e1e731d7846c0c5e2b7c7c189;

(() => {
  var e = {
    749: (e, a, o) => {
      var i = o(31);
      $app_define$("@app-application/app", [], (function(e, a, o) {
        i(o, a, e);
        if (a.__esModule && a.default) {
          o.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    31: (e, a, o) => {
      e.exports = function(e, a, i) {
        "use strict";
        var t = o(555);
        Object.defineProperty(a, "__esModule", {
          value: true
        });
        a.default = void 0;
        var c = t(function(e) {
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
        var r = {
          onCreate() {
            c.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            c.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = r;
        (a.default || e.exports).manifest = o(552);
      };
    },
    552: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.bmsaccesstoken1","versionName":"1.0","versionCode":1,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["tablet","default"],"window":{"autoDesignWidth":false,"designWidth":720},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function o(i) {
    var t = globalThis["__common_module_cache___3fa14e4e1e731d7846c0c5e2b7c7c189"] ? globalThis["__common_module_cache___3fa14e4e1e731d7846c0c5e2b7c7c189"][i] : null;
    if (t) {
      return t.exports;
    }
    var c = a[i];
    if (void 0 !== c) {
      return c.exports;
    }
    var r = a[i] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___3fa14e4e1e731d7846c0c5e2b7c7c189"] && String(i).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_3fa14e4e1e731d7846c0c5e2b7c7c189"]) {
        switch (globalThis["webpackChunk_3fa14e4e1e731d7846c0c5e2b7c7c189"].length) {
         case 1:
          return globalThis["webpackChunk_3fa14e4e1e731d7846c0c5e2b7c7c189"][0][1][e];

         case 2:
          return globalThis["webpackChunk_3fa14e4e1e731d7846c0c5e2b7c7c189"][0][1][e] || globalThis["webpackChunk_3fa14e4e1e731d7846c0c5e2b7c7c189"][1][1][e];
        }
      }
    }(i)) {
      globalThis["__common_module_cache___3fa14e4e1e731d7846c0c5e2b7c7c189"][i] = r;
    }
    e[i](r, r.exports, o);
    return r.exports;
  }
  o.m = e;
  (() => {
    var e = [];
    o.O = (a, i, t, c) => {
      if (!i) {
        var r = 1 / 0;
        for (f = 0; f < e.length; f++) {
          var [i, t, c] = e[f];
          var s = true;
          for (var n = 0; n < i.length; n++) {
            if ((c & 1 === 0 || r >= c) && Object.keys(o.O).every((e => o.O[e](i[n])))) {
              i.splice(n--, 1);
            } else {
              s = false;
              if (c < r) {
                r = c;
              }
            }
          }
          if (s) {
            e.splice(f--, 1);
            var l = t();
            if (void 0 !== l) {
              a = l;
            }
          }
        }
        return a;
      } else {
        c = c || 0;
        for (var f = e.length; f > 0 && e[f - 1][2] > c; f--) {
          e[f] = e[f - 1];
        }
        e[f] = [ i, t, c ];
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
      var [t, c, r] = i;
      var s, n, l = 0;
      for (s in c) {
        if (o.o(c, s)) {
          o.m[s] = c[s];
        }
      }
      if (r) {
        var f = r(o);
      }
      if (a) {
        a(i);
      }
      for (;l < t.length; l++) {
        n = t[l];
        if (o.o(e, n) && e[n]) {
          e[n][0]();
        }
        e[t[l]] = 0;
      }
      return o.O(f);
    };
    var i = globalThis["webpackChunk_3fa14e4e1e731d7846c0c5e2b7c7c189"] = globalThis["webpackChunk_3fa14e4e1e731d7846c0c5e2b7c7c189"] || [];
    i.forEach(a.bind(null, 0));
    i.push = a.bind(null, i.push.bind(i));
  })();
  var i = o.O(void 0, [ 216 ], (() => o(749)));
  i = o.O(i);
  _3fa14e4e1e731d7846c0c5e2b7c7c189 = i;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})