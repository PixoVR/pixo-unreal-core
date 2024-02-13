package com.Pixo.PixoPlatform;

import android.util.Log;
import android.content.Context;
import android.os.RemoteException;
import com.pvr.tobservice.ToBServiceHelper;
import com.pvr.tobservice.enums.PBS_PackageControlEnum;
import com.pvr.tobservice.interfaces.IIntCallback;

public class PixoPicoInstallService implements PixoInstallerService {

    private static String TAG = "PixoPicoInstallerService";

    public PixoPicoInstallService() {
		super("PixoPicoInstallService");
	}

	public PixoPicoInstallService(String name) {
		super(name);
	}

    @Override
	public void onDestroy() {
		super.onDestroy();
		CancelInstall = true;
	}

    @Override
    protected void onHandleIntent(Intent InIntent) {
        Log.d(TAG, "Handling Pico install service intent.");
        Super(InIntent);

        Install(PackageName, APKPackage);
    }

    @Override
    public void Install(String packageName, PixoItemPackage apkPackage) {
        Log.d(TAG, "PVRPicoInstallListener - Installing " + packageName + " from path " + apkPackage.ApkFile);

        PackageName = packageName;
        
        try {
            ToBServiceHelper.getInstance().getServiceBinder().pbsControlAPPManger(
                PBS_PackageControlEnum.PACKAGE_SILENCE_INSTALL, apkPackage.ApkFile, 0, new IIntCallback.Stub() {
                    @Override
                    public void callback(int result) throws RemoteException {
                        Log.d(TAG, "ToBServiceHelper - Install Callback: "+result);
        
                        if(result == 0) {
                            Log.d(TAG, "Install completed.");
                            if((apkPackage.ObbFile != null && !apkPackage.ObbFile.trim().isEmpty()) || 
                                apkPackage.ItemFiles.size() > 2) {
                                PixoAsyncMoveFile MoveFileTask = new PixoAsyncMoveFile(context);
                                MoveFileTask.execute(apkPackage);
                            }
                            else
                            {
                                PixoEventNotifier.getInstance().InstallationCompleted(PackageName);
                            }
                        }
                        else {
                            Log.d(TAG, "Install failed.");
                            PixoEventNotifier.getInstance().InstallationFailed(PackageName);
                        }
                    }
            });
        }
        catch(Exception e) {
            Log.e(TAG, "ToBServiceHelper install failed." + e);
            //InstallFailed(mPackageName, e.getMessage());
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
        Log.i(TAG, "PVRWaveVRInstallListener - Uninstall " + packageName);

        UninstallStarted(packageName);
        try {
            CustomizedService.uninstallApp(packageName, mUninstallAppListener);
        }
        catch(Exception e) {
            Log.e(TAG, "Exception trying to uninstall " + packageName + " with error " + e);
            UninstallFailed(packageName, e.getMessage());
        }
    }
}