#include "Network/Asura_LanGameFinder.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_NetSocket.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Online/Asura_Lobby.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Logfile.h"

// data: 0x01BAED34
unsigned int Asura_LanGameFinder::s_uServerSessionID = 0;

static const int iNUM_PORTS_TO_SCAN = 8;









































































// match: 0x010368D0
bool Asura_LanGameFinder::SendEnumHostsBroadcast()
{
    bool iResult = false;

    unsigned short ausPorts[iNUM_PORTS_TO_SCAN];
    {
        int iPort = 0;
        ausPorts[iPort++] = Asura_NetworkUtilities::GetNetSocketDefaultPort();
        if (Asura_NetworkUtilities::GetNetSocketDefaultPort() != 3658) {
            ausPorts[iPort++] = 3658;
        }







        ASURA_ASSERT(iPort < iNUM_PORTS_TO_SCAN, "array overwrite!");

        unsigned short usDynamicPort = 27015;
        for (; iPort < iNUM_PORTS_TO_SCAN; ++iPort) {
            ausPorts[iPort] = usDynamicPort++;
        }
    }

    for (int i = 0; i < iNUM_PORTS_TO_SCAN; ++i) {
        Asura_NetAddress xBroadcastAddr;
        xBroadcastAddr = 0xFFFFFFFF;
        const unsigned short usPort = ausPorts[i];

        Asura_Network_LANBroadcastServerRequest xBroadcastMsg;
        xBroadcastMsg.m_usNBOSequenceNumber = 0;
        xBroadcastMsg.m_usNBOGameVersion = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
        xBroadcastMsg.m_usNBOMagicID = 0xF000;
        xBroadcastMsg.m_ucIsLobbySystemInitialised = Asura_Lobby_System::IsInitialised() ? 1 : 0;
        xBroadcastMsg.m_uNBOServerSessionID = s_uServerSessionID;
        xBroadcastMsg.m_uNBOApplicationGuid = Asura_NetTransport_System::Project_GetApplicationGuid();
        xBroadcastMsg.m_usNBOChecksum = Asura_NetTransport_System::ComputeChecksum(&xBroadcastMsg.m_usNBOMagicID, sizeof(xBroadcastMsg) - 4);
















        ASURA_ASSERT(Asura_NetTransport_System::s_pxSocket, "No socket");
        if (Asura_NetTransport_System::s_pxSocket) {
            iResult |= Asura_NetTransport_System::s_pxSocket->Send(xBroadcastAddr, usPort, reinterpret_cast<const char *>(&xBroadcastMsg), sizeof(xBroadcastMsg), true); // RULE-EXCEPTION: R4, network packet struct serialized to byte buffer

            ASURA_ASSERT(iResult, "failed to send broadcast message");
            Asura_NetTransport_System::AddDirectSendBytes(sizeof(xBroadcastMsg));
        }
    }

    Asura_NetTransport_System::s_fLastSessionRequestBroadcastTime = Asura_Timers::GetLocalUnscaledTime();
    return iResult;
}
// match: 0x01036D40
void Asura_LanGameFinder::ProcessEnumHostsRequest(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, unsigned int uDataLength)
{
    const Asura_Network_LANBroadcastServerRequest *pxBroadcastRequestMsg = static_cast<const Asura_Network_LANBroadcastServerRequest *>(static_cast<const void *>(pcData));
    const unsigned int uApplicationGuid = pxBroadcastRequestMsg->m_uNBOApplicationGuid;
    if (uApplicationGuid != Asura_NetTransport_System::Project_GetApplicationGuid()) {
        return;
    }

    const unsigned short usGameVersion = pxBroadcastRequestMsg->m_usNBOGameVersion;
    if (usGameVersion != Asura_NetTransport_System::Project_GetVersionID()) {
        return;
    }

    if (uDataLength != sizeof(Asura_Network_LANBroadcastServerRequest)) {






        ASURA_ASSERT(false, "bad data length in enum hosts");
        return;
    }

    if (pxBroadcastRequestMsg->m_ucIsLobbySystemInitialised != static_cast<unsigned char>(Asura_Lobby_System::IsInitialised())) {
        return;
    }

    if (pxBroadcastRequestMsg->m_ucIsLobbySystemInitialised && Asura_Lobby_System::GetState() == ASURA_LOBBY_STATE_TERMINATING) {
        return;
    }



    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby && pxLobby->GetGameState() != ASURA_LOBBY_GAMESTATE_INVALID) {
        const bool bAllowJoinInProgress = Asura_Lobby_System::GetAllowJoinInProgress() && !Asura_Lobby_System::IsUsingRankedLobbies();
        if (!bAllowJoinInProgress) {
            unsigned int uServerSessionID = pxBroadcastRequestMsg->m_uNBOServerSessionID;
            if (uServerSessionID != Asura_NetTransport_System::GetServerSessionID()) {
                return;
            }
        }
    }

    const unsigned short usChecksum = pxBroadcastRequestMsg->m_usNBOChecksum;
    if (usChecksum != Asura_NetTransport_System::ComputeChecksum(&pxBroadcastRequestMsg->m_usNBOMagicID, uDataLength - 4)) {











        ASURA_ASSERT(false, "bad checksum in enum hosts");
        return;
    }

    __Asura_OutputToDebugger("Received enum hosts request from %s with %i bytes of data.\n", Asura_NetTransport_System::GetStringFromAddress(xAddress, usPort), uDataLength);
    SendEnumHostsResponse(xAddress, usPort);
}

