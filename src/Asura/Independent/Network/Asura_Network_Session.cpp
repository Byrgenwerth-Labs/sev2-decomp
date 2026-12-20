#include "Network/Asura_Network_Session.h"
#include "Network/Asura_NetTransport_System.h"

static const unsigned int uASURA_NETWORK_MAX_NUMBER_OF_SESSIONS = 16;

// data: 0x01BCE764
Asura_Network_Session *Asura_Network_Session_System::s_pxSessions = NULL;
// data: 0x01BCE768
unsigned int Asura_Network_Session_System::s_uNumberOfSessions = 0;
// data: 0x01A2F4A8
bool Asura_Network_Session_System::s_bLan = true;























// match: 0x0107D900
void Asura_Network_Session_System::Initialise(bool bLan)
{
    ASURA_ASSERT(!s_pxSessions, "already initialised: memory leak");
    s_pxSessions = new Asura_Network_Session[uASURA_NETWORK_MAX_NUMBER_OF_SESSIONS];
    s_uNumberOfSessions = 0;
    s_bLan = bLan;
    if (bLan) {
        Platform_Initialise();
    }
}



// match: 0x0107DCB0
void Asura_Network_Session_System::Update()
{
    ASURA_ASSERT(s_pxSessions, "not initialised");
    if (s_bLan) {
        Platform_Update();
    }
}



// match: 0x0107DD70
void Asura_Network_Session_System::Shutdown()
{
    if (s_bLan) {
        Platform_Shutdown();
    }
    delete[] s_pxSessions;
    s_pxSessions = NULL;
    s_uNumberOfSessions = 0;
}


// match: 0x0107DE30
void Asura_Network_Session_System::ForceRefresh()
{
}


// match: 0x0107DE60
const Asura_Network_Session *Asura_Network_Session_System::GetSession(unsigned int uSessionIndex)
{
    ASURA_ASSERT(s_pxSessions, "session system not initialised");
    ASURA_ASSERT(uSessionIndex < uASURA_NETWORK_MAX_NUMBER_OF_SESSIONS, "invalid session ID");
    ASURA_ASSERT(s_pxSessions[uSessionIndex].IsValid(), "invalid session requested");
    return &s_pxSessions[uSessionIndex];
}

// match: 0x0107E020
void Asura_Network_Session_System::SetSession(unsigned int uSessionIndex, const Asura_Network_SessionInfo &xInfo)
{
    ASURA_ASSERT(s_pxSessions, "session system not initialised");
    ASURA_ASSERT(uSessionIndex < uASURA_NETWORK_MAX_NUMBER_OF_SESSIONS, "invalid session ID");
    s_pxSessions[uSessionIndex].Set(xInfo);
}

// match: 0x0107E140
void Asura_Network_Session_System::ClearSession(unsigned int uSessionIndex)
{
    ASURA_ASSERT(s_pxSessions, "session system not initialised");
    ASURA_ASSERT(uSessionIndex < uASURA_NETWORK_MAX_NUMBER_OF_SESSIONS, "invalid session ID");
    s_pxSessions[uSessionIndex].Reset();
}


// match: 0x0107E290
void Asura_Network_Session::PrepareConnection() const
{
    Platform_PrepareConnection();
}

// match: 0x0107E2E0
void Asura_Network_Session::Set(const Asura_Network_SessionInfo &xInfo)
{
    m_xServerAddress = xInfo.GetHostAddr();
    m_usServerPort = xInfo.GetHostPort();
    m_usServerQosPort = xInfo.GetHostQosPort();
    m_uCurrentNumberOfPlayers = xInfo.GetNumPlayers();
    m_uMaxNumberOfPlayers = xInfo.GetMaxPlayers();
    m_uRoundTripLatency = xInfo.GetPing();
    m_uServerSessionID = xInfo.GetServerSessionID();
    m_bValid = true;
    Asura_PrintfToBfr(m_wszSessionName, L"%ls", 31, true, xInfo.GetSessionName());
    m_wszSessionName[31] = L'\0';
    CopyData(m_pPlatformSessionData, m_uPlatformSessionDataSize, xInfo.GetPlatformData(), xInfo.GetPlatformDataSize());
    CopyData(m_pProjectSessionData, m_uProjectSessionDataSize, xInfo.GetSessionData(), xInfo.GetSessionDataSize());
    CopyData(m_pLobbyData, m_uLobbyDataSize, xInfo.GetLobbyData(), xInfo.GetLobbyDataSize());
}
