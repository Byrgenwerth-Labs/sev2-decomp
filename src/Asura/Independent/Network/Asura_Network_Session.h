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
    Asura_Network_Session();
private:
    Asura_Network_Session(const Asura_Network_Session &);
public:
    ~Asura_Network_Session();
private:
    Asura_Network_Session &operator=(const Asura_Network_Session &);
public:
    bool IsValid() const;
    Asura_NetAddress GetAddress() const;
    unsigned short GetPort() const;
    unsigned short GetQosPort() const;
    unsigned int GetCurrentNumberOfPlayers() const;
    unsigned int GetMaxNumberOfPlayers() const;
    const wchar_t *GetSessionName() const;
    unsigned int GetPing() const;
    unsigned int GetServerSessionID() const;
    const void *GetPlatformSessionData() const;
    unsigned int GetPlatformSessionDataSize() const;
    const void *GetProjectSessionData() const;
    unsigned int GetProjectSessionDataSize() const;
    const void *GetLobbyData() const;
    unsigned int GetLobbyDataSize() const;
    void Reset();
    void Set(const Asura_Network_SessionInfo &xInfo);
    void PrepareConnection() const;
    void Platform_PrepareConnection() const;
private:
    static void CopyData(char *&pMemberData, unsigned int &uMemberDataSize, const void *const pNewData, unsigned int uNewDataSize);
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
    static bool IsInitialised();
    static void ForceRefresh();
    static unsigned int GetNumberOfSessions();
    static const Asura_Network_Session *GetSession(unsigned int uSessionIndex);
    static void SetNumberOfSessions(unsigned int uNumSessions);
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
