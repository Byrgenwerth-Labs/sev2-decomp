#pragma once

#include "Network/Asura_Platform_NetSocket.h"

class Asura_Network_SessionInfo;

// guess: Asura_Network_Result: read by 189 modules; narrowest common header (189 readers)
// pdbx: 0x9B27, 4 bytes
enum Asura_Network_Result {
    ASURA_NETWORK_SUCCESS = 0,
    ASURA_NETWORK_OUTOFMEMORY = 1,
    ASURA_NETWORK_REJECTED = 2,
    ASURA_NETWORK_NETWORKERROR = 3,
    ASURA_NETWORK_ADDRESSERROR = 4,
    ASURA_NETWORK_DUPLICATEADDRESS = 5,
    ASURA_NETWORK_TIMEDOUT = 6,
    ASURA_NETWORK_NEGOTIATIONERROR = 7,
};

// pdbx: 0x9A4E, 128 bytes
class Asura_Network_Session {
public:
    // match: 0x0107DA60
    Asura_Network_Session()
    {
        m_uCurrentNumberOfPlayers = 0;
        m_uMaxNumberOfPlayers = 0;
        m_wszSessionName[0] = L'\0';
        m_uRoundTripLatency = 999;
        m_uServerSessionID = 0;
        m_bValid = false;
        m_pPlatformSessionData = NULL;
        m_uPlatformSessionDataSize = 0;
        m_pProjectSessionData = NULL;
        m_uProjectSessionDataSize = 0;
        m_pLobbyData = NULL;
        m_uLobbyDataSize = 0;
        m_usServerQosPort = 0;
    }
private:
    Asura_Network_Session(const Asura_Network_Session &);
public:
    // match: 0x0107DC00
    ~Asura_Network_Session()
    {
        delete[] m_pPlatformSessionData;
        delete[] m_pProjectSessionData;
        delete[] m_pLobbyData;
    }
private:
    Asura_Network_Session &operator=(const Asura_Network_Session &);
public:
    // match: 0x0107DFE0
    bool IsValid() const { return m_bValid; }
    // match: 0x010C6C90
    Asura_NetAddress GetAddress() const { return m_xServerAddress; }
    // match: 0x010C6CF0
    unsigned short GetPort() const { return m_usServerPort; }
    // match: 0x010C6D30
    unsigned short GetQosPort() const { return m_usServerQosPort; }
    // match: 0x010C6D70
    unsigned int GetCurrentNumberOfPlayers() const { return m_uCurrentNumberOfPlayers; }
    // match: 0x010C6DB0
    unsigned int GetMaxNumberOfPlayers() const { return m_uMaxNumberOfPlayers; }
    // match: 0x010C6DF0
    const wchar_t *GetSessionName() const { return m_wszSessionName; }
    // match: 0x010C6E30
    unsigned int GetPing() const { return m_uRoundTripLatency; }
    // match: 0x010C7350
    unsigned int GetServerSessionID() const { return m_uServerSessionID; }
    const void *GetPlatformSessionData() const;
    unsigned int GetPlatformSessionDataSize() const;
    // match: 0x0164F430
    const void *GetProjectSessionData() const { return m_pProjectSessionData; }
    // match: 0x0164F470
    unsigned int GetProjectSessionDataSize() const { return m_uProjectSessionDataSize; }
    // match: 0x010C6E70
    const void *GetLobbyData() const { return m_pLobbyData; }
    // match: 0x010C6EB0
    unsigned int GetLobbyDataSize() const { return m_uLobbyDataSize; }
    // match: 0x0107E250
    void Reset() { m_bValid = false; }
    void Set(const Asura_Network_SessionInfo &xInfo);
    void PrepareConnection() const;
    void Platform_PrepareConnection() const;
private:


























    // match: 0x0107E4A0
    static void CopyData(char *&pMemberData, unsigned int &uMemberDataSize, const void *const pNewData, unsigned int uNewDataSize)
    {
        if (pMemberData != NULL && uMemberDataSize != uNewDataSize) {
            delete[] pMemberData;
            pMemberData = NULL;
        }
        if (pMemberData == NULL && uNewDataSize != 0) {
            pMemberData = new char[uNewDataSize];
        }
        if (uNewDataSize != 0) {
            Asura_Mem::Copy(pMemberData, pNewData, uNewDataSize);
        }
        uMemberDataSize = uNewDataSize;
    }
    /* 0x0000 */ Asura_NetAddress m_xServerAddress;
    /* 0x0010 */ unsigned short m_usServerPort;
    /* 0x0012 */ unsigned short m_usServerQosPort;
    /* 0x0014 */ unsigned int m_uCurrentNumberOfPlayers;
    /* 0x0018 */ unsigned int m_uMaxNumberOfPlayers;
    /* 0x001C */ wchar_t m_wszSessionName[32];
    /* 0x005C */ unsigned int m_uRoundTripLatency;
    /* 0x0060 */ unsigned int m_uServerSessionID;
    /* 0x0064 */ bool m_bValid;
    /* 0x0068 */ char *m_pPlatformSessionData;
    /* 0x006C */ unsigned int m_uPlatformSessionDataSize;
    /* 0x0070 */ char *m_pProjectSessionData;
    /* 0x0074 */ unsigned int m_uProjectSessionDataSize;
    /* 0x0078 */ char *m_pLobbyData;
    /* 0x007C */ unsigned int m_uLobbyDataSize;
};

// pdbx: 0x9A77, 1 bytes
class Asura_Network_Session_System {
public:
    static void Initialise(bool bLan);
    static void Update();
    static void Shutdown();
    // match: 0x0106D750
    static bool IsInitialised() { return s_pxSessions != NULL; }
    static void ForceRefresh();
    // match: 0x010C6EF0
    static unsigned int GetNumberOfSessions() { return s_uNumberOfSessions; }
    static const Asura_Network_Session *GetSession(unsigned int uSessionIndex);
    // match: 0x0106D790
    static void SetNumberOfSessions(unsigned int uNumSessions) { s_uNumberOfSessions = uNumSessions; }
    static void SetSession(unsigned int uSessionIndex, const Asura_Network_SessionInfo &xInfo);
    static void ClearSession(unsigned int uSessionIndex);
private:
    static void Platform_Initialise();
    static void Platform_Update();
    static void Platform_Shutdown();
    static Asura_Network_Session *s_pxSessions;
    static unsigned int s_uNumberOfSessions;
    static bool s_bLan;
};
