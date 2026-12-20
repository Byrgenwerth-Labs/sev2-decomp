#pragma once

#include "steam/isteamuserstats.h"
#include "steam/isteamutils.h"

class CCallbackBase {
public:
    CCallbackBase();
    virtual void Run(void *) = 0;
    virtual void Run(void *, bool, unsigned __int64) = 0;
    int GetICallback();
    virtual int GetCallbackSizeBytes() = 0;
    enum {
        k_ECallbackFlagsRegistered = 1,
        k_ECallbackFlagsGameServer = 2
    };
protected:
    unsigned char m_nCallbackFlags;
    int m_iCallback;
};

extern "C" {
    __declspec(dllimport) ISteamUserStats *__cdecl SteamUserStats();
    __declspec(dllimport) ISteamUtils *__cdecl SteamUtils();
    __declspec(dllimport) void __cdecl SteamAPI_RegisterCallback(CCallbackBase *, int);
    __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallback(CCallbackBase *);
    __declspec(dllimport) void __cdecl SteamAPI_RegisterCallResult(CCallbackBase *, unsigned __int64);
    __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallResult(CCallbackBase *, unsigned __int64);
}
