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
var _72d7f82cae5d148d9b663caec7b0b93c;

(() => {
  var e = {
    395: e => {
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
    696: e => {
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
    903: e => {
      e.exports = function(e, t, a) {
        "use strict";
        Object.defineProperty(t, "__esModule", {
          value: true
        });
        t.default = void 0;
        var c = {
          data: {
            title: ""
          },
          onInit() {
            this.title = this.$t("strings.world");
          }
        };
        t.default = c;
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
              for (var a in o[e]) {
                o._descriptor[a] = {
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
  function a(c) {
    var o = globalThis["__common_module_cache___72d7f82cae5d148d9b663caec7b0b93c"] ? globalThis["__common_module_cache___72d7f82cae5d148d9b663caec7b0b93c"][c] : null;
    if (o) {
      return o.exports;
    }
    var i = t[c];
    if (void 0 !== i) {
      return i.exports;
    }
    var n = t[c] = {
      exports: {}
    };
    if (globalThis["__common_module_cache___72d7f82cae5d148d9b663caec7b0b93c"] && String(c).indexOf("?name=") < 0 && function(e) {
      if (globalThis["webpackChunk_72d7f82cae5d148d9b663caec7b0b93c"]) {
        switch (globalThis["webpackChunk_72d7f82cae5d148d9b663caec7b0b93c"].length) {
         case 1:
          return globalThis["webpackChunk_72d7f82cae5d148d9b663caec7b0b93c"][0][1][e];

         case 2:
          return globalThis["webpackChunk_72d7f82cae5d148d9b663caec7b0b93c"][0][1][e] || globalThis["webpackChunk_72d7f82cae5d148d9b663caec7b0b93c"][1][1][e];
        }
      }
    }(c)) {
      globalThis["__common_module_cache___72d7f82cae5d148d9b663caec7b0b93c"][c] = n;
    }
    e[c](n, n.exports, a);
    return n.exports;
  }
  (() => {
    var e = a(696);
    var t = a(395);
    var c = a(903);
    $app_define$("@app-component/index", [], (function(a, o, i) {
      c(i, o, a);
      if (o.__esModule && o.default) {
        i.exports = o.default;
      }
      i.exports.template = e;
      i.exports.style = t;
    }));
    $app_bootstrap$("@app-component/index", void 0, void 0);
  })();
  _72d7f82cae5d148d9b663caec7b0b93c = {};
})();
//# sourceMappingURL=../../_releaseMap/pages/index/index.js.map
})(this.__appProto__);
})