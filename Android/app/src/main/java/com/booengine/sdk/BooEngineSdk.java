package com.booengine.sdk;

import android.content.res.AssetManager;
import android.os.Handler;
import android.util.Log;
import android.view.MotionEvent;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;

import androidx.annotation.NonNull;

import android.os.Looper;

import java.util.concurrent.atomic.AtomicBoolean;

public class BooEngineSdk implements SurfaceHolder.Callback, View.OnTouchListener {

    private static BooEngineSdk instance;
    private static final String TAG = "BooEngine";

    private BooEngineSdk() {
    }

    public static BooEngineSdk getInstance() {
        if (instance == null) {
            instance = new BooEngineSdk();
        }
        return instance;
    }

    // 加载Native库
    static {
        try {
            System.loadLibrary("BooEngine");  // 对应 libBooEngine.so
            Log.i(TAG, "SDK:Native library loaded successfully");
        } catch (ArithmeticException e) {
            Log.i(TAG, "SDK:Failed to load native library", e);
        }
    }

    /**
     * native 函数定义
     */
    private static native boolean EngineInit(Surface surface, AssetManager assetManager);

    private static native void EngineResize(int width, int height);

    private static native void EngineTouch(int action, float x, float y);

    private static native void EngineResume();

    private static native void EnginePause();

    private static native void EngineTick();

    private static native void EngineDestroy();


    private AssetManager assetManager;  // ← 存储 AssetManager
    private RenderEngine renderEngine;


    public void init(SurfaceView surfaceView, AssetManager assetManager) {
        // 监听surfaceHolder的回调
        this.assetManager = assetManager;
        this.renderEngine=new RenderEngine();
        // 监听surfaceHolder的回调
        SurfaceHolder surfaceHolder= surfaceView.getHolder();
        surfaceHolder.addCallback(this);
        //注册点击事件 确保 SurfaceView 可点击
        surfaceView.setOnTouchListener(this);
        surfaceView.setClickable(true);
        surfaceView.setFocusable(true);
    }
    @Override
    public void surfaceCreated(@NonNull SurfaceHolder surfaceHolder) {
        if (this.renderEngine == null) {
            return;
        }
        this.renderEngine.start(surfaceHolder, this.assetManager);
    }

    @Override
    public void surfaceChanged(@NonNull SurfaceHolder surfaceHolder, int format, int width, int height) {
        if (this.renderEngine == null) {
            return;
        }
        this.renderEngine.resize(width, height);
    }

    @Override
    public void surfaceDestroyed(@NonNull SurfaceHolder surfaceHolder) {
        if (this.renderEngine == null) {
            return;
        }
        // 停止渲染线程
        this.renderEngine.stop();
    }

    @Override
    public boolean onTouch(View v, MotionEvent event) {
        if (this.renderEngine == null) {
            return false;
        }
        int action = event.getActionMasked();
        float x = event.getX();
        float y = event.getY();
        switch (action) {
            case MotionEvent.ACTION_DOWN:
            case MotionEvent.ACTION_MOVE:
            case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_CANCEL:
                this.renderEngine.touch(action, x, y);
                return true;
        }
        return false;
    }

    /**
     * 开启一个渲染线程
     */
    private class RenderEngine {
        private Thread renderThread;
        private Handler _handler;
        private SurfaceHolder _surfaceHolder;
        private AssetManager _assetManager;
        private volatile boolean _initialized;

        RenderEngine() {
            this._surfaceHolder = null;
            this._assetManager = null;
            this._initialized = false;
        }

        public void start(SurfaceHolder surfaceHolder, AssetManager assetManager) {
            if (this._initialized) {
                Log.i(TAG, "Boo Engine SDK:is already started");
                return;
            }
            Log.i(TAG, "Boo Engine SDK:start.");
            this._surfaceHolder = surfaceHolder;
            this._assetManager = assetManager;
            renderThread = new Thread(this::run);
            renderThread.setName("BooEngine-Render");
            renderThread.start();
        }

        public void resize(int width,int height){
            Log.i(TAG, "SDK:render thread resize");
            if (this._handler != null&&this._initialized) {
                this._handler.post(() -> {
                    EngineResize(width, height);
                });
            }
        }

        public void touch(int action, float x, float y) {
            Log.i(TAG, "SDK:render thread resize");
            if (this._handler != null&&this._initialized) {
                this._handler.post(() -> {
                    EngineTouch(action, x, y);
                });
            }
        }

        public void stop() {
            this._initialized = false;
            if (this._handler != null) {
                this._handler.getLooper().quit();
            }
            // 等待线程结束
            if (renderThread != null && renderThread.isAlive()) {
                try {
                    renderThread.join(500);
                } catch (InterruptedException e) {
                    e.printStackTrace();
                }
            }
        }

        private void run() {
            Looper.prepare();
            this._handler=new Handler(Looper.myLooper());
            this._handler.post(() -> {
                this._initialized=EngineInit(this._surfaceHolder.getSurface(),this._assetManager);
                if(this._initialized){
                    this._tick();
                }
            });
            Looper.loop();
            // 确保资源释放
            EngineDestroy();
        }

        private void _tick() {
            if (!this._initialized) return;
            // 关键：如果已经有帧在队列中等待，直接丢弃这个请求
            // 没有堆积，加入队列
            this._handler.post(() -> {
                EngineTick();
                // 继续请求下一帧
                if (this._initialized) {
                    this._tick();
                }
            });
        }
    }
}
//// 启动应用
//Activity.onCreate()        ← Activity 创建
//    ↓
//Activity.onStart()
//    ↓
//Activity.onResume()
//    ↓
//SurfaceView.surfaceCreated()  ← Surface 创建（可能稍晚）
//    ↓
//SurfaceView.surfaceChanged()
//    ↓
//[应用运行中]
//    ↓
//// 销毁 Activity（按返回键/finish()）
//Activity.onPause()
//    ↓
//SurfaceView.surfaceDestroyed()  ← Surface 先销毁
//    ↓
//Activity.onStop()
//    ↓
//Activity.onDestroy()            ← Activity 后销毁