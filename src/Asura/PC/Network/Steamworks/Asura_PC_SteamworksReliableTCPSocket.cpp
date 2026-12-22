#include "Network/Steamworks/Asura_PC_SteamworksReliableTCPSocket.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Network/Steamworks/Asura_PC_SteamworksClient.h"
#include "Network/Steamworks/Asura_PC_SteamworksServer.h"
#include "Network/Steamworks/Asura_PC_SteamworksDLC.h"
#include "Core/Asura_Encrypt.h"
#include "Core/Asura_Maths.h"
#include "Core/Memory/Asura_Mem.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_LogFile.h"

static const unsigned short ASURA_RSSTCP_MSG_FIRST = 100;
static const unsigned short ASURA_RSSTCP_MSG_SERVER_DETAILS = 101;
static const unsigned short ASURA_RSSTCP_MSG_CLIENT_DETAILS = 102;
static const unsigned short ASURA_RSSTCP_MSG_LAST = 103;

#define ASURA_RSSTCP_ENCRYPTION_KEY "J2Z4163G1W3B1PX4"

class Asura_RSSTCP_Msg_ServerDetails {
public:
    unsigned __int64 uSteamID;
    unsigned char ucAuthLevel;
};

class Asura_RSSTCP_Msg_ClientDetails {
public:
    static const unsigned int uCLIENT_NUM_APPIDS = 8;

    unsigned int uAppIDs[uCLIENT_NUM_APPIDS];
    unsigned char ucNumAppIDs;
    unsigned __int64 uSteamID;
    unsigned int uBlobSize;

    // match: 0x0141A860
    const char *GetBlobAddress() const { return static_cast<const char *>(static_cast<const void *>(this + 1)); }
    // match: 0x0141A2F0
    char *GetBlobAddress() { return static_cast<char *>(static_cast<void *>(this + 1)); }
};
































// match: 0x0141A330
static bool IsSteamTCPMessage(const unsigned int uMsgID)
{
    return (uMsgID > ASURA_RSSTCP_MSG_FIRST && uMsgID < ASURA_RSSTCP_MSG_LAST);
}



