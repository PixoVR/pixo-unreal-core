package com.Pixo.PixoPlatform;

import android.content.Context;
import android.content.pm.PackageInstaller;
import android.os.Handler;
import android.os.Looper;
import android.util.Log;

public class PixoSessionCallback extends PackageInstaller.SessionCallback {
    private static final String TAG = "PixoSessionCallback";
    private Context context;
    private String packageName;
    private Handler mainHandler;

    public PixoSessionCallback(Context context, String packageName) {
        this.context = context;
        this.packageName = packageName;
        this.mainHandler = new Handler(Looper.getMainLooper());
    }

    @Override
    public void onCreated(int sessionId) {
        Log.e(TAG, "Session created: " + sessionId);
    }

    @Override
    public void onFinished(int sessionId, boolean success) {
        Log.e(TAG, "Session finished: " + sessionId + ", success: " + success);
        mainHandler.post(() -> {
            if (success) {
                Log.e(TAG, "Installation successful for package: " + packageName);
                PixoEventNotifier.getInstance().InstallationCompleted(packageName);
            } else {
                Log.e(TAG, "Installation failed for package: " + packageName);
                PixoEventNotifier.getInstance().InstallationFailed(packageName);
            }
        });
    }

    @Override
    public void onActiveChanged(int sessionId, boolean active) {
        Log.e(TAG, "Session active changed: " + sessionId + ", active: " + active);
    }

    @Override
    public void onProgressChanged(int sessionId, float progress) {
        Log.e(TAG, "Session progress changed: " + sessionId + ", progress: " + progress);
    }

    @Override
    public void onBadgingChanged(int sessionId) {
        Log.e(TAG, "Session badging changed: " + sessionId);
    }
}
