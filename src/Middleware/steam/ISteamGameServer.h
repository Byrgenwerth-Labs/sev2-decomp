#pragma once

#include "steam/SteamClientpublic.h"
#include "steam/ISteamUser.h"

enum EDenyReason {
    k_EDenyInvalid = 0,
    k_EDenyInvalidVersion = 1,
    k_EDenyGeneric = 2,
    k_EDenyNotLoggedOn = 3,
    k_EDenyNoLicense = 4,
    k_EDenyCheater = 5,
    k_EDenyLoggedInElseWhere = 6,
    k_EDenyUnknownText = 7,
    k_EDenyIncompatibleAnticheat = 8,
    k_EDenyMemoryCorruption = 9,
    k_EDenyIncompatibleSoftware = 10,
    k_EDenySteamConnectionLost = 11,
    k_EDenySteamConnectionError = 12,
    k_EDenySteamResponseTimedOut = 13,
    k_EDenySteamValidationStalled = 14,
    k_EDenySteamOwnerLeftGuestUser = 15,
};

struct GSClientApprove_t {
    enum { k_iCallback = 201 };
    CSteamID m_SteamID;
};

struct GSClientDeny_t {
    enum { k_iCallback = 202 };
    CSteamID m_SteamID;
    EDenyReason m_eDenyReason;
    char m_rgchOptionalText[128];
};

struct GSPolicyResponse_t {
    enum { k_iCallback = 115 };
    unsigned char m_bSecure;
};

class ISteamGameServer {
public:
    virtual void LogOn() = 0; // vtable +0x00
    virtual void LogOff() = 0; // vtable +0x04
    virtual bool BLoggedOn() = 0; // vtable +0x08
    virtual bool BSecure() = 0; // vtable +0x0C
    virtual CSteamID GetSteamID() = 0; // vtable +0x10
    virtual bool SendUserConnectAndAuthenticate(unsigned int, const void *, unsigned int, CSteamID *) = 0; // vtable +0x14
    virtual CSteamID CreateUnauthenticatedUserConnection() = 0; // vtable +0x18
    virtual void SendUserDisconnect(CSteamID) = 0; // vtable +0x1C
    virtual bool BUpdateUserData(CSteamID, const char *, unsigned int) = 0; // vtable +0x20
    virtual bool BSetServerType(unsigned int, unsigned int, unsigned short, unsigned short, unsigned short, const char *, const char *, bool) = 0; // vtable +0x24
    virtual void UpdateServerStatus(int, int, int, const char *, const char *, const char *) = 0; // vtable +0x28
    virtual void UpdateSpectatorPort(unsigned short) = 0; // vtable +0x2C
    virtual void SetGameTags(const char *) = 0; // vtable +0x30
    virtual void GetGameplayStats() = 0; // vtable +0x34
    virtual unsigned __int64 GetServerReputation() = 0; // vtable +0x38
    virtual bool RequestUserGroupStatus(CSteamID, CSteamID) = 0; // vtable +0x3C
    virtual unsigned int GetPublicIP() = 0; // vtable +0x40
    virtual void SetGameData(const char *) = 0; // vtable +0x44
    virtual EUserHasLicenseForAppResult UserHasLicenseForApp(CSteamID, unsigned int) = 0; // vtable +0x48
    virtual unsigned int GetAuthSessionTicket(void *, int, unsigned int *) = 0; // vtable +0x4C
    virtual EBeginAuthSessionResult BeginAuthSession(const void *, int, CSteamID) = 0; // vtable +0x50
    virtual void EndAuthSession(CSteamID) = 0; // vtable +0x54
    virtual void CancelAuthTicket(unsigned int) = 0; // vtable +0x58
};
