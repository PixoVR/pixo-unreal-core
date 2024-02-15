package com.Pixo.PixoPlatform;

import android.content.Context;
import android.content.Intent;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.os.ResultReceiver;
import android.util.Log;

public class PixoDownloader extends ResultReceiver {
    protected static final String TAG = "PPlatform";
    
    Context AppContext;
    String DownloadUrl;
    int HeadsetType;
    PixoEventNotifier EventNotifier;
    private Intent ServiceIntent = null;

    public PixoDownloader(Handler handler) {
        super(handler);
    }

    public static PixoDownloader createDownloader(Context InAppContext, String InDownloadUrl, int InHeadsetType) {
        Log.d(TAG, "Creating a downloader with url " + InDownloadUrl + ".");
        Handler handler = new Handler(Looper.getMainLooper());
        PixoDownloader DownloaderInstance = new PixoDownloader(handler);
        DownloaderInstance.AppContext = InAppContext;
        DownloaderInstance.DownloadUrl = InDownloadUrl;
        DownloaderInstance.EventNotifier = PixoEventNotifier.getInstance();
        DownloaderInstance.HeadsetType = InHeadsetType;
        return DownloaderInstance;
    }

    public void startDownloadPackage() {
        Log.d(TAG, "StartDownloadPackage for URL " + DownloadUrl);
        ServiceIntent = new Intent(AppContext, PixoDownloaderService.class);
        ServiceIntent.putExtra(PixoDownloaderService.DOWNLOAD_URL, DownloadUrl);
        ServiceIntent.putExtra(PixoDownloaderService.DOWNLOADER_RECEIVER, this);
        Log.d(TAG, "Starting download service intent.");
        AppContext.startService(ServiceIntent);
    }

    public void cancelDownloadPackage() {
        AppContext.stopService(ServiceIntent);
    }

    @Override
    protected void onReceiveResult(int ResultCode, Bundle ResultData) {
        super.onReceiveResult(ResultCode, ResultData);

        if (EventNotifier == null) {
            return;
        }

        if (ResultCode == PixoDownloaderService.STATUS_OK)
        {
            if (ResultData.containsKey(PixoDownloaderService.DOWNLOAD_STARTED)
                && ResultData.getBoolean(PixoDownloaderService.DOWNLOAD_STARTED))
            {
                int downloadSize = ResultData.getInt(PixoDownloaderService.DOWNLOAD_SIZE);
                EventNotifier.DownloadStarted(downloadSize);
            } 
            else if (ResultData.containsKey(PixoDownloaderService.DOWNLOAD_COMPLETED)
                && ResultData.getBoolean(PixoDownloaderService.DOWNLOAD_COMPLETED))
            {
                EventNotifier.DownloadCompleted();
            } 
            else if (ResultData.containsKey(PixoDownloaderService.DOWNLOAD_PROGRESS))
            {
                int progress = ResultData.getInt(PixoDownloaderService.DOWNLOAD_PROGRESS);
                EventNotifier.DownloadProgressUpdate(progress);
            } 
            else if (ResultData.containsKey(PixoDownloaderService.DOWNLOAD_EXTRACTION_STARTED))
            {
                EventNotifier.DownloadProgressUpdate(0);
                EventNotifier.ExtractionStarted();
            } 
            else if (ResultData.containsKey(PixoDownloaderService.DOWNLOAD_EXTRACTION_COMPLTED))
            {
                EventNotifier.ExtractionCompleted();
            } 
            else if (ResultData.containsKey(PixoDownloaderService.DOWNLOADER_READY_TO_INSTALL))
            {
                PixoItemPackage Item = ResultData.getParcelable(PixoDownloaderService.DOWNLOAD_PACKAGE);
                EventNotifier.InstallReady(Item);
                PixoInstaller APKInstaller = PixoInstaller.createInstaller(AppContext, Item.PackageName, Item, HeadsetType);
                APKInstaller.startInstallPackage();
            }
        }
        else if (ResultCode == PixoDownloaderService.STATUS_FAILED)
        {
            if (ResultData.containsKey(PixoDownloaderService.DOWNLOAD_CANCELED))
            {
                EventNotifier.DownloadCanceled();
            }
            else
            {
                EventNotifier.DownloadFailed();
            }
        }
    }
}
