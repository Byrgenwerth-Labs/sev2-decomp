#pragma once

#include "steam/SteamClientpublic.h"

// pdbx: 0x99EF, 512 bytes
struct MatchMakingKeyValuePair_t {
    MatchMakingKeyValuePair_t();
    MatchMakingKeyValuePair_t(const char *, const char *);
    /* 0x0000 */ char m_szKey[256];
    /* 0x0100 */ char m_szValue[256];
};

// pdbx: 0x9A02, 8 bytes
class servernetadr_t {
public:
    void Init(unsigned int, unsigned short, unsigned short);
    unsigned short GetQueryPort() const;
    void SetQueryPort(unsigned short);
    unsigned short GetConnectionPort() const;
    void SetConnectionPort(unsigned short);
    unsigned int GetIP() const;
    void SetIP(unsigned int);
    const char *GetConnectionAddressString() const;
    const char *GetQueryAddressString() const;
    bool operator<(const servernetadr_t &) const;
    void operator=(const servernetadr_t &);
private:
    const char *ToString(unsigned int unIP, unsigned short usPort) const;
    /* 0x0000 */ unsigned short m_usConnectionPort;
    /* 0x0002 */ unsigned short m_usQueryPort;
    /* 0x0004 */ unsigned int m_unIP;
};

// pdbx: 0x9A10, 372 bytes
class gameserveritem_t {
public:
    gameserveritem_t();
    const char *GetName() const;
    void SetName(const char *);
    /* 0x0000 */ servernetadr_t m_NetAdr;
    /* 0x0008 */ int m_nPing;
    /* 0x000C */ bool m_bHadSuccessfulResponse;
    /* 0x000D */ bool m_bDoNotRefresh;
    /* 0x000E */ char m_szGameDir[32];
    /* 0x002E */ char m_szMap[32];
    /* 0x004E */ char m_szGameDescription[64];
    /* 0x0090 */ unsigned int m_nAppID;
    /* 0x0094 */ int m_nPlayers;
    /* 0x0098 */ int m_nMaxPlayers;
    /* 0x009C */ int m_nBotPlayers;
    /* 0x00A0 */ bool m_bPassword;
    /* 0x00A1 */ bool m_bSecure;
    /* 0x00A4 */ unsigned int m_ulTimeLastPlayed;
    /* 0x00A8 */ int m_nServerVersion;
private:
    /* 0x00AC */ char m_szServerName[64];
public:
    /* 0x00EC */ char m_szGameTags[128];
    /* 0x016C */ CSteamID m_steamID;
};
