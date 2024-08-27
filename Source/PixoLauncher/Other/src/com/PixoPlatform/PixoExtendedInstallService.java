package com.Pixo.PixoPlatform;

import android.util.Log;
import android.content.Context;
import androidx.core.content.FileProvider;
import android.content.Intent;
import java.io.File;
import android.net.Uri;

public class PixoExtendedInstallService extends PixoInstallerService {
    public PixoExtendedInstallService() {
		super("PixoExtendedInstallService");
        Setup();
	}

	public PixoExtendedInstallService(String name) {
		super(name);
        Setup();
	}

    @Override
	public void onDestroy() {
		super.onDestroy();
		CancelInstall = true;
	}

	@Override
	protected void onHandleIntent(Intent InIntent) {
        Log.e("TAG", "PixoExtendedInstallService - Other device - Handling install service intent.");
        super.onHandleIntent(InIntent);
            
        switch(InstallActionType)
        {
            case 0:
                Install(PackageName, APKPackage);
                break;
            case 1:
                Uninstall(PackageName);
                break;
        }
    }

    @Override
    protected void Setup() {
    }

    @Override
    public void Install(String packageName, PixoItemPackage apkPackage) {
        Log.d(TAG, "PixoExtendedInstallService - Other device - Installing " + packageName + " from path " + apkPackage.ApkFile);

        PackageName = packageName;

        PixoEventNotifier.getInstance().InstallationStarted(PackageName);

        File apkFile = new File(apkPackage.ApkFile);
        if (apkFile.exists()) {
            Log.d(TAG, "install app");
            Uri apkUri = FileProvider.getUriForFile(AppContext, AppContext.getPackageName() + ".fileprovider", apkFile);

            Intent intent = new Intent(Intent.ACTION_VIEW);
            intent.setDataAndType(apkUri, "application/vnd.android.package-archive");
            intent.setFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_ACTIVITY_NEW_TASK);
            AppContext.grantUriPermission(AppContext.getPackageName(), apkUri, Intent.FLAG_GRANT_READ_URI_PERMISSION);
            
            try {
                AppContext.startActivity(intent);
                Log.d(TAG, "Activity started for APK installation");
                PixoEventNotifier.getInstance().InstallationCompleted(PackageName);
            } catch (Exception e) {
                Log.e(TAG, "Failed to start activity for APK installation. " + e.toString());
                PixoEventNotifier.getInstance().InstallationFailed(PackageName);
            }
        } else {
            Log.d(TAG, "file don't exist: " + apkFile.getAbsolutePath());
            PixoEventNotifier.getInstance().InstallationFailed(PackageName);
        }
    }

    @Override
    public void Uninstall(String packageName) {
        Log.d(TAG, "PixoExtendedInstallService - Other device - Uninstalling " + packageName);

        PackageName = packageName;

        PixoEventNotifier.getInstance().UninstallationStarted(PackageName);

        try {
            Uri uri = Uri.fromParts("package", packageName, null);
            Intent intent = new Intent(Intent.ACTION_DELETE, uri);
            intent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            AppContext.startActivity(intent);
            Log.d(TAG, "Activity started for package uninstallation");
            PixoEventNotifier.getInstance().UninstallationCompleted(PackageName);
        } catch (Exception e) {
            Log.e(TAG, "Failed to start activity for package uninstallation. " + e.toString());
            PixoEventNotifier.getInstance().UninstallationFailed(PackageName);
        }
    }
}