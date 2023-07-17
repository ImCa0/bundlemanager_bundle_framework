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
var _939c3ead4a1ce8f80e06aadf8771ae31;

(() => {
  var e = {
    376: e => {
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
    603: e => {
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
    973: e => {
      e.exports = function(e, a, t) {
        "use strict";
        Object.defineProperty(a, "__esModule", {
          value: true
        });
        a.default = void 0;
        var o = {
          data: {
            title: ""
          },
          onInit() {
            this.title = this.$t("strings.world");
          }
        };
        a.default = o;
        var i = a.default || e.exports;
        var n = [ "public", "protected", "private" ];
        if (i.data && n.some((function(e) {
          return i[e];
        }))) {
          throw new Error("For VM objects, attribute data must not coexist with public, protected, or private. Please replace data with public.");
        } else if (!i.data) {
          i.data = {};
          i._descriptor = {};
          n.forEach((function(e) {
            var a = typeof i[e];
            if ("object" === a) {
              i.data = Object.assign(i.data, i[e]);
              for (var t in i[e]) {
                i._descriptor[t] = {
                  access: e
                };
              }
            } else if ("function" === a) {
              console.warn("For VM objects, attribute " + e + " value must not be a function. Change the value to an object.");
            }
          }));
        }
      };
    }
  };
  var a = {};
  function t(o) {
    var i = globalThis["__common_module_cache___939c3ead4a1ce8f80e06aadf8771ae31"] ? globalThis["__common_module_cache___939c3ead4a1ce8f80e06aadf8771ae31"][o] : null;
    if (i) {
      return i.exports;
    }
    var n = a[o];
    if (void 0 !== n) {
      return n.exports;
    }
    var c = a[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___939c3ead4a1ce8f80e06aadf8771ae31"] && String(o).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"]) {
        switch (globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"].length) {
         case 1:
          return globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"][0][1][e];

         case 2:
          return globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"][0][1][e] || globalThis["webpackChunk_939c3ead4a1ce8f80e06aadf8771ae31"][1][1][e];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___939c3ead4a1ce8f80e06aadf8771ae31"][o] = c;
    }
    e[o](c, c.exports, t);
    return c.exports;
  }
  (() => {
    var e = t(603);
    var a = t(376);
    var o = t(973);
    $app_define$("@app-component/index", [], (function(t, i, n) {
      o(n, i, t);
      if (i.__esModule && i.default) {
        n.exports = i.default;
      }
      n.exports.template = e;
      n.exports.style = a;
    }));
    $app_bootstrap$("@app-component/index", void 0, void 0);
  })();
  _939c3ead4a1ce8f80e06aadf8771ae31 = {};
})();
//# sourceMappingURL=../../_releaseMap/pages/index/index.js.map
})(this.__appProto__);
})