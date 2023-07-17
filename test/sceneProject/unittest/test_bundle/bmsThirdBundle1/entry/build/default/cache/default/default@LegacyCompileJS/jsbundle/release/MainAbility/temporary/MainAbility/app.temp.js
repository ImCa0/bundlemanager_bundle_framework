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
var _301fbd6c139e8f487550fc690770e9c0;

(() => {
  var e = {
    908: (e, i, o) => {
      var r = o(307);
      $app_define$("@app-application/app", [], (function(e, i, o) {
        r(o, i, e);
        if (i.__esModule && i.default) {
          o.exports = i.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    307: (e, i, o) => {
      e.exports = function(e, i, r) {
        "use strict";
        var t = o(555);
        Object.defineProperty(i, "__esModule", {
          value: true
        });
        i.default = void 0;
        var a = t(function(e) {
          var i = "";
          if ([ "system.router", "system.app", "system.prompt", "system.configuration", "system.image", "system.device", "system.mediaquery", "ohos.animator", "system.grid", "system.resource" ].includes(e.replace("@", ""))) {
            return i = r("@app-module/" + e.substring(1));
          }
          var o = e.replace(/@[^.]+.([^.]+)/, "$1");
          if ("undefined" !== typeof (i = requireNapi(o)) && /@ohos/.test(e)) {
            return i;
          }
          if ("undefined" !== typeof ohosplugin && /@ohos/.test(e)) {
            i = ohosplugin;
            for (let e of o.split(".")) {
              if (!(i = i[e])) {
                break;
              }
            }
            if ("undefined" !== typeof i) {
              return i;
            }
          }
          if ("undefined" !== typeof systemplugin) {
            i = systemplugin;
            for (let e of o.split(".")) {
              if (!(i = i[e])) {
                break;
              }
            }
            if ("undefined" !== typeof i) {
              return i;
            }
          }
          return i;
        }("@ohos.hilog"));
        var f = {
          onCreate() {
            a.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            a.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        i.default = f;
        (i.default || e.exports).manifest = o(984);
      };
    },
    984: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.third.hiworld.example1","versionName":"1.0","versionCode":1,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["tablet","default","tv","car"],"window":{"designWidth":720,"autoDesignWidth":true},"pages":["pages/index/index"]}');
    }
  };
  var i = {};
  function o(r) {
    var t = globalThis["__common_module_cache___301fbd6c139e8f487550fc690770e9c0"] ? globalThis["__common_module_cache___301fbd6c139e8f487550fc690770e9c0"][r] : null;
    if (t) {
      return t.exports;
    }
    var a = i[r];
    if (void 0 !== a) {
      return a.exports;
    }
    var f = i[r] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___301fbd6c139e8f487550fc690770e9c0"] && String(r).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"]) {
        switch (globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"].length) {
         case 1:
          return globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"][0][1][e];

         case 2:
          return globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"][0][1][e] || globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"][1][1][e];
        }
      }
    }(r)) {
      globalThis["__common_module_cache___301fbd6c139e8f487550fc690770e9c0"][r] = f;
    }
    e[r](f, f.exports, o);
    return f.exports;
  }
  o.m = e;
  (() => {
    var e = [];
    o.O = (i, r, t, a) => {
      if (!r) {
        var f = 1 / 0;
        for (l = 0; l < e.length; l++) {
          var [r, t, a] = e[l];
          var n = true;
          for (var c = 0; c < r.length; c++) {
            if ((a & 1 === 0 || f >= a) && Object.keys(o.O).every((e => o.O[e](r[c])))) {
              r.splice(c--, 1);
            } else {
              n = false;
              if (a < f) {
                f = a;
              }
            }
          }
          if (n) {
            e.splice(l--, 1);
            var s = t();
            if (void 0 !== s) {
              i = s;
            }
          }
        }
        return i;
      } else {
        a = a || 0;
        for (var l = e.length; l > 0 && e[l - 1][2] > a; l--) {
          e[l] = e[l - 1];
        }
        e[l] = [ r, t, a ];
      }
    };
  })();
  (() => {
    o.o = (e, i) => Object.prototype.hasOwnProperty.call(e, i);
  })();
  (() => {
    var e = {
      920: 0
    };
    o.O.j = i => 0 === e[i];
    var i = (i, r) => {
      var [t, a, f] = r;
      var n, c, s = 0;
      for (n in a) {
        if (o.o(a, n)) {
          o.m[n] = a[n];
        }
      }
      if (f) {
        var l = f(o);
      }
      if (i) {
        i(r);
      }
      for (;s < t.length; s++) {
        c = t[s];
        if (o.o(e, c) && e[c]) {
          e[c][0]();
        }
        e[t[s]] = 0;
      }
      return o.O(l);
    };
    var r = globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"] = globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"] || [];
    r.forEach(i.bind(null, 0));
    r.push = i.bind(null, r.push.bind(r));
  })();
  var r = o.O(void 0, [ 216 ], (() => o(908)));
  r = o.O(r);
  _301fbd6c139e8f487550fc690770e9c0 = r;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})