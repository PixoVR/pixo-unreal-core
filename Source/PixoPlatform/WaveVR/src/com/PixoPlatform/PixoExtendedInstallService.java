package com.Pixo.PixoPlatform;

import com.htc.customizedlib.ConfigPackManager;
import com.htc.customizedlib.CustomizedService;
import com.htc.customizedlib.AppManager;
import android.util.Log;
import android.content.Context;
import android.os.Environment;
import android.os.ResultReceiver;
import android.app.IntentService;
import android.content.Intent;
import android.os.Bundle;
import java.io.File;

public class PixoExtendedInstallService extends PixoInstallerService {

    protected AppManager.InstallAppListener mInstallAppListener = new AppManager.InstallAppListener() {
        @Override
        public void onSuccess(String appPath) {
            Log.d(TAG, "onSuccess, appPath:" + appPath);
            PixoEventNotifier.getInstance().InstallationCompleted(appPath);
        }
    
        @Override
        public void onFail(String appPath, int errorCode, String errorMessage) {
            Log.d(TAG, "onFail, appPath:" + appPath + ", errorCode = " + errorCode + ", errorMessage = " + errorMessage);
            PixoEventNotifier.getInstance().InstallationFailed(appPath);
        }
    };

    protected AppManager.UninstallAppListener mUninstallAppListener = new AppManager.UninstallAppListener() {
        @Override
        public void onSuccess(String packageName) {
            Log.d(TAG, "onSuccess, packageName:" + packageName);
            PixoEventNotifier.getInstance().UninstallationCompleted(packageName);
        }

        @Override
        public void onFail(String packageName, int errorCode, String errorMessage) {
            Log.d(TAG, "onFail, packageName:" + packageName + ", errorCode = " + errorCode + ", errorMessage = " +
            errorMessage);
            PixoEventNotifier.getInstance().UninstallationFailed(packageName);
        }
    };

    protected final ConfigPackManager.ConfigPackListener mConfigPackListener = new ConfigPackManager.ConfigPackListener() {
        @Override
        public void onSuccess() {
            Log.d(TAG, "ConfigPack onSuccess");
        }

        @Override
        public void onFail(int errorCode, String errorMessage) {
            Log.i(TAG, "ConfigPack onFail, errorCode = " + errorCode + ", errorMessage = " + errorMessage);
        }
    };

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
        Log.d(TAG, "Handling PPlatform install service intent.");
		Bundle IntentBundle = InIntent.getExtras();
		if (null == IntentBundle) {
			Log.w(TAG, "Missing intent bundle.");		
			return;
		}

		if (!IntentBundle.containsKey(INSTALL_PACKAGE)) {
			Log.w(TAG, "Intent bundle is missing install apk package.");
			return;
		}

		InstallResultReceiver = IntentBundle.getParcelable(INSTALL_RECEIVER);
		PackageName = IntentBundle.getString(INSTALL_NAME);
        APKPackage = IntentBundle.getParcelable(INSTALL_PACKAGE);
    }

    @Override
    protected void Setup() {
        if(IsSetup == false)
        {
            IsSetup = true;
            File externalFile = AppContext.getExternalFilesDir(null);
            File keyFile = new File(externalFile, "PIXOConfigImage.key");
            File imageFile = new File(externalFile, "PIXOConfigImage.zip");

            if(!keyFile.exists()) {
                Log.e(TAG, "Key file " + keyFile.getAbsolutePath() + " does not exist.");
                return;
            }

            if(!imageFile.exists()) {
                Log.e(TAG, "Image file " + imageFile.getAbsolutePath() + " does not exist.");
                return;
            }

            Log.d(TAG, "Found the image and key file.");

            //CustomizedService.importConfigPackThirdParty(imageFile.getAbsolutePath(), keyFile.getAbsolutePath(), mConfigPackListener);
        }
    }

    @Override
    public void Install(String packageName, PixoItemPackage apkPackage) {
        Log.i(TAG, "PixoIntallerService - Installing " + packageName + " from path " + apkPackage.ApkFile);

        PixoEventNotifier.getInstance().InstallationStarted(packageName);
        try {
            CustomizedService.installApp(apkPackage.ApkFile, true, mInstallAppListener);
        }
        catch(Exception e) {
            Log.e(TAG, "Exception trying to install " + packageName + " with error " + e);
            PixoEventNotifier.getInstance().InstallationFailed(packageName);
        }
    }

    // This code is neccessary to force proper Java compilation.
    public static void TestThreadFunction() {
        new Thread(()-> {
            Log.i(TAG, "test lambda expression");
        }).start();
    }

    @Override
    public void Uninstall(String packageName) {
        Log.i(TAG, "PixoIntallerService - Uninstall " + packageName);

        PixoEventNotifier.getInstance().UninstallationStarted(packageName);
        try {
            CustomizedService.uninstallApp(packageName, mUninstallAppListener);
        }
        catch(Exception e) {
            Log.e(TAG, "Exception trying to uninstall " + packageName + " with error " + e);
            PixoEventNotifier.getInstance().UninstallationFailed(packageName);
        }
    }
}