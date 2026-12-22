#pragma once

#include "steam/ISteamapps.h"

enum EResult /* : int */ {
    k_EResultOK = 1,
    k_EResultFail = 2,
    k_EResultNoConnection = 3,
    k_EResultInvalidPassword = 5,
    k_EResultLoggedInElsewhere = 6,
    k_EResultInvalidProtocolVer = 7,
    k_EResultInvalidParam = 8,
    k_EResultFileNotFound = 9,
    k_EResultBusy = 10,
    k_EResultInvalidState = 11,
    k_EResultInvalidName = 12,
    k_EResultInvalidEmail = 13,
    k_EResultDuplicateName = 14,
    k_EResultAccessDenied = 15,
    k_EResultTimeout = 16,
    k_EResultBanned = 17,
    k_EResultAccountNotFound = 18,
    k_EResultInvalidSteamID = 19,
    k_EResultServiceUnavailable = 20,
    k_EResultNotLoggedOn = 21,
    k_EResultPending = 22,
    k_EResultEncryptionFailure = 23,
    k_EResultInsufficientPrivilege = 24,
    k_EResultLimitExceeded = 25,
    k_EResultRevoked = 26,
    k_EResultExpired = 27,
    k_EResultAlreadyRedeemed = 28,
    k_EResultDuplicateRequest = 29,
    k_EResultAlreadyOwned = 30,
    k_EResultIPNotFound = 31,
    k_EResultPersistFailed = 32,
    k_EResultLockingFailed = 33,
    k_EResultLogonSessionReplaced = 34,
    k_EResultConnectFailed = 35,
    k_EResultHandshakeFailed = 36,
    k_EResultIOFailure = 37,
    k_EResultRemoteDisconnect = 38,
    k_EResultShoppingCartNotFound = 39,
    k_EResultBlocked = 40,
    k_EResultIgnored = 41,
    k_EResultNoMatch = 42,
    k_EResultAccountDisabled = 43,
    k_EResultServiceReadOnly = 44,
    k_EResultAccountNotFeatured = 45,
    k_EResultAdministratorOK = 46,
    k_EResultContentVersion = 47,
    k_EResultTryAnotherCM = 48,
    k_EResultPasswordRequiredToKickSession = 49,
    k_EResultAlreadyLoggedInElsewhere = 50,
    k_EResultSuspended = 51,
    k_EResultCancelled = 52,
    k_EResultDataCorruption = 53,
    k_EResultDiskFull = 54,
    k_EResultRemoteCallFailed = 55,
    k_EResultPasswordUnset = 56,
    k_EResultPSNAccountUnlinked = 57,
    k_EResultPSNTicketInvalid = 58,
    k_EResultPSNAccountAlreadyLinked = 59,
    k_EResultRemoteFileConflict = 60,
    k_EResultIllegalPassword = 61,
    k_EResultSameAsPreviousValue = 62,
    k_EResultAccountLogonDenied = 63,
    k_EResultCannotUseOldPassword = 64,
    k_EResultInvalidLoginAuthCode = 65,
    k_EResultAccountLogonDeniedNoMail = 66,
    k_EResultHardwareNotCapableOfIPT = 67,
    k_EResultIPTInitError = 68,
    k_EResultExpiredLoginAuthCode = 71,
};

