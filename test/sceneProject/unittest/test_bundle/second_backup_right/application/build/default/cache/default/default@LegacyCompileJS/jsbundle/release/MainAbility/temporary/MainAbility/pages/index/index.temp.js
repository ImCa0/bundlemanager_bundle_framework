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
var _790b3c2b13ac951fd66164d5f3d897d9;

(() => {
  var t = {
    501: t => {
      t.exports = {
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
    161: t => {
      t.exports = {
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
    700: t => {
      t.exports = function(t, e, a) {
        "use strict";
        Object.defineProperty(e, "__esModule", {
          value: true
        });
        e.default = void 0;
        var o = {
          data: {
            title: ""
          },
          onInit() {
            this.title = this.$t("strings.world");
          }
        };
        e.default = o;
        var i = e.default || t.exports;
        var d = [ "public", "protected", "private" ];
        if (i.data && d.some((function(t) {
          return i[t];
        }))) {
          throw new Error("For VM objects, attribute data must not coexist with public, protected, or private. Please replace data with public.");
        } else if (!i.data) {
          i.data = {};
          i._descriptor = {};
          d.forEach((function(t) {
            var e = typeof i[t];
            if ("object" === e) {
              i.data = Object.assign(i.data, i[t]);
              for (var a in i[t]) {
                i._descriptor[a] = {
                  access: t
                };
              }
            } else if ("function" === e) {
              console.warn("For VM objects, attribute " + t + " value must not be a function. Change the value to an object.");
            }
          }));
        }
      };
    }
  };
  var e = {};
  function a(o) {
    var i = globalThis["__common_module_cache___790b3c2b13ac951fd66164d5f3d897d9"] ? globalThis["__common_module_cache___790b3c2b13ac951fd66164d5f3d897d9"][o] : null;
    if (i) {
      return i.exports;
    }
    var d = e[o];
    if (void 0 !== d) {
      return d.exports;
    }
    var n = e[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___790b3c2b13ac951fd66164d5f3d897d9"] && String(o).indexOf("?name=") < 0 && function(t) {
      if (globalThis["webpackChunk_790b3c2b13ac951fd66164d5f3d897d9"]) {
        switch (globalThis["webpackChunk_790b3c2b13ac951fd66164d5f3d897d9"].length) {
         case 1:
          return globalThis["webpackChunk_790b3c2b13ac951fd66164d5f3d897d9"][0][1][t];

         case 2:
          return globalThis["webpackChunk_790b3c2b13ac951fd66164d5f3d897d9"][0][1][t] || globalThis["webpackChunk_790b3c2b13ac951fd66164d5f3d897d9"][1][1][t];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___790b3c2b13ac951fd66164d5f3d897d9"][o] = n;
    }
    t[o](n, n.exports, a);
    return n.exports;
  }
  (() => {
    var t = a(161);
    var e = a(501);
    var o = a(700);
    $app_define$("@app-component/index", [], (function(a, i, d) {
      o(d, i, a);
      if (i.__esModule && i.default) {
        d.exports = i.default;
      }
      d.exports.template = t;
      d.exports.style = e;
    }));
    $app_bootstrap$("@app-component/index", void 0, void 0);
  })();
  _790b3c2b13ac951fd66164d5f3d897d9 = {};
})();
//# sourceMappingURL=../../_releaseMap/pages/index/index.js.map
})(this.__appProto__);
})