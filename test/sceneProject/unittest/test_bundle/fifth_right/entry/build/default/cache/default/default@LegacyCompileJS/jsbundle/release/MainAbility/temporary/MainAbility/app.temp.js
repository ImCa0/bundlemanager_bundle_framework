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
var _2bc0a3b74d19dfaa47a9255f6fc3dcc1;

(() => {
  var e = {
    890: (e, a, o) => {
      var i = o(223);
      $app_define$("@app-application/app", [], (function(e, a, o) {
        i(o, a, e);
        if (a.__esModule && a.default) {
          o.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    223: (e, a, o) => {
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
        var f = {
          onCreate() {
            r.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            r.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = f;
        (a.default || e.exports).manifest = o(135);
      };
    },
    135: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.l3jsdemo","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["tablet","default"],"window":{"designWidth":720,"autoDesignWidth":true},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function o(i) {
    var t = globalThis["__common_module_cache___2bc0a3b74d19dfaa47a9255f6fc3dcc1"] ? globalThis["__common_module_cache___2bc0a3b74d19dfaa47a9255f6fc3dcc1"][i] : null;
    if (t) {
      return t.exports;
    }
    var r = a[i];
    if (void 0 !== r) {
      return r.exports;
    }
    var f = a[i] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___2bc0a3b74d19dfaa47a9255f6fc3dcc1"] && String(i).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_2bc0a3b74d19dfaa47a9255f6fc3dcc1"]) {
        switch (globalThis["webpackChunk_2bc0a3b74d19dfaa47a9255f6fc3dcc1"].length) {
         case 1:
          return globalThis["webpackChunk_2bc0a3b74d19dfaa47a9255f6fc3dcc1"][0][1][e];

         case 2:
          return globalThis["webpackChunk_2bc0a3b74d19dfaa47a9255f6fc3dcc1"][0][1][e] || globalThis["webpackChunk_2bc0a3b74d19dfaa47a9255f6fc3dcc1"][1][1][e];
        }
      }
    }(i)) {
      globalThis["__common_module_cache___2bc0a3b74d19dfaa47a9255f6fc3dcc1"][i] = f;
    }
    e[i](f, f.exports, o);
    return f.exports;
  }
  o.m = e;
  (() => {
    var e = [];
    o.O = (a, i, t, r) => {
      if (!i) {
        var f = 1 / 0;
        for (d = 0; d < e.length; d++) {
          var [i, t, r] = e[d];
          var c = true;
          for (var n = 0; n < i.length; n++) {
            if ((r & 1 === 0 || f >= r) && Object.keys(o.O).every((e => o.O[e](i[n])))) {
              i.splice(n--, 1);
            } else {
              c = false;
              if (r < f) {
                f = r;
              }
            }
          }
          if (c) {
            e.splice(d--, 1);
            var s = t();
            if (void 0 !== s) {
              a = s;
            }
          }
        }
        return a;
      } else {
        r = r || 0;
        for (var d = e.length; d > 0 && e[d - 1][2] > r; d--) {
          e[d] = e[d - 1];
        }
        e[d] = [ i, t, r ];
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
      var [t, r, f] = i;
      var c, n, s = 0;
      for (c in r) {
        if (o.o(r, c)) {
          o.m[c] = r[c];
        }
      }
      if (f) {
        var d = f(o);
      }
      if (a) {
        a(i);
      }
      for (;s < t.length; s++) {
        n = t[s];
        if (o.o(e, n) && e[n]) {
          e[n][0]();
        }
        e[t[s]] = 0;
      }
      return o.O(d);
    };
    var i = globalThis["webpackChunk_2bc0a3b74d19dfaa47a9255f6fc3dcc1"] = globalThis["webpackChunk_2bc0a3b74d19dfaa47a9255f6fc3dcc1"] || [];
    i.forEach(a.bind(null, 0));
    i.push = a.bind(null, i.push.bind(i));
  })();
  var i = o.O(void 0, [ 216 ], (() => o(890)));
  i = o.O(i);
  _2bc0a3b74d19dfaa47a9255f6fc3dcc1 = i;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})