// CSteamID is embedded at byte 12 of UserStatsReceived_t.
#include <pshpack1.h>
// pdbx: 0x99C1, 8 bytes
class CSteamID {
public:
    union SteamID_t {
        struct SteamIDComponent_t {
            /* 0x0000:0 */ unsigned int m_unAccountID : 32;
            /* 0x0004:0 */ unsigned int m_unAccountInstance : 20;
            /* 0x0004:20 */ unsigned int m_EAccountType : 4;
            /* 0x0004:24 */ EUniverse m_EUniverse : 8;
        };
        /* 0x0000 */ CSteamID::SteamID_t::SteamIDComponent_t m_comp;
        /* 0x0000 */ unsigned __int64 m_unAll64Bits;
    };
    CSteamID();
    CSteamID(unsigned int, EUniverse, EAccountType);
    CSteamID(unsigned int unAccountID, unsigned int unAccountInstance, EUniverse eUniverse, EAccountType eAccountType);
    CSteamID(unsigned __int64 ulSteamID);
    CSteamID(const char *, EUniverse);
private:
    CSteamID(unsigned int);
    CSteamID(int);
public:
    void Set(unsigned int, EUniverse, EAccountType);
    void InstancedSet(unsigned int unAccountID, unsigned int unInstance, EUniverse eUniverse, EAccountType eAccountType);
    void FullSet(unsigned __int64, EUniverse, EAccountType);
    void SetFromUint64(unsigned __int64 ulSteamID);
    unsigned __int64 ConvertToUint64() const;
    unsigned __int64 GetStaticAccountKey() const;
    void CreateBlankAnonLogon(EUniverse);
    void CreateBlankAnonUserLogon(EUniverse);
    bool BBlankAnonAccount() const;
    bool BGameServerAccount() const;
    bool BContentServerAccount() const;
    bool BClanAccount() const;
    bool BChatAccount() const;
    bool IsLobby() const;
    bool BIndividualAccount() const;
    bool BAnonAccount() const;
    bool BAnonUserAccount() const;
    bool BConsoleUserAccount() const;
    void SetAccountID(unsigned int);
    void SetAccountInstance(unsigned int);
    void ClearIndividualInstance();
    bool HasNoIndividualInstance() const;
    unsigned int GetAccountID() const;
    unsigned int GetUnAccountInstance() const;
    EAccountType GetEAccountType() const;
    EUniverse GetEUniverse() const;
    void SetEUniverse(EUniverse);
    bool IsValid() const;
    const char *Render() const;
    static const char *Render(unsigned __int64);
    void SetFromString(const char *, EUniverse);
    bool SetFromSteam2String(const char *, EUniverse);
    bool operator==(const CSteamID &val) const;
    bool operator!=(const CSteamID &val) const;
    bool operator<(const CSteamID &) const;
    bool operator>(const CSteamID &) const;
    bool BValidExternalSteamID() const;
private:
    /* 0x0000 */ CSteamID::SteamID_t m_steamid;
};

#include <poppack.h>

// pdbx: 0x99E4, 8 bytes
class CGameID {
public:
    enum EGameIDType {
        k_EGameIDTypeApp = 0,
        k_EGameIDTypeGameMod = 1,
        k_EGameIDTypeShortcut = 2,
        k_EGameIDTypeP2P = 3,
    };
    struct GameID_t {
        /* 0x0000:0 */ unsigned int m_nAppID : 24;
        /* 0x0000:24 */ unsigned int m_nType : 8;
        /* 0x0004:0 */ unsigned int m_nModID : 32;
    };
    CGameID();
    CGameID(unsigned __int64);
    CGameID(int);
    CGameID(unsigned int nAppID);
    CGameID(unsigned int, unsigned int);
    CGameID(const char *);
    const char *Render() const;
    static const char *Render(unsigned __int64);
    unsigned __int64 ToUint64() const;
    unsigned __int64 *GetUint64Ptr();
    void Set(unsigned __int64);
    bool IsMod() const;
    bool IsShortcut() const;
    bool IsP2PFile() const;
    bool IsSteamApp() const;
    unsigned int ModID() const;
    unsigned int AppID() const;
    bool operator==(const CGameID &) const;
    bool operator!=(const CGameID &) const;
    bool operator<(const CGameID &) const;
    bool IsValid() const;
    void Reset();
private:
    union {
        /* 0x0000 */ unsigned __int64 m_ulGameID;
        /* 0x0000 */ CGameID::GameID_t m_gameID;
    };
};















































































































































// match: 0x0108A470
inline CSteamID::CSteamID()
{

    m_steamid.m_comp.m_unAccountID = 0;
    m_steamid.m_comp.m_EAccountType = k_EAccountTypeInvalid;
    m_steamid.m_comp.m_EUniverse = k_EUniverseInvalid;
    m_steamid.m_comp.m_unAccountInstance = 0;
}




















// match: 0x01405900
inline CSteamID::CSteamID(unsigned int unAccountID, unsigned int unAccountInstance, EUniverse eUniverse, EAccountType eAccountType) { InstancedSet(unAccountID, unAccountInstance, eUniverse, eAccountType); }












