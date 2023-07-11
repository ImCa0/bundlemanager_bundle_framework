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
var _602d793dbdf8b82c097763ddd3b61486;

(() => {
  var e = {
    620: (e, d, o) => {
      var i = o(624);
      $app_define$("@app-application/app", [], (function(e, d, o) {
        i(o, d, e);
        if (d.__esModule && d.default) {
          o.exports = d.default;
        }
      }));
      $app_bootstrap$("@app-application/app", void 0, void 0);
    },
    624: (e, d, o) => {
      e.exports = function(e, d, i) {
        "use strict";
        var a = o(555);
        Object.defineProperty(d, "__esModule", {
          value: true
        });
        d.default = void 0;
        var r = a(function(e) {
          var d = "";
          if ([ "system.router", "system.app", "system.prompt", "system.configuration", "system.image", "system.device", "system.mediaquery", "ohos.animator", "system.grid", "system.resource" ].includes(e.replace("@", ""))) {
            return d = i("@app-module/" + e.substring(1));
          }
          var o = e.replace(/@[^.]+.([^.]+)/, "$1");
          if ("undefined" !== typeof (d = requireNapi(o)) && /@ohos/.test(e)) {
            return d;
          }
          if ("undefined" !== typeof ohosplugin && /@ohos/.test(e)) {
            d = ohosplugin;
            for (let e of o.split(".")) {
              if (!(d = d[e])) {
                break;
              }
            }
            if ("undefined" !== typeof d) {
              return d;
            }
          }
          if ("undefined" !== typeof systemplugin) {
            d = systemplugin;
            for (let e of o.split(".")) {
              if (!(d = d[e])) {
                break;
              }
            }
            if ("undefined" !== typeof d) {
              return d;
            }
          }
          return d;
        }("@ohos.hilog"));
        var t = {
          onCreate() {
            r.default.info(0, "testTag", "%{public}s", "Application onCreate");
          },
          onDestroy() {
            r.default.info(0, "testTag", "%{public}s", "Application onDestroy");
          }
        };
        d.default = t;
        (d.default || e.exports).manifest = o(919);
      };
    },
    919: e => {
      "use strict";
      e.exports = JSON.parse('{"appID":"com.example.l3jsdemo","versionName":"1.0.0","versionCode":1000000,"minPlatformVersion":9,"appName":".MainAbility","deviceType":["default"],"window":{"designWidth":720,"autoDesignWidth":false},"pages":["pages/index/index"]}');
    }
  };
  var d = {};
  function o(i) {
    var a = globalThis["__common_module_cache___602d793dbdf8b82c097763ddd3b61486"] ? globalThis["__common_module_cache___602d793dbdf8b82c097763ddd3b61486"][i] : null;
    if (a) {
      return a.exports;
    }
    var r = d[i];
    if (void 0 !== r) {
      return r.exports;
    }
    var t = d[i] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___602d793dbdf8b82c097763ddd3b61486"] && String(i).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_602d793dbdf8b82c097763ddd3b61486"]) {
        switch (globalThis["webpackChunk_602d793dbdf8b82c097763ddd3b61486"].length) {
         case 1:
          return globalThis["webpackChunk_602d793dbdf8b82c097763ddd3b61486"][0][1][e];

         case 2:
          return globalThis["webpackChunk_602d793dbdf8b82c097763ddd3b61486"][0][1][e] || globalThis["webpackChunk_602d793dbdf8b82c097763ddd3b61486"][1][1][e];
        }
      }
    }(i)) {
      globalThis["__common_module_cache___602d793dbdf8b82c097763ddd3b61486"][i] = t;
    }
    e[i](t, t.exports, o);
    return t.exports;
  }
  o.m = e;
  (() => {
    var e = [];
    o.O = (d, i, a, r) => {
      if (!i) {
        var t = 1 / 0;
        for (f = 0; f < e.length; f++) {
          var [i, a, r] = e[f];
          var s = true;
          for (var n = 0; n < i.length; n++) {
            if ((r & 1 === 0 || t >= r) && Object.keys(o.O).every((e => o.O[e](i[n])))) {
              i.splice(n--, 1);
            } else {
              s = false;
              if (r < t) {
                t = r;
              }
            }
          }
          if (s) {
            e.splice(f--, 1);
            var l = a();
            if (void 0 !== l) {
              d = l;
            }
          }
        }
        return d;
      } else {
        r = r || 0;
        for (var f = e.length; f > 0 && e[f - 1][2] > r; f--) {
          e[f] = e[f - 1];
        }
        e[f] = [ i, a, r ];
      }
    };
  })();
  (() => {
    o.o = (e, d) => Object.prototype.hasOwnProperty.call(e, d);
  })();
  (() => {
    var e = {
      920: 0
    };
    o.O.j = d => 0 === e[d];
    var d = (d, i) => {
      var [a, r, t] = i;
      var s, n, l = 0;
      for (s in r) {
        if (o.o(r, s)) {
          o.m[s] = r[s];
        }
      }
      if (t) {
        var f = t(o);
      }
      if (d) {
        d(i);
      }
      for (;l < a.length; l++) {
        n = a[l];
        if (o.o(e, n) && e[n]) {
          e[n][0]();
        }
        e[a[l]] = 0;
      }
      return o.O(f);
    };
    var i = globalThis["webpackChunk_602d793dbdf8b82c097763ddd3b61486"] = globalThis["webpackChunk_602d793dbdf8b82c097763ddd3b61486"] || [];
    i.forEach(d.bind(null, 0));
    i.push = d.bind(null, i.push.bind(i));
  })();
  var i = o.O(void 0, [ 216 ], (() => o(620)));
  i = o.O(i);
  _602d793dbdf8b82c097763ddd3b61486 = i;
})();
//# sourceMappingURL=_releaseMap/app.js.map
})(this.__appProto__);
})