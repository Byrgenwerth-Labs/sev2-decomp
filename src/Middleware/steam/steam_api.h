#pragma once

#include "steam/isteamuserstats.h"
#include "steam/ISteamapps.h"
#include "steam/ISteamUtils.h"
extern "C" __declspec(dllimport) ISteamUserStats *__cdecl SteamUserStats();
extern "C" __declspec(dllimport) ISteamUtils *__cdecl SteamUtils();
#include "steam/ISteamMatchmaking.h"
extern "C" __declspec(dllimport) ISteamMatchmaking *__cdecl SteamMatchmaking();
extern "C" __declspec(dllimport) ISteamMatchmakingServers *__cdecl SteamMatchmakingServers();
#include "steam/ISteamNetworking.h"
#include "steam/ISteamUser.h"
#include "steam/ISteamFriends.h"
#include "steam/ISteamRemoteStorage.h"
extern "C" __declspec(dllimport) ISteamNetworking *__cdecl SteamNetworking();
extern "C" __declspec(dllimport) ISteamUser *__cdecl SteamUser();
extern "C" __declspec(dllimport) ISteamFriends *__cdecl SteamFriends();
extern "C" __declspec(dllimport) ISteamRemoteStorage *__cdecl SteamRemoteStorage();

extern "C" __declspec(dllimport) bool __cdecl SteamAPI_Init();
extern "C" __declspec(dllimport) void __cdecl SteamAPI_Shutdown();
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RunCallbacks();
extern "C" __declspec(dllimport) bool __cdecl SteamAPI_RestartAppIfNecessary(unsigned int);

class CCallbackBase;
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallback(CCallbackBase *, int);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallback(CCallbackBase *);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallResult(CCallbackBase *, unsigned __int64);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallResult(CCallbackBase *, unsigned __int64);


































































































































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

// vtable: 0x019C024C
// vtable: 0x019C023C
template<class T, class P>
class CCallResult : private CCallbackBase {
    typedef void (T::*func_t)(P *, bool);
public:

    // match: 0x01411580
    CCallResult()
    {

        m_hAPICall = 0;
        m_pObj = NULL;
        m_Func = NULL;
        m_iCallback = P::k_iCallback;
    }
    // match: 0x01411620
    void Set(unsigned __int64 hAPICall, T *p, func_t func)
    {
        if (m_hAPICall) {
            SteamAPI_UnregisterCallResult(this, m_hAPICall);
        }
        m_hAPICall = hAPICall;
        m_pObj = p;
        m_Func = func;

        if (hAPICall) {
            SteamAPI_RegisterCallResult(this, hAPICall);
        }
    }

    bool IsActive() const;


    // match: 0x014124B0
    void Cancel()
    {
        if (m_hAPICall) {

            SteamAPI_UnregisterCallResult(this, m_hAPICall);
            m_hAPICall = 0;
        }

    }
    // match: 0x01411710
    ~CCallResult()
    {
        Cancel();
    }
private:
    // match: 0x01411770
    virtual void Run(void *pvParam)
    {
        m_hAPICall = 0;
        (m_pObj->*m_Func)(static_cast<P *>(pvParam), false);
    }
    // match: 0x014117F0
    virtual void Run(void *pvParam, bool bIOFailure, unsigned __int64 hSteamAPICall) {
        if (hSteamAPICall == m_hAPICall) {

            m_hAPICall = 0;
            (m_pObj->*m_Func)(static_cast<P *>(pvParam), bIOFailure);
        }
    }
    // match: 0x014118B0
    virtual int GetCallbackSizeBytes() {
        return sizeof(P);
    }

    unsigned __int64 m_hAPICall;
    T *m_pObj;
    func_t m_Func;
};













// vtable: 0x019C025C
template<class T, class P, bool bGameServer>
class CCallback : private CCallbackBase {
    typedef void (T::*func_t)(P *);

public:
    // match: 0x01411C60
    CCallback(T *pObj, func_t func) : m_pObj(pObj), m_Func(func)
    {
        if (pObj && func) {
            Register(pObj, func);
        }
    }
    // match: 0x01411D00
    ~CCallback() {
        if (m_nCallbackFlags & k_ECallbackFlagsRegistered) {
            Unregister();
        }
    }
    // match: 0x01412610
    void Register(T *pObj, func_t func)
    {
        if (!pObj || !func) {
            return;
        }
        if (m_nCallbackFlags & k_ECallbackFlagsRegistered) {
            Unregister();
        }
        if (bGameServer) {

            m_nCallbackFlags |= k_ECallbackFlagsGameServer;
        }
        m_pObj = pObj;
        m_Func = func;

        SteamAPI_RegisterCallback(this, P::k_iCallback);
    }
    // match: 0x014126E0
    void Unregister()
    {

        SteamAPI_UnregisterCallback(this);
    }
    void SetGameserverFlag();
private:
    // match: 0x01411D70
    virtual void Run(void *pvParam)
    {
        (m_pObj->*m_Func)(static_cast<P *>(pvParam));
    }
    // match: 0x01411DE0
    virtual void Run(void *pvParam, bool, unsigned __int64) {
        (m_pObj->*m_Func)(static_cast<P *>(pvParam));
    }
    // match: 0x01411E50
    virtual int GetCallbackSizeBytes() {
        return sizeof(P);
    }

    T *m_pObj;
    func_t m_Func;
};
