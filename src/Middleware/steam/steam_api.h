#pragma once

#include "steam/isteamuserstats.h"
#include "steam/ISteamapps.h"
#include "steam/ISteamUtils.h"
extern "C" __declspec(dllimport) ISteamUserStats *__cdecl SteamUserStats();
extern "C" __declspec(dllimport) ISteamUtils *__cdecl SteamUtils();


















































































































































// vtable: 0x019BF16C
class CCallbackBase {
public:
    // match: 0x01400D60
    CCallbackBase() : m_nCallbackFlags(0), m_iCallback(0) {}
    virtual void Run(void *) = 0;
    virtual void Run(void *, bool, unsigned __int64) = 0;
    int GetICallback();
    virtual int GetCallbackSizeBytes() = 0;

protected:
    enum {
        k_ECallbackFlagsRegistered = 1,
        k_ECallbackFlagsGameServer = 2
    };

    unsigned char m_nCallbackFlags;
    int m_iCallback;
};

extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallback(CCallbackBase *, int);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallback(CCallbackBase *);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallResult(CCallbackBase *, unsigned __int64);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallResult(CCallbackBase *, unsigned __int64);
