#pragma once

#include "steam/SteamClientpublic.h"

enum EVoiceResult {
    k_EVoiceResultOK = 0,
    k_EVoiceResultNotInitialized = 1,
    k_EVoiceResultNotRecording = 2,
    k_EVoiceResultNoData = 3,
    k_EVoiceResultBufferTooSmall = 4,
    k_EVoiceResultDataCorrupted = 5,
    k_EVoiceResultRestricted = 6,
    k_EVoiceResultUnsupportedCodec = 7,
};

enum EBeginAuthSessionResult {
    k_EBeginAuthSessionResultOK = 0,
    k_EBeginAuthSessionResultInvalidTicket = 1,
    k_EBeginAuthSessionResultDuplicateRequest = 2,
    k_EBeginAuthSessionResultInvalidVersion = 3,
    k_EBeginAuthSessionResultGameMismatch = 4,
    k_EBeginAuthSessionResultExpiredTicket = 5,
};

enum EUserHasLicenseForAppResult {
    k_EUserHasLicenseResultHasLicense = 0,
    k_EUserHasLicenseResultDoesNotHaveLicense = 1,
    k_EUserHasLicenseResultNoAuth = 2,
};

struct SteamServersConnected_t {
    enum { k_iCallback = 101 };
};

struct SteamServerConnectFailure_t {
    enum { k_iCallback = 102 };
    EResult m_eResult;
};

struct SteamServersDisconnected_t {
    enum { k_iCallback = 103 };
    EResult m_eResult;
};

struct ValidateAuthTicketResponse_t {
    enum { k_iCallback = 143 };
    CSteamID m_SteamID;
    EAuthSessionResponse m_eAuthSessionResponse;
};

class ISteamUser {
public:
    virtual int GetHSteamUser() = 0;
    virtual bool BLoggedOn() = 0;
    virtual CSteamID GetSteamID() = 0;
    virtual int InitiateGameConnection(void *, int, CSteamID, unsigned int, unsigned short, bool) = 0;
    virtual void TerminateGameConnection(unsigned int, unsigned short) = 0;
    virtual void TrackAppUsageEvent(CGameID, int, const char *) = 0;
    virtual bool GetUserDataFolder(char *, int) = 0;
    virtual void StartVoiceRecording() = 0;
    virtual void StopVoiceRecording() = 0;
    virtual EVoiceResult GetAvailableVoice(unsigned int *, unsigned int *, unsigned int = 0) = 0;
    virtual EVoiceResult GetVoice(bool, void *, unsigned int, unsigned int *, bool, void *, unsigned int, unsigned int *, unsigned int = 0) = 0;
    virtual EVoiceResult DecompressVoice(const void *, unsigned int, void *, unsigned int, unsigned int *, unsigned int = 0) = 0;
    virtual unsigned int GetVoiceOptimalSampleRate() = 0;
    virtual unsigned int GetAuthSessionTicket(void *, int, unsigned int *) = 0;
    virtual EBeginAuthSessionResult BeginAuthSession(const void *, int, CSteamID) = 0;
    virtual void EndAuthSession(CSteamID) = 0;
    virtual void CancelAuthTicket(unsigned int) = 0;
    virtual EUserHasLicenseForAppResult UserHasLicenseForApp(CSteamID, unsigned int) = 0;
    virtual bool BIsBehindNAT() = 0;
    virtual void AdvertiseGame(CSteamID, unsigned int, unsigned short) = 0;
    virtual unsigned __int64 RequestEncryptedAppTicket(void *, int) = 0;
    virtual bool GetEncryptedAppTicket(void *, int, unsigned int *) = 0;
};
