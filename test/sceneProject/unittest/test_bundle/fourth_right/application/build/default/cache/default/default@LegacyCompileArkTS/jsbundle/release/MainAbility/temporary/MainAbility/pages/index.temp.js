(function() {
  "use strict";
  class e extends ViewPU {
    constructor(e, t, s, o = -1) {
      super(e, s, o);
      this.__message = new ObservedPropertySimplePU("Hello World", this, "message");
      this.setInitiallyProvidedValue(t);
    }
    setInitiallyProvidedValue(e) {
      if (e.message !== void 0) {
        this.message = e.message;
      }
    }
    updateStateVars(e) {}
    purgeVariableDependenciesOnElmtId(e) {
      this.__message.purgeDependencyOnElmtId(e);
    }
    aboutToBeDeleted() {
      this.__message.aboutToBeDeleted();
      SubscriberManager.Get().delete(this.id__());
      this.aboutToBeDeletedInternal();
    }
    get message() {
      return this.__message.get();
    }
    set message(e) {
      this.__message.set(e);
    }
    initialRender() {
      this.observeComponentCreation(((e, t) => {
        ViewStackProcessor.StartGetAccessRecordingFor(e);
        Row.create();
        Row.height("100%");
        if (!t) {
          Row.pop();
        }
        ViewStackProcessor.StopGetAccessRecording();
      }));
      this.observeComponentCreation(((e, t) => {
        ViewStackProcessor.StartGetAccessRecordingFor(e);
        Column.create();
        Column.width("100%");
        if (!t) {
          Column.pop();
        }
        ViewStackProcessor.StopGetAccessRecording();
      }));
      this.observeComponentCreation(((e, t) => {
        ViewStackProcessor.StartGetAccessRecordingFor(e);
        Text.create(this.message);
        Text.fontSize(50);
        Text.fontWeight(FontWeight.Bold);
        if (!t) {
          Text.pop();
        }
        ViewStackProcessor.StopGetAccessRecording();
      }));
      Text.pop();
      Column.pop();
      Row.pop();
    }
    rerender() {
      this.updateDirtyElements();
    }
  }
  ViewStackProcessor.StartGetAccessRecordingFor(ViewStackProcessor.AllocateNewElmetIdForNextComponent());
  loadDocument(new e(void 0, {}));
  ViewStackProcessor.StopGetAccessRecording();
})();
//# sourceMappingURL=index.js.map
