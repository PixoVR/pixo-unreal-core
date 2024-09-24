package com.Pixo.PixoPlatform;

import android.util.Log;
import android.content.Context;
import android.os.Environment;
import android.os.ResultReceiver;
import android.app.IntentService;
import android.app.PendingIntent;
import android.content.Intent;
import android.content.IntentSender;
import android.content.pm.PackageInstaller;
import android.content.pm.PackageManager;
import android.content.pm.PackageInfo;
import androidx.core.content.FileProvider;
import android.os.Bundle;
import android.net.Uri;
import java.io.File;
import java.io.InputStream;
import java.io.IOException;
import java.io.OutputStream;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.lang.RuntimeException;
import java.util.ArrayList;
import java.util.List;

public class PixoExtendedInstallService extends PixoInstallerService {
    private static final String PACKAGE_INSTALLED_ACTION = "com.example.android.apis.content.SESSION_API_PACKAGE_INSTALLED";
    protected PackageInstaller.Session InstallerSession;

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

    private void addApkToInstallSession(String assetName, PackageInstaller.Session session)
        throws IOException {
            // It's recommended to pass the file size to openWrite(). Otherwise installation may fail
            // if the disk is almost full.
            try (OutputStream packageInSession = session.openWrite("package", 0, -1);
            InputStream is = AppContext.getAssets().open(assetName)) {
            byte[] buffer = new byte[16384];
            int n;
            while ((n = is.read(buffer)) >= 0) {
                packageInSession.write(buffer, 0, n);
            }
        }
    }

    public boolean AndroidThunkJava_IsPackageInstalled(String packagename)
	{
        List<String> packages = getInstalledPackages(AppContext);
        return packages.contains(packagename);
    }

    public static List<String> getInstalledPackages(final Context context)
    {
        List<String> result = new ArrayList<>();
        final PackageManager pm = context.getPackageManager();
        try
		{
            List<PackageInfo> apps = pm.getInstalledPackages(0);
            for (PackageInfo packageInfo : apps) {
                result.add(packageInfo.packageName);
            }
            return result;
        }
		catch (Exception ignored)
		{
            // could have failed depending on bugs in Android version
        }

        // use fallback
        BufferedReader bufferedReader = null;
        try
		{
            Process process = Runtime.getRuntime().exec("pm list packages");
            bufferedReader = new BufferedReader(new InputStreamReader(process.getInputStream()));
            String line;
            while ((line = bufferedReader.readLine()) != null) {
                final String packageName = line.substring(line.indexOf(':') + 1);
                result.add(packageName);
            }
            bufferedReader.close();
            process.waitFor();
        }
		catch (Exception e)
		{
            e.printStackTrace();
        }
        if (bufferedReader != null)
        {
            try
			{
                bufferedReader.close();
            }
            catch (Exception e) {
            }
        }
        return result;
    }

    @Override
    public void Uninstall(String packageName) {
    }
}