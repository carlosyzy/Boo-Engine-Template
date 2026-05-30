@Entry
@Component
struct Index {
  @State message: string = 'Hello World';

  build() {
    RelativeContainer() {
      // 添加 XComponent 组件用于获取 OHNativeWindow
      XComponent({
        id: 'vulkan_xcomponent',
        type: 'surface',
        libraryname: 'BooEngine'  // 你的 native 库名称
      })
        .height('100%')
        .width('100%')
        .margin({ top: 20 })
    }
    .height('100%')
    .width('100%')
  }
}