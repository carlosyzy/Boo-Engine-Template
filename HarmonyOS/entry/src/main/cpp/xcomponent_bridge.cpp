//
// Created on 2026/5/22.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
#include <napi/native_api.h>
#include <ace/xcomponent/native_interface_xcomponent.h>
#include <native_window/external_window.h>
#include <hilog/log.h>
#include "boo-engine-ohos.cpp"
#undef LOG_DOMAIN
#undef LOG_TAG
#define LOG_DOMAIN 0x3200
#define LOG_TAG "BooEngine"

// 全局变量，保存获取到的 OHNativeWindow
//static OHNativeWindow* g_nativeWindow = nullptr;
static OH_NativeXComponent_Callback callback ;
// 当 XComponent 的 Surface 创建完成时的回调
void OnSurfaceCreatedCB(OH_NativeXComponent* component, void* window) {
    OH_LOG_INFO(LOG_APP, "OnSurfaceCreatedCB: Surface created!");
    if (window != nullptr) {
         OHNativeWindow* nativeWindow = static_cast<OHNativeWindow*>(window);
         BooEngineOHOS::getInstance().Start(nativeWindow);
//        OH_LOG_INFO(LOG_APP, "OHNativeWindow obtained successfully!");
        // 例如：YourEngine::GetInstance()->CreateVulkanSurface(g_nativeWindow);
    }
}

// 当 XComponent 的 Surface 销毁时的回调
void OnSurfaceDestroyedCB(OH_NativeXComponent* component, void* window) {
    OH_LOG_INFO(LOG_APP, "OnSurfaceDestroyedCB: Surface destroyed!");
//    g_nativeWindow = nullptr;
}
void OnSurfaceChangedCB(OH_NativeXComponent* component, void* window) {
     OH_LOG_INFO(LOG_APP, "OnSurfaceChangedCB called");
}
void OnDispatchTouchEventCB(OH_NativeXComponent* component, void* window) {
    OH_LOG_INFO(LOG_APP, "OnDispatchTouchEventCB: Touch event received!");
    
    // 如果需要处理触摸事件的具体信息，可以通过 OH_NativeXComponent_GetTouchEvent 获取
    // 示例：
    // OH_NativeXComponent_TouchEvent touchEvent;
    // OH_NativeXComponent_GetTouchEvent(component, window, &touchEvent);
    // OH_LOG_INFO(LOG_APP, "Touch event type: %{public}d", touchEvent.type);
}

// 模块初始化（和之前一样）
// 注册函数：系统会在模块注册后调用这个函数
static napi_value Init(napi_env env, napi_value exports) {
    napi_value exportInstance = nullptr;
    napi_get_named_property(env, exports, OH_NATIVE_XCOMPONENT_OBJ, &exportInstance);
    
    if (exportInstance == nullptr) {
        OH_LOG_INFO(LOG_APP, "Failed to get OH_NATIVE_XCOMPONENT_OBJ");
        return exports;
    }
    
    OH_NativeXComponent* nativeXComponent = nullptr;
    napi_unwrap(env, exportInstance, reinterpret_cast<void**>(&nativeXComponent));
    
    if (nativeXComponent == nullptr) {
        OH_LOG_INFO(LOG_APP,"Failed to unwrap nativeXComponent");
        return exports;
    }
    
    
    callback.OnSurfaceCreated = OnSurfaceCreatedCB,
    callback.OnSurfaceDestroyed = OnSurfaceDestroyedCB,
    callback.OnSurfaceChanged = OnSurfaceChangedCB,
    callback.DispatchTouchEvent = OnDispatchTouchEventCB,      // ✅ 必须显式设置
    OH_NativeXComponent_RegisterCallback(nativeXComponent, &callback);
    return exports;
}
// 模块注册
// 这是一个模块描述结构体，告诉系统关于这个模块的信息
static napi_module booengineModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = Init,
    .nm_modname = "BooEngine",
    .nm_priv = nullptr,
    .reserved = { 0 },
};
// 这个函数会在 .so 加载时自动执行（因为 __attribute__((constructor))）
extern "C" __attribute__((constructor)) void RegisterBooEngineModule(void) {
    napi_module_register(&booengineModule);
}