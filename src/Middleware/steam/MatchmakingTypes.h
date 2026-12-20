#pragma once

#include <stdio.h>
#include "steam/SteamClientpublic.h"

// pdbx: 0x99EF, 512 bytes
struct MatchMakingKeyValuePair_t {
    // match: 0x013FC4F0
    MatchMakingKeyValuePair_t() { m_szKey[0] = m_szValue[0] = 0; }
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
    // match: 0x013FF350
    unsigned short GetConnectionPort() const { return m_usConnectionPort; }
    void SetConnectionPort(unsigned short);
    // match: 0x013FF390
    unsigned int GetIP() const { return m_unIP; }
    void SetIP(unsigned int);
    // match: 0x013FF440
    const char *GetConnectionAddressString() const { return ToString(m_unIP, m_usConnectionPort); }
    const char *GetQueryAddressString() const;
    bool operator<(const servernetadr_t &) const;
    void operator=(const servernetadr_t &);
private:
    const char *ToString(unsigned int unIP, unsigned short usPort) const;
    /* 0x0000 */ unsigned short m_usConnectionPort;
    /* 0x0002 */ unsigned short m_usQueryPort;
    /* 0x0004 */ unsigned int m_unIP;
};

// match: 0x013FF4A0
inline const char *servernetadr_t::ToString(unsigned int unIP, unsigned short usPort) const
{
    static char s[4][64];
    static int nBuf = 0;
    unsigned char *ipByte = (unsigned char *)&unIP;
    _snprintf(s[nBuf], sizeof(s[nBuf]), "%u.%u.%u.%u:%i", (int)ipByte[3], (int)ipByte[2], (int)ipByte[1], (int)ipByte[0], (int)usPort);
    const char *pchRet = s[nBuf];
    ++nBuf;
    nBuf %= ((sizeof(s) / sizeof(s[0])));
    return pchRet;
}

// pdbx: 0x9A10, 372 bytes
class gameserveritem_t {
public:
    gameserveritem_t();
    // match: 0x013FF3D0
    const char *GetName() const
    {
        if (m_szServerName[0] == '\0')
            return m_NetAdr.GetConnectionAddressString();
        else
            return m_szServerName;
    }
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