// match: 0x013FAD80
inline CSteamID::CSteamID(unsigned __int64 ulSteamID)
{
    SetFromUint64(ulSteamID);
}


































// match: 0x01405970
inline void CSteamID::InstancedSet(unsigned int unAccountID, unsigned int unInstance, EUniverse eUniverse, EAccountType eAccountType) { m_steamid.m_comp.m_unAccountID = unAccountID; m_steamid.m_comp.m_EUniverse = eUniverse; m_steamid.m_comp.m_EAccountType = eAccountType; m_steamid.m_comp.m_unAccountInstance = unInstance; }























// match: 0x013FADE0
inline void CSteamID::SetFromUint64(unsigned __int64 ulSteamID)
{
    m_steamid.m_unAll64Bits = ulSteamID;
}








































// match: 0x013F8540
inline unsigned __int64 CSteamID::ConvertToUint64() const
{
    return m_steamid.m_unAll64Bits;
}









































































































































// match: 0x01089130
inline bool CSteamID::operator==(const CSteamID &val) const { return m_steamid.m_unAll64Bits == val.m_steamid.m_unAll64Bits; }

// match: 0x01414CE0
inline bool CSteamID::operator!=(const CSteamID &val) const { return !operator==(val); }

































// match: 0x010891D0
inline bool CSteamID::IsValid() const
{
    if (m_steamid.m_comp.m_EAccountType <= k_EAccountTypeInvalid || m_steamid.m_comp.m_EAccountType >= k_EAccountTypeMax)
        return false;

    if (m_steamid.m_comp.m_EUniverse <= k_EUniverseInvalid || m_steamid.m_comp.m_EUniverse >= k_EUniverseMax)
        return false;

    if (m_steamid.m_comp.m_EAccountType == k_EAccountTypeIndividual) {

        if (m_steamid.m_comp.m_unAccountID == 0 || m_steamid.m_comp.m_unAccountInstance > 2)
            return false;
    }

    if (m_steamid.m_comp.m_EAccountType == k_EAccountTypeClan) {

        if (m_steamid.m_comp.m_unAccountID == 0 || m_steamid.m_comp.m_unAccountInstance != 0)
            return false;
    }
    return true;
}


























































// match: 0x014226B0
inline CGameID::CGameID(unsigned int nAppID)
{

    m_ulGameID = 0;
    m_gameID.m_nAppID = nAppID;
}













































































// match: 0x01422720
inline unsigned __int64 CGameID::ToUint64() const
{
    return m_ulGameID;
}

enum EAuthSessionResponse {
    k_EAuthSessionResponseOK = 0,
    k_EAuthSessionResponseUserNotConnectedToSteam = 1,
    k_EAuthSessionResponseNoLicenseOrExpired = 2,
    k_EAuthSessionResponseVACBanned = 3,
    k_EAuthSessionResponseLoggedInElseWhere = 4,
    k_EAuthSessionResponseVACCheckTimedOut = 5,
    k_EAuthSessionResponseAuthTicketCanceled = 6,
    k_EAuthSessionResponseAuthTicketInvalidAlreadyUsed = 7,
    k_EAuthSessionResponseAuthTicketInvalid = 8,
};

enum EChatEntryType {
    k_EChatEntryTypeInvalid = 0,
    k_EChatEntryTypeChatMsg = 1,
    k_EChatEntryTypeTyping = 2,
    k_EChatEntryTypeInviteGame = 3,
    k_EChatEntryTypeEmote = 4,
    k_EChatEntryTypeLobbyGameStart = 5,
    k_EChatEntryTypeLeftConversation = 6,
};

enum EChatRoomEnterResponse {
    k_EChatRoomEnterResponseSuccess = 1,
    k_EChatRoomEnterResponseDoesntExist = 2,
    k_EChatRoomEnterResponseNotAllowed = 3,
    k_EChatRoomEnterResponseFull = 4,
    k_EChatRoomEnterResponseError = 5,
    k_EChatRoomEnterResponseBanned = 6,
    k_EChatRoomEnterResponseLimited = 7,
    k_EChatRoomEnterResponseClanDisabled = 8,
    k_EChatRoomEnterResponseCommunityBan = 9,
};
