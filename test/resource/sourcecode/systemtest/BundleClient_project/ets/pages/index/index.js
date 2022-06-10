/******/ (() => { // webpackBootstrap
var __webpack_exports__ = {};
/*!********************************************************************************************************************************!*\
  !*** ../../../../../../../../source/MySource/hivgor/packages/ohosProject/entry_phone/src/main/ets/pages/index/index.ets?entry ***!
  \********************************************************************************************************************************/
var router = globalThis.requireNativeModule('system.router');
async function routePage() {
    let options = {
        uri: 'pages/second'
    };
    try {
        await router.push(options);
    }
    catch (err) {
        console.error(`fail callback, code: ${err.code}, msg: ${err.msg}`);
    }
}
class Index extends View {
    constructor(compilerAssignedUniqueChildId, parent, params) {
        super(compilerAssignedUniqueChildId, parent);
        this.updateWithValueParams(params);
    }
    updateWithValueParams(params) {
    }
    aboutToBeDeleted() {
        SubscriberManager.Get().delete(this.id());
    }
    render() {
        Flex.create({ direction: FlexDirection.Column, alignItems: ItemAlign.Center, justifyContent: FlexAlign.Center });
        Flex.width('100%');
        Flex.height('100%');
        Text.create('Hello World');
        Text.fontSize(50);
        Text.fontWeight(FontWeight.Bold);
        Text.pop();
        Button.createWithChild();
        Button.type(ButtonType.Capsule);
        Button.margin({
            top: 20
        });
        Button.backgroundColor('#0D9FFB');
        Button.onClick(() => {
            routePage();
        });
        Text.create('next page');
        Text.fontSize(25);
        Text.fontWeight(FontWeight.Bold);
        Text.pop();
        Button.pop();
        Flex.pop();
    }
}
loadDocument(new Index("1", undefined, {}));

/******/ })()
;
//# sourceMappingURL=index.js.map