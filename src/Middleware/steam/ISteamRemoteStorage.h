#pragma once

#include "steam/SteamClientpublic.h"

enum ERemoteStoragePlatform {
    k_ERemoteStoragePlatformNone = 0,
    k_ERemoteStoragePlatformWindows = 1,
    k_ERemoteStoragePlatformOSX = 2,
    k_ERemoteStoragePlatformPS3 = 4,
    k_ERemoteStoragePlatformReserved1 = 8,
    k_ERemoteStoragePlatformReserved2 = 16,
    k_ERemoteStoragePlatformAll = -1,
};

class ISteamRemoteStorage {
public:
    virtual bool FileWrite(const char *, const void *, int) = 0;
    virtual int FileRead(const char *, void *, int) = 0;
    virtual bool FileForget(const char *) = 0;
    virtual bool FileDelete(const char *) = 0;
    virtual unsigned __int64 FileShare(const char *) = 0;
    virtual bool SetSyncPlatforms(const char *, ERemoteStoragePlatform) = 0;
    virtual bool FileExists(const char *) = 0;
    virtual bool FilePersisted(const char *) = 0;
    virtual int GetFileSize(const char *) = 0;
    virtual __int64 GetFileTimestamp(const char *) = 0;
    virtual ERemoteStoragePlatform GetSyncPlatforms(const char *) = 0;
    virtual int GetFileCount() = 0;
    virtual const char *GetFileNameAndSize(int, int *) = 0;
    virtual bool GetQuota(int *, int *) = 0;
    virtual bool IsCloudEnabledForAccount() = 0;
    virtual bool IsCloudEnabledForApp() = 0;
    virtual void SetCloudEnabledForApp(bool) = 0;
    virtual unsigned __int64 UGCDownload(unsigned __int64) = 0;
    virtual bool GetUGCDetails(unsigned __int64, unsigned int *, char **, int *, CSteamID *) = 0;
    virtual int UGCRead(unsigned __int64, void *, int) = 0;
    virtual int GetCachedUGCCount() = 0;
    virtual unsigned __int64 GetCachedUGCHandle(int) = 0;
};
