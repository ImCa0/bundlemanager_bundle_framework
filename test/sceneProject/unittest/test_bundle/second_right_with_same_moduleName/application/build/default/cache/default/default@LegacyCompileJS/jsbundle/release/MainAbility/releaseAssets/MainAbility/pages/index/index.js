var _72b7d3db40f856213b44c8c4b0106c17;

(() => {
  var t = {
    92: t => {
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
    2: t => {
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
    61: t => {
      t.exports = function(t, e, c) {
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
        var a = e.default || t.exports;
        var i = [ "public", "protected", "private" ];
        if (a.data && i.some((function(t) {
          return a[t];
        }))) {
          throw new Error("For VM objects, attribute data must not coexist with public, protected, or private. Please replace data with public.");
        } else if (!a.data) {
          a.data = {};
          a._descriptor = {};
          i.forEach((function(t) {
            var e = typeof a[t];
            if ("object" === e) {
              a.data = Object.assign(a.data, a[t]);
              for (var c in a[t]) {
                a._descriptor[c] = {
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
  function c(o) {
    var a = globalThis["__common_module_cache___72b7d3db40f856213b44c8c4b0106c17"] ? globalThis["__common_module_cache___72b7d3db40f856213b44c8c4b0106c17"][o] : null;
    if (a) {
      return a.exports;
    }
    var i = e[o];
    if (void 0 !== i) {
      return i.exports;
    }
    var n = e[o] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___72b7d3db40f856213b44c8c4b0106c17"] && String(o).indexOf("?name=") < 0 && function(t) {
      if (globalThis["webpackChunk_72b7d3db40f856213b44c8c4b0106c17"]) {
        switch (globalThis["webpackChunk_72b7d3db40f856213b44c8c4b0106c17"].length) {
         case 1:
          return globalThis["webpackChunk_72b7d3db40f856213b44c8c4b0106c17"][0][1][t];

         case 2:
          return globalThis["webpackChunk_72b7d3db40f856213b44c8c4b0106c17"][0][1][t] || globalThis["webpackChunk_72b7d3db40f856213b44c8c4b0106c17"][1][1][t];
        }
      }
    }(o)) {
      globalThis["__common_module_cache___72b7d3db40f856213b44c8c4b0106c17"][o] = n;
    }
    t[o](n, n.exports, c);
    return n.exports;
  }
  (() => {
    var t = c(2);
    var e = c(92);
    var o = c(61);
    $app_define$("@app-component/index", [], (function(c, a, i) {
      o(i, a, c);
      if (a.__esModule && a.default) {
        i.exports = a.default;
      }
      i.exports.template = t;
      i.exports.style = e;
    }));
    $app_bootstrap$("@app-component/index", void 0, void 0);
  })();
  _72b7d3db40f856213b44c8c4b0106c17 = {};
})();
//# sourceMappingURL=../../_releaseMap/pages/index/index.js.map