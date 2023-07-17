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
var _aabbddb7747057242929c1b3555617ba;

(() => {
  var e = {
    489: (e, a, o) => {
      var i = o(382);
      $app_define$("@app-application/app", [], (function(e, a, o) {
        i(o, a, e);
        if (a.__esModule && a.default) {
          o.exports = a.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    382: (e, a, o) => {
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
        var b = {
          onCreate() {
            r.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            r.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        a.default = b;
        (a.default || e.exports).manifest = o(625);
      };
    },
    625: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.l3jsdemo","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":"$string:MainAbility_label","deviceType":["tablet","default"],"window":{"designWidth":720,"autoDesignWidth":false},"pages":["pages/index/index"]}');
    }
  };
  var a = {};
  function o(i) {
    var t = globalThis["__common_module_cache___aabbddb7747057242929c1b3555617ba"] ? globalThis["__common_module_cache___aabbddb7747057242929c1b3555617ba"][i] : null;
    if (t) {
      return t.exports;
    }
    var r = a[i];
    if (void 0 !== r) {
      return r.exports;
    }
    var b = a[i] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___aabbddb7747057242929c1b3555617ba"] && String(i).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_aabbddb7747057242929c1b3555617ba"]) {
        switch (globalThis["webpackChunk_aabbddb7747057242929c1b3555617ba"].length) {
         case 1:
          return globalThis["webpackChunk_aabbddb7747057242929c1b3555617ba"][0][1][e];

         case 2:
          return globalThis["webpackChunk_aabbddb7747057242929c1b3555617ba"][0][1][e] || globalThis["webpackChunk_aabbddb7747057242929c1b3555617ba"][1][1][e];
        }
      }
    }(i)) {
      globalThis["__common_module_cache___aabbddb7747057242929c1b3555617ba"][i] = b;
    }
    e[i](b, b.exports, o);
    return b.exports;
  }
  o.m = e;
  (() => {
    var e = [];
    o.O = (a, i, t, r) => {
      if (!i) {
        var b = 1 / 0;
        for (d = 0; d < e.length; d++) {
          var [i, t, r] = e[d];
          var s = true;
          for (var n = 0; n < i.length; n++) {
            if ((r & 1 === 0 || b >= r) && Object.keys(o.O).every((e => o.O[e](i[n])))) {
              i.splice(n--, 1);
            } else {
              s = false;
              if (r < b) {
                b = r;
              }
            }
          }
          if (s) {
            e.splice(d--, 1);
            var l = t();
            if (void 0 !== l) {
              a = l;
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
      var [t, r, b] = i;
      var s, n, l = 0;
      for (s in r) {
        if (o.o(r, s)) {
          o.m[s] = r[s];
        }
      }
      if (b) {
        var d = b(o);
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
      return o.O(d);
    };
    var i = globalThis["webpackChunk_aabbddb7747057242929c1b3555617ba"] = globalThis["webpackChunk_aabbddb7747057242929c1b3555617ba"] || [];
    i.forEach(a.bind(null, 0));
    i.push = a.bind(null, i.push.bind(i));
  })();
  var i = o.O(void 0, [ 216 ], (() => o(489)));
  i = o.O(i);
  _aabbddb7747057242929c1b3555617ba = i;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})