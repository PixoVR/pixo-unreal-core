package com.Pixo.PixoPlatform;

import android.util.Log;

public class PixoEventNotifier {
    protected static final String TAG = "PixoEventNotifier";
    protected static PixoEventNotifier Instance = null;

    public static PixoEventNotifier getInstance() {
        if(Instance == null) {
            Instance = new PixoEventNotifier();
        }

        return Instance;
    }

    // Downloads
    public native void nativePDownloadStartedCallback(int DownloadSize);
    public native void nativePDownloadCompleteCallback();
    public native void nativePDownloadProgressCallback(float ProgressPercentage);
    public native void nativePDownloadCanceledCallback();
    public native void nativePDownloadFailedCallback();

    public void DownloadStarted(int DownloadSize) {
        nativePDownloadStartedCallback(DownloadSize);
    }

    public void DownloadCompleted() {
        nativePDownloadCompleteCallback();
    }

    public void DownloadProgressUpdate(float ProgressPercentage) {
        nativePDownloadProgressCallback(ProgressPercentage);
    }

    public void DownloadCanceled() {
        nativePDownloadCanceledCallback();
    }

    public void DownloadFailed() {
        nativePDownloadFailedCallback();
    }

    // Extractions
    public native void nativePExtractionStartedCallback();
    public native void nativePExtractionCompletedCallback();

    public void ExtractionStarted() {
        nativePExtractionStartedCallback();
    }

    public void ExtractionCompleted() {
        nativePExtractionCompletedCallback();
    }


    // Other Notification Types
    public native void nativePInstallReadyCallback(String PackageName, long InstallSize);

    public void InstallReady(PixoItemPackage Item) {
        nativePInstallReadyCallback(Item.PackageName, Item.getSize());
    }


    // Installation
    public native void nativePInstallationStartedCallback(String PackageName);
    public native void nativePInstallationCompletedCallback(String PackageName);
    public native void nativePInstallationCanceledCallback(String PackageName);
    public native void nativePInstallationFailedCallback(String PackageName);
    public native void nativePInstallationProgressedCallback(String PackageName, float ProgressPercentage);

    public void InstallationStarted(String PackageName) {
        nativePInstallationStartedCallback(PackageName);
    }

    public void InstallationCompleted(String PackageName) {
        nativePInstallationCompletedCallback(PackageName);
    }

    public void InstallationCanceled(String PackageName) {
        nativePInstallationCanceledCallback(PackageName);
    }

    public void InstallationFailed(String PackageName) {
        nativePInstallationFailedCallback(PackageName);
    }

	public void InstallationProgressed(String PackageName, float ProgressPercentage)
    {
        nativePInstallationProgressedCallback(PackageName, ProgressPercentage);
        Log.d(TAG, "Install for " + PackageName + " at " + ProgressPercentage + " percent completed.");
    }


    // Uninstall
    public native void nativePUninstallationStartedCallback(String PackageName);
    public native void nativePUninstallationCompletedCallback(String PackageName);
    public native void nativePUninstallationFailedCallback(String PackageName);
    public native void nativePUninstallationCanceledCallback(String PackageName);

    public void UninstallationStarted(String PackageName) {
        nativePUninstallationStartedCallback(PackageName);
    }

    public void UninstallationCompleted(String PackageName) {
        nativePUninstallationCompletedCallback(PackageName);
    }

    public void UninstallationCanceled(String PackageName) {
        nativePUninstallationCanceledCallback(PackageName);
    }

    public void UninstallationFailed(String PackageName) {
        nativePUninstallationFailedCallback(PackageName);
    }
}
