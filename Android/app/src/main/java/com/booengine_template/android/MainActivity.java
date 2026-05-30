package com.booengine_template.android;
import android.content.res.Configuration;
import android.os.Bundle;
import android.view.Surface;
import android.view.SurfaceView;
import android.view.WindowManager;

import androidx.annotation.NonNull;
import androidx.annotation.Nullable;
import androidx.appcompat.app.AppCompatActivity;

import com.booengine.sdk.BooEngineSdk;

public class MainActivity extends AppCompatActivity {
    @Override
    protected void onCreate(@Nullable Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        //让应用全屏显示，隐藏状态栏（显示时间、电量、信号的那一栏）。
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
        //防止屏幕自动休眠/熄屏。
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        setContentView(R.layout.main_activity);
        SurfaceView surfaceView=findViewById(R.id.surfaceView);
        BooEngineSdk.getInstance().init(surfaceView,getAssets());
    }

    @Override
    protected void onStart() {
        super.onStart();
    }

    @Override
    protected void onPause() {
        super.onPause();
    }

    @Override
    protected void onResume() {
        super.onResume();
    }
    @Override
    public void onConfigurationChanged(@NonNull Configuration newConfig) {
        super.onConfigurationChanged(newConfig);
    }
}
