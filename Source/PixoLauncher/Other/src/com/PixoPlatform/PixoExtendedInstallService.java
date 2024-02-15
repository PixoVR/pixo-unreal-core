package com.Pixo.PixoPlatform;

import android.util.Log;
import android.content.Context;
import android.os.Environment;
import android.os.ResultReceiver;
import android.app.IntentService;
import android.content.Intent;
import android.os.Bundle;
import java.io.File;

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
        Log.d(TAG, "Generic installer does nothing currently.");
    }

    @Override
    protected void Setup() {
    }

    @Override
    public void Install(String packageName, PixoItemPackage apkPackage) {
    }

    @Override
    public void Uninstall(String packageName) {
    }
}