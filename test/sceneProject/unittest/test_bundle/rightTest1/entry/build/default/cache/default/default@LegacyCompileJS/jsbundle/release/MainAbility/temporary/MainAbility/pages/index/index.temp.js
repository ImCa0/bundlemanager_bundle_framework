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
var _5e63b1897d560c330a054a75efd28927;

(() => {
  var e = {
    656: e => {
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
    449: e => {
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
    148: e => {
      e.exports = function(e, t, a) {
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
        var i = t.default || e.exports;
        var n = [ "public", "protected", "private" ];
        if (i.data && n.some((function(e) {
          return i[e];
        }))) {
          throw new Error("For VM objects, attribute data must not coexist with public, protected, or private. Please replace data with public.");
        } else if (!i.data) {
          i.data = {};
          i._descriptor = {};
          n.forEach((function(e) {
            var t = typeof i[e];
            if ("object" === t) {
              i.data = Object.assign(i.data, i[e]);
              for (var a in i[e]) {
                i._descriptor[a] = {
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
  function a(o) {
    var i = globalThis["__common_module_cache___5e63b1897d560c330a054a75efd28927"] ? globalThis["__common_module_cache___5e63b1897d560c330a054a75efd28927"][o] : null;
    if (i) {
      return i.exports;
    }
    var n = t[o];
    if (void 0 !== n) {
      return n.exports;
    }
    var r = t[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___5e63b1897d560c330a054a75efd28927"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_5e63b1897d560c330a054a75efd28927"]) {
        switch (globalThis["webpackChunk_5e63b1897d560c330a054a75efd28927"].length) {
         case 1:
          return globalThis["webpackChunk_5e63b1897d560c330a054a75efd28927"][0][1][e];

         case 2:
          return globalThis["webpackChunk_5e63b1897d560c330a054a75efd28927"][0][1][e] || globalThis["webpackChunk_5e63b1897d560c330a054a75efd28927"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___5e63b1897d560c330a054a75efd28927"][o] = r;
    }
    e[o](r, r.exports, a);
    return r.exports;
  }
  (() => {
    var e = a(449);
    var t = a(656);
    var o = a(148);
    $app_define$("@app-component/index", [], (function(a, i, n) {
      o(n, i, a);
      if (i.__esModule && i.default) {
        n.exports = i.default;
      }
      n.exports.template = e;
      n.exports.style = t;
    }));
    $app_bootstrap$("@app-component/index", void 0, void 0);
  })();
  _5e63b1897d560c330a054a75efd28927 = {};
})();
//# sourceMappingURL=../../_releaseMap/pages/index/index.js.map
})(this.__appProto__);
})