#pragma once

#include "steam/ISteamapps.h"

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
