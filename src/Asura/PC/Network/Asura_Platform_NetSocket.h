#pragma once

class CSteamID;

// pdbx: 0x9A2F, 16 bytes
struct Asura_NetAddress {
    void operator=(const unsigned int &uOther);
    // match: 0x010857E0
    operator unsigned int() const { return m_uAddress; }
    bool operator==(const Asura_NetAddress &m_xOther) const;
    bool operator<(const Asura_NetAddress &m_xOther) const;
    const CSteamID &GetAsCSteamID() const;
    void SetFromCSteamID(const CSteamID &xOther);
    /* 0x0000 */ unsigned int m_uAddress;
    /* 0x0008 */ unsigned __int64 m_uSteamID;
};