// match: 0x010371E0
void Asura_LanGameFinder::SendEnumHostsResponse(Asura_NetAddress xAddress, unsigned short usPort)
{
    Asura_NetTransport_System::Project_RefreshSessionData();

    unsigned int uSizeOfReplyData = sizeof(Asura_Network_LANBroadcastServerReplyHeader) + Asura_NetTransport_System::s_uSessionDataSize;

    char *const pcReplyData = new char[uSizeOfReplyData];
    Asura_Network_LANBroadcastServerReplyHeader *pxHeader = static_cast<Asura_Network_LANBroadcastServerReplyHeader *>(static_cast<void *>(pcReplyData));

    pxHeader->m_usNBOSequenceNumber = 0;
    pxHeader->m_usNBOMagicID = 0xF001;
    pxHeader->m_usNBOGameVersion = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
    pxHeader->m_uNBOApplicationGuid = Asura_NetTransport_System::Project_GetApplicationGuid();
    pxHeader->m_uNBOServerSessionID = Asura_NetTransport_System::s_uServerSessionID;
    pxHeader->m_usNBODataSize = static_cast<unsigned short>(Asura_NetTransport_System::s_uSessionDataSize);
    pxHeader->m_usNBOQosPort = 0;
    pxHeader->m_ucIsLobbySystemInitialised = Asura_Lobby_System::IsInitialised() ? 1 : 0;
    pxHeader->m_usNBOLobbyPort = Asura_Lobby_System::GetBoundTCPPort();

    if (Asura_Lobby_System::IsInitialised() && Asura_Lobby_System::GetLobby()) {
        const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
        pxHeader->m_xLobbyAttributes = pxLobby->GetAttributes();
        pxHeader->m_xLobbyAttributes.Project_ChangeByteOrder();
        pxHeader->m_ucNumPlayers = static_cast<unsigned char>(pxLobby->GetNumPlayers());
        pxHeader->m_ucMaxPlayers = static_cast<unsigned char>(pxLobby->GetMaxPlayers());
    } else {
        pxHeader->m_ucNumPlayers = static_cast<unsigned char>(Asura_Network::GetNumberOfPlayers());
        pxHeader->m_ucMaxPlayers = static_cast<unsigned char>(Asura_Network::GetMaxNumberOfPlayers());
    }

    Asura_PrintfToBfr(pxHeader->m_wszNBOSessionName, L"%s", 32, true, Asura_Network::GetServerName());
    for (unsigned int u = 0; u < 31; ++u) { // RULE-EXCEPTION: R17, empty loop for little-endian byte order no-op
    }

    Asura_Mem::Copy(pxHeader->m_acRequestingAddress, &xAddress, sizeof(pxHeader->m_acRequestingAddress));
    pxHeader->m_usRequestingPort = usPort;

    unsigned char *pucSessionData = static_cast<unsigned char *>(static_cast<void *>(pxHeader + 1));
    memcpy(pucSessionData, Asura_NetTransport_System::s_pucSessionData, Asura_NetTransport_System::s_uSessionDataSize);

    pxHeader->m_usNBOChecksum = Asura_NetTransport_System::ComputeChecksum(&pxHeader->m_usNBOMagicID, uSizeOfReplyData - 4);

    const bool bResult = Asura_NetTransport_System::s_pxSocket->Send(xAddress, usPort, pcReplyData, uSizeOfReplyData, true);

























    ASURA_ASSERT(bResult, "failed to send broadcast message");
    Asura_NetTransport_System::AddDirectSendBytes(uSizeOfReplyData);

    delete[] pcReplyData;
}
// match: 0x010376B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_LanGameFinder::ProcessEnumHostsResponse(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, int iDataSize)
{
    const Asura_Network_LANBroadcastServerReplyHeader *pxHeader = static_cast<const Asura_Network_LANBroadcastServerReplyHeader *>(static_cast<const void *>(pcData));
    const unsigned char *pucSessionData = static_cast<const unsigned char *>(static_cast<const void *>(pxHeader + 1));

    const unsigned int uApplicationGuid = pxHeader->m_uNBOApplicationGuid;
    const unsigned short usGameVersion = pxHeader->m_usNBOGameVersion;
    if (uApplicationGuid != Asura_NetTransport_System::Project_GetApplicationGuid())
        return;

    if (usGameVersion != Asura_NetTransport_System::Project_GetVersionID())
        return;


    const unsigned short usDataSize = pxHeader->m_usNBODataSize;
    if (iDataSize != static_cast<int>(sizeof(Asura_Network_LANBroadcastServerReplyHeader) + usDataSize)) {
        ASURA_ASSERT(false, "wrong data length in enum hosts response");
        return;
    }

    const unsigned short usChecksum = pxHeader->m_usNBOChecksum;
    if (usChecksum != Asura_NetTransport_System::ComputeChecksum(&pxHeader->m_usNBOMagicID, iDataSize - 4)) {



        ASURA_ASSERT(false, "bad checksum in enum hosts response");
        return;
    }

    Asura_NetAddress xOriginalAddress;
    Asura_Mem::Copy(&xOriginalAddress, pxHeader->m_acRequestingAddress, sizeof(Asura_NetAddress));
    if (xOriginalAddress == xAddress && pxHeader->m_usRequestingPort == usPort) {
        __Asura_OutputToDebugger("Ignoring enum hosts response from %s since it seems to be from ourselves.\n", Asura_NetTransport_System::GetStringFromAddress(xAddress, usPort));
        return;
    }

    if (pxHeader->m_ucIsLobbySystemInitialised != static_cast<unsigned char>(Asura_Lobby_System::IsInitialised())) {
        return;
    }

    if (!Asura_NetTransport_System::s_ppxSessionsStorage) {
        return;
    }

    const unsigned int uPing = Asura_Maths::FloatToInt((Asura_Timers::GetLocalUnscaledTime() - Asura_NetTransport_System::s_fLastSessionRequestBroadcastTime) * 1000.0f);
    const void *const pPlatformData = NULL;
    const unsigned int uPlatformDataSize = 0;
    const void *pLobbyData = NULL;
    unsigned int uLobbyDataSize = 0;
    Asura_Lobby_Attributes xLobbyAttributes;
    if (Asura_Lobby_System::IsInitialised()) {
        xLobbyAttributes = pxHeader->m_xLobbyAttributes;
        xLobbyAttributes.Project_ChangeByteOrder();
        pLobbyData = &xLobbyAttributes;
        uLobbyDataSize = sizeof(xLobbyAttributes);
        if (Asura_Lobby_System::GetState() != ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION) {
            usPort = pxHeader->m_usNBOLobbyPort;
        }
    }

    wchar_t wszSessionName[32];
    Asura_Mem::Copy(wszSessionName, pxHeader->m_wszNBOSessionName, sizeof(wszSessionName));
    for (unsigned int u = 0; u < 31; ++u) { // RULE-EXCEPTION: R17, empty loop for little-endian byte order no-op
    }

    const unsigned short usQosPort = pxHeader->m_usNBOQosPort;
    const unsigned int uServerSessionID = pxHeader->m_uNBOServerSessionID;

















    Asura_Network_SessionInfo *pxNewSession = new Asura_Network_SessionInfo(
        xAddress, usPort, uPing, uServerSessionID,
        pLobbyData, uLobbyDataSize,
        pPlatformData, uPlatformDataSize,
        pucSessionData, usDataSize,
        wszSessionName, pxHeader->m_ucNumPlayers, pxHeader->m_ucMaxPlayers);
    pxNewSession->SetHostQosPort(usQosPort);

    for (unsigned int u = 0; u < Asura_NetTransport_System::s_uNumberOfActiveSessions; ++u) {
        if (Asura_NetTransport_System::s_ppxSessionsStorage[u]->Platform_IsSameHost(pxNewSession)) {
            delete Asura_NetTransport_System::s_ppxSessionsStorage[u];
            Asura_NetTransport_System::s_ppxSessionsStorage[u] = pxNewSession;
            return;
        }
    }

    if (Asura_NetTransport_System::s_uNumberOfActiveSessions < 16) {
        Asura_NetTransport_System::s_ppxSessionsStorage[Asura_NetTransport_System::s_uNumberOfActiveSessions++] = pxNewSession;
    } else {
        delete pxNewSession;
    }
}
