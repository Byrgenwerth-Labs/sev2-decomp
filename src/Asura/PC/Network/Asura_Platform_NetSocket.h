#pragma once
#include <winsock2.h>
class CSteamID;

// pdbx: 0x9A2F, 16 bytes
struct Asura_NetAddress {
    operator unsigned int() const;
    void operator=(const unsigned int &uOther);
    bool operator==(const Asura_NetAddress &m_xOther) const;
    bool operator<(const Asura_NetAddress &m_xOther) const;
    const CSteamID &GetAsCSteamID() const;
    void SetFromCSteamID(const CSteamID &xOther);
    /* 0x0000 */ unsigned int m_uAddress;
    /* 0x0008 */ unsigned __int64 m_uSteamID;
};

















// match: 0x010857E0
inline Asura_NetAddress::operator unsigned int() const { return m_uAddress; }
