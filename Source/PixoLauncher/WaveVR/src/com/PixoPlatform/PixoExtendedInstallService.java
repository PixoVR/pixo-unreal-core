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

        CustomizedService.init(AppContext, new CustomizedService.InitListener() {
            @Override
            public void onConnected() {
                Log.i(TAG, "CustomizedService connected");
                String configPackCode = CustomizedService.getConfigPackRecognitionCode();
                Log.i(TAG, "Recognition code: " + configPackCode);
                if(configPackCode == null || configPackCode.isEmpty()) {
                    Log.i(TAG, "Importing config pack.");
                    ImportConfigPack();
                }
            }

            @Override
            public void onDisconnected() {
                Log.i(TAG, "CustomizedService disconnected");
            }
        });
	}

	public PixoExtendedInstallService(String name) {
		super(name);
	}

    @Override
	public void onDestroy() {
		super.onDestroy();
		CancelInstall = true;
	}

	@Override
	protected void onHandleIntent(Intent InIntent) {
        super.onHandleIntent(InIntent);
        Log.d(TAG, "Handling PPlatform install service intent.");

        Install(PackageName, APKPackage);
    }

    @Override
    protected void Setup() {
        Log.d(TAG, "HTC PixoExtendedInstallService Setup.");

        if(AppContext == null)
        {
            Log.d(TAG, "Getting app context.");
            AppContext = getApplicationContext();
        }

        if(IsSetup == false)
        {
            try
            {
                IsSetup = true;
                File externalFile = null;
                if(AppContext != null)
                {
                    Log.d(TAG, "Getting external files directory.");
                    externalFile = AppContext.getExternalFilesDir(null);
                }

                File keyFile = new File(externalFile, "PIXOConfigImage.key");
                File imageFile = new File(externalFile, "PIXOConfigImage.zip");

                String packListener = mConfigPackListener.toString();
                Log.d(TAG, packListener);

                if(!keyFile.exists()) {
                    Log.e(TAG, "Key file " + keyFile.getAbsolutePath() + " does not exist.");
                    IsSetup = false;
                    return;
                }

                if(!imageFile.exists()) {
                    Log.e(TAG, "Image file " + imageFile.getAbsolutePath() + " does not exist.");
                    IsSetup = false;
                    return;
                }

                Log.d(TAG, "Found the image and key file.");

                CustomizedService.importConfigPackThirdParty(imageFile.getAbsolutePath(), keyFile.getAbsolutePath(), mConfigPackListener);
            }
            catch(Exception e)
            {
                Log.e(TAG, "Exception trying to setup install service with error " + e);
            }
        }
    }

    @Override
    public void Install(String packageName, PixoItemPackage apkPackage) {
        Log.i(TAG, "PixoIntallerService - Installing " + packageName + " from path " + apkPackage.ApkFile);

        if(IsSetup == true)
        {
            PixoEventNotifier.getInstance().InstallationStarted(packageName);
            try {
                CustomizedService.installApp(apkPackage.ApkFile, true, mInstallAppListener);
            }
            catch(Exception e) {
                Log.e(TAG, "Exception trying to install " + packageName + " with error " + e);
                PixoEventNotifier.getInstance().InstallationFailed(packageName);
            }
        }
        else
        {
            PixoEventNotifier.getInstance().InstallationCanceled(packageName);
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