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
    474: e => {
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
    464: e => {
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
    167: e => {
      e.exports = function(e, t, c) {
        "use strict";
        Object.defineProperty(t, "__esModule", {
          value: true
        });
        t.default = void 0;
        var o = {
          data: {
            title: ""
          },
          onInit() {
            this.title = this.$t("strings.world");
          }
        };
        t.default = o;
        var a = t.default || e.exports;
        var i = [ "public", "protected", "private" ];
        if (a.data && i.some((function(e) {
          return a[e];
        }))) {
          throw new Error("For VM objects, attribute data must not coexist with public, protected, or private. Please replace data with public.");
        } else if (!a.data) {
          a.data = {};
          a._descriptor = {};
          i.forEach((function(e) {
            var t = typeof a[e];
            if ("object" === t) {
              a.data = Object.assign(a.data, a[e]);
              for (var c in a[e]) {
                a._descriptor[c] = {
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
  function c(o) {
    var a = globalThis["__common_module_cache___301fbd6c139e8f487550fc690770e9c0"] ? globalThis["__common_module_cache___301fbd6c139e8f487550fc690770e9c0"][o] : null;
    if (a) {
      return a.exports;
    }
    var i = t[o];
    if (void 0 !== i) {
      return i.exports;
    }
    var n = t[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___301fbd6c139e8f487550fc690770e9c0"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"]) {
        switch (globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"].length) {
         case 1:
          return globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"][0][1][e];

         case 2:
          return globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"][0][1][e] || globalThis["webpackChunk_301fbd6c139e8f487550fc690770e9c0"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___301fbd6c139e8f487550fc690770e9c0"][o] = n;
    }
    e[o](n, n.exports, c);
    return n.exports;
  }
  (() => {
    var e = c(464);
    var t = c(474);
    var o = c(167);
    $app_define$("@app-component/index", [], (function(c, a, i) {
      o(i, a, c);
      if (a.__esModule && a.default) {
        i.exports = a.default;
      }
      i.exports.template = e;
      i.exports.style = t;
    }));
    $app_bootstrap$("@app-component/index", void 0, void 0);
  })();
  _301fbd6c139e8f487550fc690770e9c0 = {};
})();
//# sourceMappingURL=../../_releaseMap/pages/index/index.js.map
})(this.__appProto__);
})