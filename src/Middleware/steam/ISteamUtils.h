#pragma once

#include "steam/SteamClientpublic.h"

enum ENotificationPosition {
    k_EPositionTopLeft,
    k_EPositionTopRight,
    k_EPositionBottomLeft,
    k_EPositionBottomRight
};

enum ESteamAPICallFailure {
    k_ESteamAPICallFailureNone = -1,
    k_ESteamAPICallFailureSteamGone,
    k_ESteamAPICallFailureNetworkFailure,
    k_ESteamAPICallFailureInvalidHandle,
    k_ESteamAPICallFailureMismatchedCallback
};

struct SteamShutdown_t {
    enum { k_iCallback = 704 };
};

class ISteamUtils {
public:
    virtual unsigned int GetSecondsSinceAppActive() = 0; // vtable +0x00
    virtual unsigned int GetSecondsSinceComputerActive() = 0; // vtable +0x04
    virtual EUniverse GetConnectedUniverse() = 0; // vtable +0x08
    virtual unsigned int GetServerRealTime() = 0; // vtable +0x0C
    virtual const char *GetIPCountry() = 0; // vtable +0x10
    virtual bool GetImageSize(int, unsigned int *, unsigned int *) = 0; // vtable +0x14
    virtual bool GetImageRGBA(int, unsigned char *, int) = 0; // vtable +0x18
    virtual bool GetCSERIPPort(unsigned int *, unsigned short *) = 0; // vtable +0x1C
    virtual unsigned char GetCurrentBatteryPower() = 0; // vtable +0x20
    virtual unsigned int GetAppID() = 0; // vtable +0x24
    virtual void SetOverlayNotificationPosition(ENotificationPosition) = 0; // vtable +0x28
    virtual bool IsAPICallCompleted(unsigned __int64, bool *) = 0; // vtable +0x2C
    virtual ESteamAPICallFailure GetAPICallFailureReason(unsigned __int64) = 0; // vtable +0x30
    virtual bool GetAPICallResult(unsigned __int64, void *, int, int, bool *) = 0; // vtable +0x34
    virtual void RunFrame() = 0; // vtable +0x38
    virtual unsigned int GetIPCCallCount() = 0; // vtable +0x3C
    virtual void SetWarningMessageHook(void (__cdecl *)(int, const char *)) = 0; // vtable +0x40
    virtual bool IsOverlayEnabled() = 0; // vtable +0x44
    virtual bool BOverlayNeedsPresent() = 0; // vtable +0x48
    virtual unsigned __int64 CheckFileSignature(const char *) = 0; // vtable +0x4C
};
