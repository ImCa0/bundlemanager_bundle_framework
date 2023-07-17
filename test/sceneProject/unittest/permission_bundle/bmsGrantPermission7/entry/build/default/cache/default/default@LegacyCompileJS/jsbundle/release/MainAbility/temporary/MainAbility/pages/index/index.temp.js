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
var _810d2d355ca1ce7c9cc49939814b8f3a;

(() => {
  var e = {
    776: e => {
      e.exports = {
        ".container": {
          display: "flex",
          flexDirection: "column",
          justifyContent: "center",
          alignItems: "center",
          left: "0px",
          top: "0px",
          width: "100%",
          height: "100%"
        },
        ".title": {
          fontSize: "60px",
          textAlign: "center",
          width: "100%",
          height: "40%",
          marginTop: "10px",
          marginRight: "10px",
          marginBottom: "10px",
          marginLeft: "10px"
        },
        "@MEDIA": [ {
          condition: "screen and (orientation: landscape)",
          ".title": {
            fontSize: "60px"
          }
        }, {
          condition: "screen and (device-type: tablet) and (orientation: landscape)",
          ".title": {
            fontSize: "100px"
          }
        } ]
      };
    },
    514: e => {
      e.exports = {
        attr: {},
        type: "div",
        classList: [ "container" ],
        children: [ {
          attr: {
            value: function() {
              return this.$t("strings.hello") + decodeURI("") + decodeURI("%20") + decodeURI("") + this.title;
            }
          },
          type: "text",
          classList: [ "title" ]
        } ]
      };
    },
    645: e => {
      e.exports = function(e, t, c) {
        "use strict";
        Object.defineProperty(t, "__esModule", {
          value: true
        });
        t.default = void 0;
        var a = {
          data: {
            title: ""
          },
          onInit() {
            this.title = this.$t("strings.world");
          }
        };
        t.default = a;
        var o = t.default || e.exports;
        var i = [ "public", "protected", "private" ];
        if (o.data && i.some((function(e) {
          return o[e];
        }))) {
          throw new Error("For VM objects, attribute data must not coexist with public, protected, or private. Please replace data with public.");
        } else if (!o.data) {
          o.data = {};
          o._descriptor = {};
          i.forEach((function(e) {
            var t = typeof o[e];
            if ("object" === t) {
              o.data = Object.assign(o.data, o[e]);
              for (var c in o[e]) {
                o._descriptor[c] = {
                  access: e
                };
              }
            } else if ("function" === t) {
              console.warn("For VM objects, attribute " + e + " value must not be a function. Change the value to an object.");
            }
          }));
        }
      };
    }
  };
  var t = {};
  function c(a) {
    var o = globalThis["__common_module_cache___810d2d355ca1ce7c9cc49939814b8f3a"] ? globalThis["__common_module_cache___810d2d355ca1ce7c9cc49939814b8f3a"][a] : null;
    if (o) {
      return o.exports;
    }
    var i = t[a];
    if (void 0 !== i) {
      return i.exports;
    }
    var n = t[a] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___810d2d355ca1ce7c9cc49939814b8f3a"] && String(a).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"]) {
        switch (globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"].length) {
         case 1:
          return globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"][0][1][e];

         case 2:
          return globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"][0][1][e] || globalThis["webpackChunk_810d2d355ca1ce7c9cc49939814b8f3a"][1][1][e];
        }
      }
    }(a)) {
      globalThis["__common_module_cache___810d2d355ca1ce7c9cc49939814b8f3a"][a] = n;
    }
    e[a](n, n.exports, c);
    return n.exports;
  }
  (() => {
    var e = c(514);
    var t = c(776);
    var a = c(645);
    $app_define$("@app-component/index", [], (function(c, o, i) {
      a(i, o, c);
      if (o.__esModule && o.default) {
        i.exports = o.default;
      }
      i.exports.template = e;
      i.exports.style = t;
    }));
    $app_bootstrap$("@app-component/index", void 0, void 0);
  })();
  _810d2d355ca1ce7c9cc49939814b8f3a = {};
})();
//# sourceMappingURL=../../_releaseMap/pages/index/index.js.map
})(this.__appProto__);
})