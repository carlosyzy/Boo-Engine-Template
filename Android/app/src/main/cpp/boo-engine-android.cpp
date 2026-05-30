#include <jni.h>
#include <string>
#include <android/native_window.h>
#include <android/native_window_jni.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_android.h>

#include "engine/boo.h"
#include "engine/engine.h"
#include "engine/log.h"
#include "engine/platforms/android/android.h"
#include "src/launch.h"
/**
 *  实例
 */
static JavaVM *g_jvm = nullptr;
static Engine *_mEngine = nullptr;
static Android *_mAndroid = nullptr;
static Launch *_mLaunch = nullptr;
static ANativeWindow* _mNativeWindow = nullptr;
static AAssetManager* _mAssetManager = nullptr;



// ============================================
// JNI_OnLoad - 库加载时调用
// ============================================
JNIEXPORT jint JNI_OnLoad(JavaVM *vm, void *reserved)
{
    LOGI("JNI:library loaded");
    g_jvm = vm;
    JNIEnv *env;
    if (vm->GetEnv((void **)&env, JNI_VERSION_1_6) != JNI_OK)
    {
        LOGE("JNI:Failed to get JNI environment");
        return JNI_ERR;
    }

    return JNI_VERSION_1_6;
}

// ============================================
// JNI_OnUnload - 库卸载时调用
// ============================================
JNIEXPORT void JNI_OnUnload(JavaVM *vm, void *reserved)
{
    LOGI("JNI:library unloading...");
    if (_mEngine != nullptr)
    {
        delete _mEngine;
        _mEngine = nullptr;
    }
    if (_mAndroid != nullptr)
    {
        delete _mAndroid;
        _mAndroid = nullptr;
    }

    g_jvm = nullptr;
}
// 引擎接口=========================================
/**
 * 初始化
 */
extern "C" JNIEXPORT jboolean JNICALL
Java_com_booengine_sdk_BooEngineSdk_EngineInit(
    JNIEnv *env,
    jclass clazz,
    jobject surface,
    jobject assetManager
    )
{
    try
    {
        _mNativeWindow = ANativeWindow_fromSurface(env, surface);
        // 将 Java 的 AssetManager 对象转换为 C 的 AAssetManager 指针
        _mAssetManager = AAssetManager_fromJava(env, assetManager);
        // 创建引擎实例
        _mEngine = new Engine();
        // 创建android 实例
        _mAndroid = new Android(_mNativeWindow,_mAssetManager);
        Boo::InitConfig initConfig{};
        initConfig.designWidth=720;
        initConfig.designHeight=1280;
        initConfig.fitMode=Boo::UIDesignFitMode::Width;
        _mEngine->init(_mAndroid,initConfig);
        _mLaunch=new Launch();
        _mLaunch->init();
        LOGI("JNI:initialized successfully");
        return JNI_TRUE;
    }
    catch (const std::exception &e)
    {
        LOGE("JNI:initialized Exception %s", e.what());
        return JNI_FALSE;
    }
}
extern "C" JNIEXPORT void JNICALL
Java_com_booengine_sdk_BooEngineSdk_EngineResume(
        JNIEnv* env,
        jclass clazz) {

}
extern "C" JNIEXPORT void JNICALL
Java_com_booengine_sdk_BooEngineSdk_EnginePause(
        JNIEnv* env,
        jclass clazz) {

}
extern "C" JNIEXPORT void JNICALL
Java_com_booengine_sdk_BooEngineSdk_EngineResize(
     JNIEnv* env,
     jclass clazz,
     jint width,
     jint height) {
     if (_mAndroid != nullptr) {
         // TODO: 通知引擎窗口大小改变
         _mAndroid->resize(width,height);
     }
}
extern "C" JNIEXPORT void JNICALL
Java_com_booengine_sdk_BooEngineSdk_EngineTouch(
        JNIEnv* env,
        jclass clazz,
        jint action,
        jfloat x,
        jfloat y) {
   if (_mAndroid != nullptr) {
       // TODO: 通知引擎触摸事件
       _mAndroid->onTouch(action,x,y);
   }
}
extern "C" JNIEXPORT void JNICALL
Java_com_booengine_sdk_BooEngineSdk_EngineTick(
        JNIEnv* env,
        jclass clazz) {
    if (_mAndroid != nullptr) {
        // TODO: 通知引擎窗口大小改变
        _mAndroid->tick();
    }
    if(_mEngine!= nullptr){
        _mEngine->tick();
    }
}
extern "C" JNIEXPORT void JNICALL
Java_com_booengine_sdk_BooEngineSdk_EngineDestroy(
        JNIEnv* env,
        jclass clazz) {
    LOGI("JNI:destory");
    delete _mAndroid;
    _mAndroid= nullptr;
    delete _mEngine;
    _mEngine= nullptr;
}
