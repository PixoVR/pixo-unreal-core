package com.Pixo.PixoPlatform;

import android.app.admin.DeviceAdminReceiver;
import android.app.admin.DevicePolicyManager;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.util.Log;
import android.Manifest.permission;

import androidx.annotation.NonNull;

public class DeviceOwnerReceiver extends DeviceAdminReceiver {
    private final static String TAG = "PPlatform";
    private static String ApplicationName = "";

    public static void setTargetApplicationName(String InApplicationName) {
        Log.d(TAG, "Setting application to " + InApplicationName);
        ApplicationName = InApplicationName;
    }

    @Override
    public void onEnabled(Context context, Intent intent) {
        Log.d(TAG, "onEnabled");
    }

    @Override
    public void onProfileProvisioningComplete(@NonNull Context context, @NonNull Intent intent) {
        Log.d(TAG, "onProfileProvisioningComplete");
        DevicePolicyManager dpm = (DevicePolicyManager) context.getSystemService(Context.DEVICE_POLICY_SERVICE);
        ComponentName admin = new ComponentName(context, DeviceOwnerReceiver.class);
        dpm.setProfileName(admin, "PixoVR Hub");

        if(dpm.setPermissionGrantState(admin, ApplicationName, permission.INSTALL_PACKAGES, DevicePolicyManager.PERMISSION_GRANT_STATE_GRANTED))
        {
            Log.d(TAG, "Added install permissions.");
        }
        else
        {
            Log.d(TAG, "Failed to add install permissions.");
        }
    }
}
