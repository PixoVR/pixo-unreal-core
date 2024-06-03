package com.Pixo.PixoPlatform;


public class PackageInstallerStatusReceiver extends BroadcastReceiver
{
    private static final String TAG = "PackageInstallerStatusReceiver";

    @Override
    public void onReceive(Context context, Intent intent)
    {
        Logger.info(TAG, "Intent action: " + intent.getAction());
        Logger.info(TAG, "updated");
    }
}