// match: 0x01419C50
Asura_ReliableSocket_Client_Steamworks_TCP::Asura_ReliableSocket_Client_Steamworks_TCP()
    : Asura_ReliableSocket_Client_TCP(MessageCallbackOverride, DisconnectCallbackOverride, 1, 6)
{
    m_bRegisteredWithServer = false;
}
// match: 0x01419D90
void Asura_ReliableSocket_Client_Steamworks_TCP::Update()
{
    Asura_ReliableSocket_Client_TCP::Update();
}
// match: 0x01419DE0
void Asura_ReliableSocket_Client_Steamworks_TCP::DisconnectCallbackOverride(Asura_ReliableConnectionID xConnectionID, ASURA_TCP_DISCONNECT_REASON eReason, void *pUserData)
{
    Asura_ReliableSocket_Client_Steamworks_TCP *pxThis = static_cast<Asura_ReliableSocket_Client_Steamworks_TCP *>(pUserData);
    if (pxThis->m_bRegisteredWithServer) {
        Asura_PC_SteamworksClient::TerminateServerConnection();
        pxThis->m_bRegisteredWithServer = false;
    }
    Asura_ReliableSocket_Client_TCP::DisconnectCallback(xConnectionID, eReason, pUserData);
}
// match: 0x01419E70
// stop: CRC: ucIgnore scope 13 vs 12 with lines exact and $LN exact; only a second pair of braces in the case would give it, no evidence for that
void Asura_ReliableSocket_Client_Steamworks_TCP::MessageCallbackOverride(Asura_ReliableConnectionID xConnectionID, unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody, void *pUserData)
{
    if (IsSteamTCPMessage(usMsgID)) {

        switch (usMsgID) {

        case ASURA_RSSTCP_MSG_SERVER_DETAILS:
            {
                __Asura_OutputToDebugger("[Steam TCP Socket Client] Got server details\n");



                Asura_ReliableSocket_Client_Steamworks_TCP *pxClientSocket = static_cast<Asura_ReliableSocket_Client_Steamworks_TCP *>(pUserData);

                Asura_NetAddress xServerAddress;
                Asura_NetPort xServerPort;

                if (pxClientSocket->GetConnectionAddress(xServerAddress, xServerPort)) {

                    const Asura_RSSTCP_Msg_ServerDetails *pxMsg = static_cast<const Asura_RSSTCP_Msg_ServerDetails *>(static_cast<const void *>(pcMsgBody));
                    xServerAddress.m_uSteamID = pxMsg->uSteamID;

                    ASURA_ASSERT(static_cast<ASURA_PC_STEAMWORKS_AUTH_LEVEL>( pxMsg->ucAuthLevel ) != ASURA_PC_STEAMWORKS_NO_AUTHENTICATE, "Unauthenticated servers are not supported");

                    pxClientSocket->m_bRegisteredWithServer = true;
                    Asura_PC_SteamworksClient::InitiateServerConnection(static_cast<ASURA_PC_STEAMWORKS_AUTH_LEVEL>(pxMsg->ucAuthLevel), xServerAddress, xServerPort.GetPort());


                    void *pBlob;
                    unsigned int uBlobSize;
                    if (Asura_PC_SteamworksClient::AcquireAuthBlob(pBlob, uBlobSize)) {


                        unsigned int uNewMsgSize = sizeof(Asura_RSSTCP_Msg_ClientDetails) + uBlobSize;
                        char *pcNewMsg = new char[uNewMsgSize];
                        Asura_RSSTCP_Msg_ClientDetails *pxMsg = static_cast<Asura_RSSTCP_Msg_ClientDetails *>(static_cast<void *>(pcNewMsg));


                        Asura_Mem::Set(pxMsg->uAppIDs, 0, sizeof(pxMsg->uAppIDs));
                        int iIndex = 0;

                        for (unsigned int uAppID = 0; uAppID < Asura_Maths::Min<unsigned int>(Asura_PC_SteamworksDLC::GetNumContentAppIDs(), Asura_RSSTCP_Msg_ClientDetails::uCLIENT_NUM_APPIDS); ++uAppID) {

                            if (Asura_PC_SteamworksDLC::UserOwnsContent(Asura_PC_SteamworksDLC::GetContentAppID(uAppID))) {


                                pxMsg->uAppIDs[iIndex] = Asura_PC_SteamworksDLC::GetContentAppID(uAppID);
                                ++iIndex;
                            }
                        }

                        pxMsg->ucNumAppIDs = static_cast<unsigned char>(iIndex);


                        Asura_Encrypt::TEA_SetKey(ASURA_RSSTCP_ENCRYPTION_KEY, 16);
                        Asura_Encrypt::TEA_Encrypt(pxMsg->uAppIDs, sizeof(pxMsg->uAppIDs), false);
                        Asura_Encrypt::TEA_ResetKey();


                        pxMsg->uSteamID = Asura_PC_SteamworksClient::GetSteamID_Int64();
                        pxMsg->uBlobSize = uBlobSize;
                        Asura_Mem::Copy(pxMsg->GetBlobAddress(), pBlob, uBlobSize);

                        __Asura_OutputToDebugger("[Steam TCP Socket Client] Sent client details\n");

                        pxClientSocket->SendMessageA(ASURA_RSSTCP_MSG_CLIENT_DETAILS, static_cast<unsigned short>(uNewMsgSize), pxMsg);

                        delete[] pcNewMsg;
                    }
                    else {


                        pxClientSocket->Disconnect(true, ASURA_RS_DISCONNECT_REJECTED);
                    }
                }
            }

            break;
        }
    } else {
        Asura_ReliableSocket_Client_TCP::MessageCallback(xConnectionID, usMsgID, usMsgBodySize, pcMsgBody, pUserData);
    }
}


                   
// match: 0x0141A390
Asura_ReliableSocket_Listener_Steamworks_TCP::Asura_ReliableSocket_Listener_Steamworks_TCP()
    : Asura_ReliableSocket_Listener_TCP(MessageCallbackOverride, InitialDataCallbackOverride, ConnectCallback, DisconnectCallbackOverride, 1, 6)
{
    m_bAuthenticate = false;
}
// match: 0x0141A4E0
// stop: CRC: ucIgnore scope 10 vs 9 with $LN exact; only a second pair of braces in the case would give it, no evidence for that
void Asura_ReliableSocket_Listener_Steamworks_TCP::MessageCallbackOverride(Asura_ReliableConnectionID xConnectionID, unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody, void *pUserData)
{


    if (IsSteamTCPMessage(usMsgID)) {

        switch (usMsgID) {



        case ASURA_RSSTCP_MSG_CLIENT_DETAILS:
            {
                __Asura_OutputToDebugger("[Steam TCP Socket Listener] Got client details\n");

                const Asura_RSSTCP_Msg_ClientDetails *pxMsgData = static_cast<const Asura_RSSTCP_Msg_ClientDetails *>(static_cast<const void *>(pcMsgBody));


                Asura_PC_SteamworksServer::RegisterCallback_ClientAccept(SteamAuthCallback_Accept, pUserData);
                Asura_PC_SteamworksServer::RegisterCallback_ClientReject(SteamAuthCallback_Reject, pUserData);

                Asura_ReliableSocket_Listener_Steamworks_TCP *pxThis = static_cast<Asura_ReliableSocket_Listener_Steamworks_TCP *>(pUserData);

                Asura_TCPSocket_Connection *pxConnection = pxThis->m_xTCPSocket.GetConnection(xConnectionID);
                ASURA_ASSERT(pxConnection, "Failed to find connection");

                if (pxConnection != NULL) {


                    pxConnection->SetRemoteSteamID(CSteamID(pxMsgData->uSteamID));



                    char szBuffer[32];
                    Asura_Mem::Copy(szBuffer, pxMsgData->uAppIDs, sizeof(szBuffer));

                    Asura_Encrypt::TEA_SetKey(ASURA_RSSTCP_ENCRYPTION_KEY, 16);
                    Asura_Encrypt::TEA_Decrypt(szBuffer, sizeof(szBuffer));
                    Asura_Encrypt::TEA_ResetKey();

                    unsigned int *puAppIDs = static_cast<unsigned int *>(static_cast<void *>(szBuffer));

                    Asura_PC_SteamworksServer::HandleUserConnection(
                        CSteamID(pxMsgData->uSteamID),
                        pxConnection->GetRemoteAddress(),
                        pxConnection->GetRemotePort(),
                        pxMsgData->GetBlobAddress(),
                        pxMsgData->uBlobSize,
                        puAppIDs,
                        pxMsgData->ucNumAppIDs);
                }
            }

            break;
        }
    } else {


        Asura_ReliableSocket_Listener_TCP::MessageCallback(xConnectionID, usMsgID, usMsgBodySize, pcMsgBody, pUserData);
    }
}
// match: 0x0141A8A0
void Asura_ReliableSocket_Listener_Steamworks_TCP::DisconnectCallbackOverride(Asura_ReliableConnectionID xConnectionID, ASURA_TCP_DISCONNECT_REASON eReason, void *pUserData)
{
    Asura_ReliableSocket_Listener_Steamworks_TCP *pxListener = static_cast<Asura_ReliableSocket_Listener_Steamworks_TCP *>(pUserData);
    if (pxListener != NULL) {
        Asura_TCPSocket_Connection *pxConnection = pxListener->m_xTCPSocket.GetConnection(xConnectionID);



        ASURA_ASSERT(pxConnection, "Failed to find connection");
        if (pxConnection != NULL) {
            if (pxConnection->GetRemoteSteamID().IsValid()) {
                Asura_PC_SteamworksServer::HandleUserDisconnection(pxConnection->GetRemoteSteamID());
            }
        }
    }
    Asura_ReliableSocket_Listener_TCP::DisconnectCallback(xConnectionID, eReason, pUserData);
}





