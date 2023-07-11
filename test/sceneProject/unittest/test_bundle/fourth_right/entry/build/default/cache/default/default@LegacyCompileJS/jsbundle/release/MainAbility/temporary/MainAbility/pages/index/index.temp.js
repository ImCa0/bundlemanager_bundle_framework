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
var _dc683a0bd8af304990525ca57cc87b42;

(() => {
  var t = {
    505: t => {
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
    544: t => {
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
    937: t => {
      t.exports = function(t, e, a) {
        "use strict";
        Object.defineProperty(e, "__esModule", {
          value: true
        });
        e.default = void 0;
        var c = {
          data: {
            title: ""
          },
          onInit() {
            this.title = this.$t("strings.world");
          }
        };
        e.default = c;
        var o = e.default || t.exports;
        var i = [ "public", "protected", "private" ];
        if (o.data && i.some((function(t) {
          return o[t];
        }))) {
          throw new Error("For VM objects, attribute data must not coexist with public, protected, or private. Please replace data with public.");
        } else if (!o.data) {
          o.data = {};
          o._descriptor = {};
          i.forEach((function(t) {
            var e = typeof o[t];
            if ("object" === e) {
              o.data = Object.assign(o.data, o[t]);
              for (var a in o[t]) {
                o._descriptor[a] = {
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
  function a(c) {
    var o = globalThis["__common_module_cache___dc683a0bd8af304990525ca57cc87b42"] ? globalThis["__common_module_cache___dc683a0bd8af304990525ca57cc87b42"][c] : null;
    if (o) {
      return o.exports;
    }
    var i = e[c];
    if (void 0 !== i) {
      return i.exports;
    }
    var n = e[c] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___dc683a0bd8af304990525ca57cc87b42"] && String(c).indexOf("?name=") < 0 && function(t) {
      if (globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"]) {
        switch (globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"].length) {
         case 1:
          return globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"][0][1][t];

         case 2:
          return globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"][0][1][t] || globalThis["webpackChunk_dc683a0bd8af304990525ca57cc87b42"][1][1][t];
        }
      }
    }(c)) {
      globalThis["__common_module_cache___dc683a0bd8af304990525ca57cc87b42"][c] = n;
    }
    t[c](n, n.exports, a);
    return n.exports;
  }
  (() => {
    var t = a(544);
    var e = a(505);
    var c = a(937);
    $app_define$("@app-component/index", [], (function(a, o, i) {
      c(i, o, a);
      if (o.__esModule && o.default) {
        i.exports = o.default;
      }
      i.exports.template = t;
      i.exports.style = e;
    }));
    $app_bootstrap$("@app-component/index", void 0, void 0);
  })();
  _dc683a0bd8af304990525ca57cc87b42 = {};
})();
//# sourceMappingURL=../../_releaseMap/pages/index/index.js.map
})(this.__appProto__);
})