// match: 0x0141A9D0
void Asura_ReliableSocket_Listener_Steamworks_TCP::SteamAuthCallback_Accept(const CSteamID xSteamID, void *pUserData)
{
    __Asura_OutputToDebugger("[Steam TCP Socket Listener] Accepted client\n");
}
// match: 0x0141AA20
void Asura_ReliableSocket_Listener_Steamworks_TCP::SteamAuthCallback_Reject(const CSteamID xSteamID, const unsigned int uReason, void *pUserData)
{
    if (pUserData == NULL) {
        return;
    }
    __Asura_OutputToDebugger("[Steam TCP Socket Listener] Rejected client (%u)\n", uReason);
    Asura_ReliableSocket_Listener_Steamworks_TCP *pxListener = static_cast<Asura_ReliableSocket_Listener_Steamworks_TCP *>(pUserData);
    if (pxListener != NULL) {
        Asura_TCPSocket_Connection *pxConnection = pxListener->m_xTCPSocket.GetConnection(xSteamID);
        if (pxConnection != NULL) {
            pxListener->Disconnect(pxConnection->GetID(), static_cast<ASURA_RELIABLE_SOCKET_DISCONNECT_REASON>(uReason));
        }
    }
}



// match: 0x0141AAF0
void Asura_ReliableSocket_Listener_Steamworks_TCP::InitialDataCallbackOverride(Asura_ReliableConnectionID xConnectionID, void *pUserData)
{
    Asura_ReliableSocket_Listener_Steamworks_TCP *pxSocket = static_cast<Asura_ReliableSocket_Listener_Steamworks_TCP *>(pUserData);
    if (pxSocket->m_bAuthenticate) {
        Asura_RSSTCP_Msg_ServerDetails xMsg;
        xMsg.uSteamID = Asura_PC_SteamworksServer::GetSteamID_uint64();
        xMsg.ucAuthLevel = static_cast<unsigned char>(Asura_PC_SteamworksServer::GetAuthLevel());
        pxSocket->SendMessageA(xConnectionID, ASURA_RSSTCP_MSG_SERVER_DETAILS, sizeof(xMsg), &xMsg);
        __Asura_OutputToDebugger("[Steam TCP Socket Listener] Sent server details to client\n");
    }
    Asura_ReliableSocket_Listener_TCP::InitialDataCallback(xConnectionID, pUserData);
}
