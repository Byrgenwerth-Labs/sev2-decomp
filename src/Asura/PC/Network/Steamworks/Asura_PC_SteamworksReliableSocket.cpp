#include "Network/Steamworks/Asura_PC_SteamworksReliableSocket.h"
#include "Network/Steamworks/Asura_PC_SteamworksMessages.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Network/Steamworks/Asura_PC_SteamworksClient.h"
#include "Network/Steamworks/Asura_PC_SteamworksServer.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Logfile.h"

static const unsigned int uASURA_PC_RELIABLESOCKET_STEAMWORKS_MAX_MESSAGE_SIZE = 3072;
static const unsigned int uASURA_PC_STEAMWORKS_MAX_RELIABLE_CONNECTIONS = 2;

// data: 0x019C026C
static const float fASURA_PC_SRS_INTERNAL_CONNECT_TIMEOUT = 20.0f;
// data: 0x019C0270
static const float fASURA_PC_SRS_INTERNAL_DISCONNECT_TIMEOUT = 5.0f;
// data: 0x019C0274
static const float fASURA_PC_SRS_KEEPALIVE_TIME = 30.0f;

// data: 0x01E618C0
Asura_SteamReliableSocket_Listener *Asura_SteamReliableSocket_Listener::s_pxInstances[2] = { NULL, NULL };
// data: 0x01E618C8
unsigned int Asura_SteamReliableSocket_Listener::s_uNumInstances = 0;
// data: 0x01E618CC
Asura_SteamReliableSocket_Client *Asura_SteamReliableSocket_Client::s_pxInstances[2] = { NULL, NULL };
// data: 0x01E618D4
unsigned int Asura_SteamReliableSocket_Client::s_uNumInstances = 0;





























class Asura_SteamP2PReliableSocketMsg {
public:
    // match: 0x01413C60
    bool Set(unsigned short usType, unsigned short usMsgId, unsigned short usMsgSize, const void *pData)
    {
        ASURA_ASSERT(usMsgSize <= uASURA_PC_RELIABLESOCKET_STEAMWORKS_MAX_MESSAGE_SIZE, "message too big");
        if (usMsgSize <= uASURA_PC_RELIABLESOCKET_STEAMWORKS_MAX_MESSAGE_SIZE) {
            m_usType = usType;
            m_usMsgId = usMsgId;
            m_usMsgSize = usMsgSize;
            m_usChecksum = static_cast<unsigned short>(Asura_NetTransport_System::ComputeChecksum(pData, usMsgSize));
            Asura_Mem::Copy(&m_acData, pData, usMsgSize);
            return true;
        }
        return false;
    }
    // match: 0x01414760
    unsigned short GetType() const { return m_usType; }
    // match: 0x014147A0
    unsigned short GetMsgId() const { return m_usMsgId; }
    // match: 0x014147E0
    unsigned short GetDataSize() const { return m_usMsgSize; }
    // match: 0x01414820
    const char *GetDataPtr() const { return m_acData; }
    // match: 0x01413D80
    unsigned short GetSize() const { return GetHeaderSize() + m_usMsgSize; }
    bool CheckIntegrity() const;
    // match: 0x01413A50
    static unsigned short GetHeaderSize() { return 8; }
private:
    unsigned short m_usType;
    unsigned short m_usMsgId;
    unsigned short m_usMsgSize;
    unsigned short m_usChecksum;
    char m_acData[3072];
};
// data: 0x01E61908
Asura_ReliableConnectionID Asura_SteamReliableSocket_Connection::s_uNextConnectionID; // dynamic initializer 0x018DAAA0







// match: 0x01412B60
// Asura_SteamReliableSocket_Client::Asura_SteamReliableSocket_Client
Asura_SteamReliableSocket_Client::Asura_SteamReliableSocket_Client()













{
    m_pcBuffer = new char[0x40000];
    m_pcBufferPos = m_pcBuffer;
    m_uNumPackets = 0u;


    ASURA_ASSERT(s_uNumInstances < uASURA_PC_STEAMWORKS_MAX_RELIABLE_CONNECTIONS, "too many steam reliable socket instances");
    if (Asura_SteamReliableSocket_Client::s_uNumInstances < 2u) {

        Asura_SteamReliableSocket_Client::s_pxInstances[Asura_SteamReliableSocket_Client::s_uNumInstances++] = this;
    }
    if (!Asura_PC_Steamworks::IsInitialised()) {


        ASURA_ASSERT(false, "Expected steamworks to be initialised here");
    }



    m_xAddress = Asura_NetAddress();
    m_xPort = Asura_NetPort();
    m_pcConnectData = NULL;
    m_usConnectDataSize = 0;
    m_bAuthenticate = false;
    m_eState = ASRSC_STATE_INACTIVE;
    m_eDisconnectReason = ASURA_RS_DISCONNECT_NOT_DISCONNECTED;

    m_fTimeout = 0.0f;

    m_fKeepAliveTimer = fASURA_PC_SRS_KEEPALIVE_TIME;
}
// match: 0x01412E60
// Asura_SteamReliableSocket_Client::~Asura_SteamReliableSocket_Client
Asura_SteamReliableSocket_Client::~Asura_SteamReliableSocket_Client()




{
    bool bFound;
    unsigned int u;
    if (m_eState != ASRSC_STATE_INACTIVE) {
        Disconnect(true, ASURA_RS_DISCONNECT_UNKNOWN);
    }

    delete[] m_pcBuffer;

    bFound = false;
    u = 0u;
    for (; u < Asura_SteamReliableSocket_Client::s_uNumInstances; u = u + 1) {
        if (Asura_SteamReliableSocket_Client::s_pxInstances[u] == this) {


            Asura_SteamReliableSocket_Client::s_uNumInstances = Asura_SteamReliableSocket_Client::s_uNumInstances - 1;
            if (u != Asura_SteamReliableSocket_Client::s_uNumInstances) {

                Asura_SteamReliableSocket_Client::s_pxInstances[u] = Asura_SteamReliableSocket_Client::s_pxInstances[Asura_SteamReliableSocket_Client::s_uNumInstances];
                Asura_SteamReliableSocket_Client::s_pxInstances[Asura_SteamReliableSocket_Client::s_uNumInstances] = NULL;
            }
            bFound = true;
            break;
        }
    }
    ASURA_ASSERT(bFound, "reliable socket not found in list");
}
// match: 0x01412FF0
// Asura_SteamReliableSocket_Client::Connect
bool Asura_SteamReliableSocket_Client::Connect(const Asura_NetAddress &xAddress, Asura_NetPort &xPort, const void *pConnectData, const unsigned short usConnectDataSize)
{
    if (!SteamNetworking()) {

        ASURA_ASSERT(false, "Steam networking API not available");
        return false;
    }

    ASURA_ASSERT(m_eState == ASRSC_STATE_INACTIVE, "Socket is not inactive");
    if (m_eState == ASRSC_STATE_AWAITING_CALLBACK) {


        return false;
    }

    ASURA_ASSERT(!m_xAddress.GetAsCSteamID().IsValid(), "Trying to connect an already connected connection");
    if (m_xAddress.GetAsCSteamID().IsValid()) {

        Disconnect(true, ASURA_RS_DISCONNECT_UNKNOWN);
    }

    ASURA_ASSERT(xAddress.GetAsCSteamID().IsValid(), "invalid address to connect to");
    if (!xAddress.GetAsCSteamID().IsValid()) {

        m_eState = ASRSC_STATE_INACTIVE;
        return false;
    }




    m_xAddress = xAddress;
    m_xPort = xPort;





    if (m_xAddress.m_uAddress == Asura_PC_Steamworks::GetLoopbackAddress()) {
        if (!CSteamID(m_xAddress.m_uSteamID).IsValid()) {
            m_xAddress.m_uSteamID = Asura_PC_SteamworksClient::GetSteamID_Int64();
        }
    }
    Asura_ReliableSocket_Info::RegisterMachine(m_xAddress);
    m_eState = ASRSC_STATE_AWAITING_CALLBACK;
    m_fTimeout = fASURA_PC_SRS_INTERNAL_CONNECT_TIMEOUT;
    if (pConnectData != NULL && usConnectDataSize > 0) {




        m_pcConnectData = static_cast<char *>(Asura_Allocate(usConnectDataSize, __FILE__, __LINE__, 0u));
        Asura_Mem::Copy(m_pcConnectData, pConnectData, usConnectDataSize);
        m_usConnectDataSize = usConnectDataSize;
    }
    SendChallenge();
    return true;
} // pdbx: the closing brace's line entry is line 246
// match: 0x014133F0
// Asura_SteamReliableSocket_Client::Disconnect
void Asura_SteamReliableSocket_Client::Disconnect(const bool bImmediate, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason)
{
    if (m_xAddress.GetAsCSteamID().IsValid()) {
        if (!bImmediate) {
            SendDisconnecting(eReason);
            return;
        }
        Asura_ReliableSocket_Info::UnregisterMachine(m_xAddress);

        if (m_bAuthenticate) {

            Asura_PC_SteamworksClient::HandleUserDisconnection(m_xAddress.GetAsCSteamID());
            Asura_PC_SteamworksClient::TerminateP2PConnection(m_xAddress.GetAsCSteamID());
        }
        m_xAddress = Asura_NetAddress();
        m_xPort = Asura_NetPort();
        ClearConnectData();
        m_eState = ASRSC_STATE_INACTIVE;
        if (bImmediate && m_pfnCallback_Disconnection != NULL) {
            m_pfnCallback_Disconnection(eReason);
        }
    }
} // pdbx: the closing brace's line entry is line 281
// match: 0x014135A0
// Asura_SteamReliableSocket_Client::Update
void Asura_SteamReliableSocket_Client::Update()
{
    if (m_eState == ASRSC_STATE_INACTIVE) {
        return;
    }
    if (m_eState == ASRSC_STATE_CONNECTED) {

        m_fKeepAliveTimer = m_fKeepAliveTimer - Asura_Timers::GetFrameTime();
        if (0.0f >= m_fKeepAliveTimer) {

            SendData(12, 0, 0, NULL);
        }
    }

    if (m_eState >= ASRSC_STATE_AWAITING_CHALLENGE) {

        ReceiveMessages();
    }







    if (m_eState == ASRSC_STATE_AWAITING_CALLBACK || m_eState == ASRSC_STATE_AWAITING_CHALLENGE || m_eState == ASRSC_STATE_AWAITING_AUTH || m_eState == ASRSC_STATE_AWAITING_CONNECT || m_eState == ASRSC_STATE_DISCONNECTING) {
        m_fTimeout = m_fTimeout - Asura_Timers::GetFrameTime();

        if (0.0f >= m_fTimeout) {

            Disconnect(true, ASURA_RS_DISCONNECT_TIMEOUT);

        }
    }
} // pdbx: the closing brace's line entry is line 320

// match: 0x014136E0
// Asura_SteamReliableSocket_Client::BufferMessage
bool Asura_SteamReliableSocket_Client::BufferMessage(const void *pData, unsigned int uSize, unsigned __int64 ulFromSteamID, unsigned short usVPort)
{
    unsigned int u;
    u = 0u;
    for (; u < Asura_SteamReliableSocket_Client::s_uNumInstances; u = u + 1) {
        // unrec +0x005A: mov dword ptr [ebp - 0xd0], edx
        if (Asura_SteamReliableSocket_Client::s_pxInstances[u]->m_xAddress.GetAsCSteamID().ConvertToUint64() == ulFromSteamID) {
            // unrec +0x006B: mov edx, dword ptr [ebp - 0xd0]
            // unrec +0x0071: cmp edx, dword ptr [ebp + 0x14]
            // unrec +0x0074: jne 0x141378c
            if (Asura_SteamReliableSocket_Client::s_pxInstances[u]->m_xPort.GetVPort() == usVPort) {
                return Asura_SteamReliableSocket_Client::s_pxInstances[u]->BufferMessageInternal(pData, uSize);
            }
        }
    }
    ASURA_OUTPUT_TO_DEBUGGER("ignore message, no client socket for given port");
    return false;
} // pdbx: the closing brace's line entry is line 338
// match: 0x01413830
// Asura_SteamReliableSocket_Client::PeerConnectionLost
void Asura_SteamReliableSocket_Client::PeerConnectionLost(const CSteamID &xPeerID)
{
    unsigned int u;
    u = 0u;
    for (; u < Asura_SteamReliableSocket_Client::s_uNumInstances; u = u + 1) {
        if (Asura_SteamReliableSocket_Client::s_pxInstances[u]->m_xAddress.GetAsCSteamID() == xPeerID && Asura_SteamReliableSocket_Client::s_pxInstances[u]->m_eState == ASRSC_STATE_CONNECTED) {
            Asura_SteamReliableSocket_Client::s_pxInstances[u]->m_fTimeout = fASURA_PC_SRS_INTERNAL_DISCONNECT_TIMEOUT;
            Asura_SteamReliableSocket_Client::s_pxInstances[u]->m_eState = ASRSC_STATE_DISCONNECTING;
        }

    }
}
// match: 0x01413910
// Asura_SteamReliableSocket_Client::BufferMessageInternal
bool Asura_SteamReliableSocket_Client::BufferMessageInternal(const void *pData, unsigned int uSize)

















{

    ASURA_ASSERT(uSize >= Asura_SteamP2PReliableSocketMsg::GetHeaderSize() && uSize <= sizeof(Asura_SteamP2PReliableSocketMsg), "message too big");
    if (uSize < Asura_SteamP2PReliableSocketMsg::GetHeaderSize() || uSize > sizeof(Asura_SteamP2PReliableSocketMsg)) {
        return false;
    }

    if (m_pcBufferPos + uSize > m_pcBuffer + 262144) {

        return false;
    }
    Asura_Mem::Copy(m_pcBufferPos, pData, uSize);
    m_pcBufferPos = m_pcBufferPos + uSize;
    m_uNumPackets = m_uNumPackets + 1;

    return true;
} // pdbx: the closing brace's line entry is line 381
// match: 0x01413A90
// Asura_SteamReliableSocket_Client::SendData
bool Asura_SteamReliableSocket_Client::SendData(unsigned short usType, unsigned short usMsgId, unsigned short usMsgSize, const void *pData)
{
    Asura_SteamP2PReliableSocketMsg xMsg;
    if (!xMsg.Set(usType, usMsgId, usMsgSize, pData)) {
        Disconnect(true, ASURA_RS_DISCONNECT_SOCKET_ERROR);
        return false;
    }
    Asura_ReliableSocket_Info::RecordMessageDetails(usMsgId, usMsgSize, Asura_ReliableSocket_Info::DIRECTION_SEND);

    Asura_ReliableSocket_Info::RecordData(m_xAddress, xMsg.GetSize(), Asura_ReliableSocket_Info::DIRECTION_SEND);


    bool bOK = Asura_PC_SteamworksClient::SendDataToPeer(m_xAddress.GetAsCSteamID(), m_xPort.GetVPort(), 4, &xMsg, xMsg.GetSize(), true);
    if (!bOK) {

        Disconnect(true, ASURA_RS_DISCONNECT_SOCKET_ERROR);
    }


    m_fKeepAliveTimer = fASURA_PC_SRS_KEEPALIVE_TIME;

    return bOK;
}
// match: 0x01413DE0
// Asura_SteamReliableSocket_Client::ReceiveMessages
void Asura_SteamReliableSocket_Client::ReceiveMessages()





{
    const char *pcBuffer;
    const Asura_SteamP2PReliableSocketMsg *pxMsg;
    pcBuffer = m_pcBuffer;
    while (m_uNumPackets != 0u) {
        m_uNumPackets = m_uNumPackets - 1;
        // RULE-EXCEPTION: R4, buffer holds packed Asura_SteamP2PReliableSocketMsg records
        pxMsg = reinterpret_cast<const Asura_SteamP2PReliableSocketMsg *>(pcBuffer);
        HandleMessage(*pxMsg);
        pcBuffer = pxMsg->GetSize() + pcBuffer;
    }

    ASURA_ASSERT(pcBuffer == m_pcBufferPos, "didn't empty buffer");


    m_pcBufferPos = m_pcBuffer;
}
// match: 0x01413EF0
bool Asura_SteamReliableSocket_Client::SendMessageA(const unsigned short usMsgID, const unsigned short usMsgBodySize, const void *pMsgBody)
{
    if (m_eState != ASRSC_STATE_CONNECTED || !m_xAddress.GetAsCSteamID().IsValid()) {

        ASURA_ASSERT(false, "Steam reliable socket is not connected, cannot send data");
        return false;
    }
    return SendData(9, usMsgID, usMsgBodySize, pMsgBody);
} // pdbx: the closing brace's line entry is line 439







// match: 0x01413FF0
// Asura_SteamReliableSocket_Client::GetState
ASURA_RELIABLE_SOCKET_CLIENT_STATE Asura_SteamReliableSocket_Client::GetState()




{
    switch (m_eState) {
    case ASRSC_STATE_INACTIVE:
        return ASURA_RS_CLIENT_STATE_INACTIVE;
    case ASRSC_STATE_AWAITING_CALLBACK:
    case ASRSC_STATE_AWAITING_CHALLENGE:
    case ASRSC_STATE_AWAITING_AUTH:
    case ASRSC_STATE_AWAITING_CONNECT:
        return ASURA_RS_CLIENT_STATE_CONNECTING;
    case ASRSC_STATE_CONNECTED:
    case ASRSC_STATE_DISCONNECTING:
        return ASURA_RS_CLIENT_STATE_CONNECTED;

    default: { ASURA_ASSERT(false, "Missing steam reliable socket state in enum"); } break;
    }
    return ASURA_RS_CLIENT_STATE_INACTIVE;
}































































// match: 0x01414100
void Asura_SteamReliableSocket_Client::HandleMessage(const Asura_SteamP2PReliableSocketMsg &xMsg)


{
    const char *pcData = xMsg.GetDataPtr();
    const unsigned short usSize = static_cast<unsigned short>(xMsg.GetDataSize());
    Asura_ReliableSocket_Info::RecordData(m_xAddress, xMsg.GetSize(), Asura_ReliableSocket_Info::DIRECTION_RECV);
    switch (xMsg.GetType()) {
    case ASRS_MESSAGE_PEER_CHALLENGE_RESPONSE:
        {
            ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] received peer challenge response\n");
            if (m_eState != ASRSC_STATE_AWAITING_CHALLENGE) {
                break;
            }
            // RULE-EXCEPTION: R4, payload is an ASRS_Msg_PeerAuthData record
            const ASRS_Msg_PeerAuthData *pxMsgBody = reinterpret_cast<const ASRS_Msg_PeerAuthData *>(pcData);









            ASURA_ASSERT(pxMsgBody && usSize == pxMsgBody->GetUsedSize(), "unexpected auth data size");
            if (pxMsgBody != NULL && usSize == pxMsgBody->GetUsedSize()) {
                if (pxMsgBody->bShouldAuth) {
                    m_bAuthenticate = true;
                    Asura_PC_SteamworksClient::RegisterCallback_ClientAccept(Asura_SteamReliableSocket_Client::_ClientAccepted, this);
                    Asura_PC_SteamworksClient::RegisterCallback_ClientReject(Asura_SteamReliableSocket_Client::_ClientRejected, this);
                    if (!Asura_PC_SteamworksClient::HandleUserConnection(pxMsgBody->GetAuthTicketAddress(), pxMsgBody->usAuthTicketSize, pxMsgBody->uSteamID)) {
                        Disconnect(true, ASURA_RS_DISCONNECT_REJECTED);
                    }
                } else {
                    SendConnectData();
                }
            }
            break;
        }
    case ASRS_MESSAGE_AUTH_RESULT:
        {
            ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] received auth response\n");
            if (m_eState != ASRSC_STATE_AWAITING_AUTH) {
                break;
            }
            const ASRS_Msg_AcceptReject *pxMsgBody = Asura_ReliableSocket_CheckAndExtractData<ASRS_Msg_AcceptReject>(pcData, usSize);
            if (pxMsgBody != NULL) {
                if (pxMsgBody->bAccept) {
                    SendConnectData();
                } else {
                    Disconnect(true, ASURA_RS_DISCONNECT_REJECTED);
                }
            }
            break;
        }
    case ASRS_MESSAGE_CONNECT_RESULT:
        {
            ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] received connect response\n");
            if (m_eState != ASRSC_STATE_AWAITING_CONNECT) {
                break;
            }
            const ASRS_Msg_ConnectResult *pxMsgBody = Asura_ReliableSocket_CheckAndExtractData<ASRS_Msg_ConnectResult>(pcData, usSize);
            if (pxMsgBody != NULL) {
                if (pxMsgBody->iResponse == 0) {
                    m_eState = ASRSC_STATE_CONNECTED;
                } else {
                    Disconnect(true, static_cast<ASURA_RELIABLE_SOCKET_DISCONNECT_REASON>(pxMsgBody->iResponse));
                }
            }
            break;
        }
    case ASRS_MESSAGE_EXTERNAL: {
        if (m_pfnCallback_Message != NULL) {
            Asura_ReliableSocket_Info::RecordMessageDetails(xMsg.GetMsgId(), xMsg.GetDataSize(), Asura_ReliableSocket_Info::DIRECTION_RECV);
            m_pfnCallback_Message(xMsg.GetMsgId(), usSize, pcData);
        }
        break; }
    case ASRS_MESSAGE_DISCONNECT:
        {
            ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] received disconnecting notification\n");
            const ASRS_Msg_Disconnect *pxMsgBody = Asura_ReliableSocket_CheckAndExtractData<ASRS_Msg_Disconnect>(pcData, usSize);
            if (pxMsgBody != NULL) {
                m_eDisconnectReason = static_cast<ASURA_RELIABLE_SOCKET_DISCONNECT_REASON>(pxMsgBody->uReason);
                m_eState = ASRSC_STATE_DISCONNECTING;
                m_fTimeout = fASURA_PC_SRS_INTERNAL_DISCONNECT_TIMEOUT;
                SendDisconnectAck();
                Disconnect(true, m_eDisconnectReason);
            }
            break;
        }
    case ASRS_MESSAGE_DISCONNECT_ACK: {
        ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] received disconnect ack\n");
        if (m_eState != ASRSC_STATE_DISCONNECTING) {
























































































                ASURA_ASSERT(false, "Got disconnection ack in wrong state");
                break;
            }
            Disconnect(true, m_eDisconnectReason);
            break; }
    case ASRS_MESSAGE_KEEP_ALIVE: {
        break; }
    default: {








        ASURA_ASSERTF(false, "Unrecognised message type sent to steam reliable socket %u", xMsg.GetType());
        break; }
    }
} // pdbx: the closing brace's line entry is line 736
// match: 0x01414860
// Asura_SteamReliableSocket_Client::SendChallenge
void Asura_SteamReliableSocket_Client::SendChallenge()

{

    ASURA_ASSERT(m_eState == ASRSC_STATE_AWAITING_CALLBACK && m_xAddress.GetAsCSteamID().IsValid(), "Wrong state in steam reliable socket");
    ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] Sending challenge\n");
    if (SendData(1, 0, 0, NULL)) {
        m_eState = ASRSC_STATE_AWAITING_CHALLENGE;
        m_fTimeout = fASURA_PC_SRS_INTERNAL_CONNECT_TIMEOUT;
        return;
    }
    Disconnect(true, ASURA_RS_DISCONNECT_UNKNOWN);

}
// match: 0x014149A0
// Asura_SteamReliableSocket_Client::SendPeerAuthData
void Asura_SteamReliableSocket_Client::SendPeerAuthData(CSteamID xSteamID)





{
    ASURA_ASSERT(( m_eState == ASRSC_STATE_AWAITING_CHALLENGE ) && ( m_xAddress.GetAsCSteamID().IsValid() ), "Wrong state in steam reliable socket");
    ASURA_ASSERT(xSteamID != Asura_PC_SteamworksClient::GetSteamID(), "Should not be authorising myself!");
    ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] Sending peer auth data\n");
    ASRS_Msg_PeerAuthData xData;
    char *pcAuthData;
    unsigned int uAuthDataSize;
    xData.uSteamID = Asura_PC_SteamworksClient::GetSteamID_Int64();
    xData.bShouldAuth = true;
    if (!Asura_PC_SteamworksClient::InitiateP2PConnection(xSteamID)) {

        Disconnect(true, ASURA_RS_DISCONNECT_UNKNOWN);
        return;
    }


    pcAuthData = NULL;
    uAuthDataSize = 0u;

    Asura_PC_SteamworksClient::GetAuthTicketForClient(xSteamID, pcAuthData, uAuthDataSize);

    Asura_Mem::Copy(xData.GetAuthTicketAddress(), pcAuthData, uAuthDataSize);
    xData.usAuthTicketSize = static_cast<unsigned short>(uAuthDataSize);


    if (SendData(3, 0, xData.GetUsedSize(), &xData)) {

        m_eState = ASRSC_STATE_AWAITING_AUTH;
        m_fTimeout = fASURA_PC_SRS_INTERNAL_CONNECT_TIMEOUT;
    } else {
        Disconnect(true, ASURA_RS_DISCONNECT_UNKNOWN);
    }

}





















































// match: 0x01414D90
// Asura_SteamReliableSocket_Client::SendConnectData
void Asura_SteamReliableSocket_Client::SendConnectData()



{
    ASURA_ASSERT(( ( m_eState == ASRSC_STATE_AWAITING_AUTH ) || ( m_eState == ASRSC_STATE_AWAITING_CHALLENGE ) ) && ( m_xAddress.GetAsCSteamID().IsValid() ), "Wrong state in steam reliable socket");
    ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] Sending connect data\n");

    unsigned short usMsgId = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
    if (SendData(7, usMsgId, m_usConnectDataSize, m_pcConnectData)) {

        m_eState = ASRSC_STATE_AWAITING_CONNECT;
        m_fTimeout = fASURA_PC_SRS_INTERNAL_CONNECT_TIMEOUT;

    } else {

        Disconnect(true, ASURA_RS_DISCONNECT_UNKNOWN);
    }

    ClearConnectData();
}
// match: 0x01414F00
// Asura_SteamReliableSocket_Client::SendDisconnecting
void Asura_SteamReliableSocket_Client::SendDisconnecting(ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason)


{
    ASRS_Msg_Disconnect xData;
    if (m_eState == ASRSC_STATE_DISCONNECTING) {
        ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] Ignore SendDisconnecting() reason %d because already disconnecting.\n", eReason);
        return;
    }

    ASURA_ASSERT(( m_eState == ASRSC_STATE_CONNECTED ) && ( m_xAddress.GetAsCSteamID().IsValid() ), "Wrong state in steam reliable socket");

    ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] Sending Disconnection\n");


    xData.uReason = static_cast<unsigned short>(eReason);

    if (SendData(10, 0, 2, &xData)) {

        m_fTimeout = fASURA_PC_SRS_INTERNAL_DISCONNECT_TIMEOUT;
        m_eState = ASRSC_STATE_DISCONNECTING;
        m_eDisconnectReason = eReason;
    } else {
        Disconnect(true, ASURA_RS_DISCONNECT_UNKNOWN);
    }

}
// match: 0x014150B0
// Asura_SteamReliableSocket_Client::SendDisconnectAck
void Asura_SteamReliableSocket_Client::SendDisconnectAck()

{
    ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket client] Sending disconnect ack\n");

    ASURA_ASSERT(( m_eState == ASRSC_STATE_DISCONNECTING ) && ( m_xAddress.GetAsCSteamID().IsValid() ), "Wrong state in steam reliable socket");


    SendData(11, 0, 0, NULL);
}
// match: 0x014151A0
void Asura_SteamReliableSocket_Client::ClearConnectData()


{
    if (m_pcConnectData != NULL) {

        Asura_Deallocate(m_pcConnectData, __FILE__, __LINE__);
        m_pcConnectData = NULL;
    }
    m_usConnectDataSize = 0;
}
// match: 0x01415230
// Asura_SteamReliableSocket_Client::_ClientAccepted
void Asura_SteamReliableSocket_Client::_ClientAccepted(CSteamID xSteamID, void *pUserData)
{
    Asura_SteamReliableSocket_Client *pxSocket = static_cast<Asura_SteamReliableSocket_Client *>(pUserData);
    if (pxSocket != NULL) {
        pxSocket->ClientAccepted(xSteamID);
    }
} // pdbx: the closing brace's line entry is line 933
// match: 0x014152A0
// Asura_SteamReliableSocket_Client::_ClientRejected
void Asura_SteamReliableSocket_Client::_ClientRejected(CSteamID xSteamID, EAuthSessionResponse eReason, void *pUserData)
{
    Asura_SteamReliableSocket_Client *pxSocket = static_cast<Asura_SteamReliableSocket_Client *>(pUserData);
    if (pxSocket != NULL) {
        pxSocket->ClientRejected(xSteamID, eReason);
    }
} // pdbx: the closing brace's line entry is line 944
// match: 0x01415310
// Asura_SteamReliableSocket_Client::ClientAccepted
void Asura_SteamReliableSocket_Client::ClientAccepted(CSteamID xSteamID)
{
    Asura_PC_SteamworksClient::UnregisterCallback_ClientAccept(false, NULL);
    Asura_PC_SteamworksClient::UnregisterCallback_ClientReject(false, NULL);
    // unrec +0x0052: mov dword ptr [ebp - 0xd4], edx
    if (m_xAddress.m_uSteamID == xSteamID.ConvertToUint64()) {
        // unrec +0x006F: mov edx, dword ptr [ecx + 0x34]
        // unrec +0x0072: cmp edx, dword ptr [ebp - 0xd4]
        // unrec +0x0078: jne 0x141539a
        SendPeerAuthData(xSteamID);
    }
} // pdbx: the closing brace's line entry is line 959
// match: 0x014153E0
// Asura_SteamReliableSocket_Client::ClientRejected
void Asura_SteamReliableSocket_Client::ClientRejected(CSteamID xSteamID, EAuthSessionResponse eReason)
{
    Asura_PC_SteamworksClient::UnregisterCallback_ClientAccept(false, NULL);
    Asura_PC_SteamworksClient::UnregisterCallback_ClientReject(false, NULL);
    // unrec +0x0052: mov dword ptr [ebp - 0xd4], edx
    if (m_xAddress.m_uSteamID == xSteamID.ConvertToUint64()) {
        // unrec +0x006F: mov edx, dword ptr [ecx + 0x34]
        // unrec +0x0072: cmp edx, dword ptr [ebp - 0xd4]
        // unrec +0x0078: jne 0x1415474
        Disconnect(true, ASURA_RS_DISCONNECT_REJECTED);
    }
} // pdbx: the closing brace's line entry is line 974
// match: 0x014154C0
// Asura_SteamReliableSocket_Connection::Asura_SteamReliableSocket_Connection
Asura_SteamReliableSocket_Connection::Asura_SteamReliableSocket_Connection()








{
    m_bFlaggedForDeletion = false;
    m_pcBuffer = new char[0x40000];
    m_pcBufferPos = m_pcBuffer;
    m_uNumPackets = 0u;
    m_xID = Asura_SteamReliableSocket_Connection::GetNextConnectionID();
    m_xAddress = 0;
    m_fTimeout = 0.0f;
    m_fKeepAliveTimer = fASURA_PC_SRS_KEEPALIVE_TIME;
    m_eState = ASRSC_STATE_INACTIVE;
    m_eDisconnectReason = ASURA_RS_DISCONNECT_NOT_DISCONNECTED;
} // pdbx: the closing brace's line entry is line 992
// match: 0x01415670
Asura_SteamReliableSocket_Connection::~Asura_SteamReliableSocket_Connection()
{ delete[] m_pcBuffer; }
// match: 0x014156E0
bool Asura_SteamReliableSocket_Connection::BufferMessage(const void *pData, unsigned int uSize)



{

    ASURA_ASSERT(uSize >= Asura_SteamP2PReliableSocketMsg::GetHeaderSize() && uSize <= sizeof(Asura_SteamP2PReliableSocketMsg), "message too big");
    if (uSize < Asura_SteamP2PReliableSocketMsg::GetHeaderSize() || uSize > sizeof(Asura_SteamP2PReliableSocketMsg)) {
        return false;
    }
    if (m_pcBufferPos + uSize > m_pcBuffer + 262144) {
        return false;
    }
    Asura_Mem::Copy(m_pcBufferPos, pData, uSize);
    m_pcBufferPos = m_pcBufferPos + uSize;
    m_uNumPackets = m_uNumPackets + 1;

    return true;
} // pdbx: the closing brace's line entry is line 1019
// match: 0x01415820
// Asura_SteamReliableSocket_Connection::Update
void Asura_SteamReliableSocket_Connection::Update(Asura_SteamReliableSocket_Listener &xListener)




{
    const char *pcBuffer;
    const Asura_SteamP2PReliableSocketMsg *pxMsg;
    pcBuffer = m_pcBuffer;
    while (m_uNumPackets != 0u && !IsFlaggedForDeletion()) {
        m_uNumPackets = m_uNumPackets - 1;
        // RULE-EXCEPTION: R4, buffer holds packed Asura_SteamP2PReliableSocketMsg records
        pxMsg = reinterpret_cast<const Asura_SteamP2PReliableSocketMsg *>(pcBuffer);
        xListener.HandleMessage(*pxMsg, this);
        pcBuffer = pxMsg->GetSize() + pcBuffer;
    }

    ASURA_ASSERT(pcBuffer == m_pcBufferPos || IsFlaggedForDeletion(), "didn't empty buffer");
    m_pcBufferPos = m_pcBuffer;
} // pdbx: the closing brace's line entry is line 1038
// match: 0x014159A0
// Asura_SteamReliableSocket_Connection::IsLocalUser
bool Asura_SteamReliableSocket_Connection::IsLocalUser() const
{
    if (m_xAddress.m_uAddress == Asura_PC_Steamworks::GetLoopbackAddress()) {
        return true;
    }
    if (m_xAddress.GetAsCSteamID() == Asura_PC_SteamworksClient::GetSteamID()) {
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 1051
// match: 0x01415A40
// Asura_SteamReliableSocket_Listener::Asura_SteamReliableSocket_Listener
Asura_SteamReliableSocket_Listener::Asura_SteamReliableSocket_Listener()




{
    if (!Asura_PC_Steamworks::IsInitialised()) {

        ASURA_ASSERT(false, "Expected steamworks to be initialised here");
    }


    m_xAddress = Asura_NetAddress();
    m_xPort = Asura_NetPort();
    m_eState = ASRSL_STATE_INACTIVE;
    m_bAuthenticate = false;




    ASURA_ASSERT(s_uNumInstances < uASURA_PC_STEAMWORKS_MAX_RELIABLE_CONNECTIONS, "too many steam reliable socket instances");
    if (Asura_SteamReliableSocket_Listener::s_uNumInstances < 2u) {

        Asura_SteamReliableSocket_Listener::s_pxInstances[Asura_SteamReliableSocket_Listener::s_uNumInstances++] = this;
    }
} // pdbx: the closing brace's line entry is line 1076
// match: 0x01415CB0
// Asura_SteamReliableSocket_Listener::~Asura_SteamReliableSocket_Listener
Asura_SteamReliableSocket_Listener::~Asura_SteamReliableSocket_Listener()
{
    bool bFound;
    unsigned int u;
    if (m_eState == ASRSL_STATE_LISTENING) {
        Close();
    }
    bFound = false;
    u = 0u;
    for (; u < Asura_SteamReliableSocket_Listener::s_uNumInstances; u = u + 1) {
        if (Asura_SteamReliableSocket_Listener::s_pxInstances[u] == this) {

            Asura_SteamReliableSocket_Listener::s_uNumInstances = Asura_SteamReliableSocket_Listener::s_uNumInstances - 1;
            if (u != Asura_SteamReliableSocket_Listener::s_uNumInstances) {

                Asura_SteamReliableSocket_Listener::s_pxInstances[u] = Asura_SteamReliableSocket_Listener::s_pxInstances[Asura_SteamReliableSocket_Listener::s_uNumInstances];
                Asura_SteamReliableSocket_Listener::s_pxInstances[Asura_SteamReliableSocket_Listener::s_uNumInstances] = NULL;
            }
            bFound = true;
            break;
        }
    }


    ASURA_ASSERT(bFound, "reliable socket not found in list");

    FlushDeletedConnections();
}



// match: 0x01415E30
// Asura_SteamReliableSocket_Listener::BufferMessage
bool Asura_SteamReliableSocket_Listener::BufferMessage(const void *pData, unsigned int uSize, unsigned __int64 ulFromSteamID, unsigned short usVPort)
{
    unsigned int u;
    Asura_SteamReliableSocket_Connection *pxConnection;
    u = 0u;
    for (; u < Asura_SteamReliableSocket_Listener::s_uNumInstances; u = u + 1) {
        if (Asura_SteamReliableSocket_Listener::s_pxInstances[u]->m_xPort.GetVPort() == usVPort) {
            pxConnection = Asura_SteamReliableSocket_Listener::s_pxInstances[u]->FindConnection(ulFromSteamID);
            if (pxConnection == NULL) {
                pxConnection = Asura_SteamReliableSocket_Listener::s_pxInstances[u]->AddConnection(ulFromSteamID, usVPort);
            }
            if (pxConnection != NULL) {
                return pxConnection->BufferMessage(pData, uSize);
            }
        }
    }
    ASURA_OUTPUT_TO_DEBUGGER("ignore message, no client socket for given port");
    return false;
} // pdbx: the closing brace's line entry is line 1133
// match: 0x01415F50
// Asura_SteamReliableSocket_Listener::PeerConnectionLost
void Asura_SteamReliableSocket_Listener::PeerConnectionLost(const CSteamID &xPeerID)
{
    unsigned int u;
    Asura_SteamReliableSocket_Connection *pxConnection;
    u = 0u;
    for (; u < Asura_SteamReliableSocket_Listener::s_uNumInstances; u = u + 1) {
        pxConnection = Asura_SteamReliableSocket_Listener::s_pxInstances[u]->FindConnection(xPeerID);
        if (pxConnection != NULL && pxConnection->m_eState == ASRSC_STATE_CONNECTED) {
            pxConnection->m_fTimeout = fASURA_PC_SRS_INTERNAL_DISCONNECT_TIMEOUT;
            pxConnection->m_eState = ASRSC_STATE_DISCONNECTING;
        }

    }
}
// match: 0x01416010
// Asura_SteamReliableSocket_Listener::Listen
bool Asura_SteamReliableSocket_Listener::Listen(const Asura_NetPort &xPort)
{
    Asura_NetAddress xAddress;
    Asura_Mem::Set(&xAddress, 0, 16u);

    return Listen(xAddress, xPort);
}
// match: 0x014160D0
// Asura_SteamReliableSocket_Listener::Listen
bool Asura_SteamReliableSocket_Listener::Listen(const Asura_NetAddress &xAddress, const Asura_NetPort &xPort)










{
    if (!SteamNetworking()) {

        ASURA_ASSERT(false, "Steam networking API not available");
        return false;
    }

    if (m_eState != ASRSL_STATE_INACTIVE) {

        ASURA_ASSERT(false, "Cannot create listen socket, inappropriate state in Asura_SteamReliableSocket_Listener (already listening?)");
        return false;
    }

    m_xAddress.SetFromCSteamID(Asura_PC_SteamworksClient::GetSteamID());
    m_xPort = xPort;

    ASURA_OUTPUT_TO_DEBUGGER("[Steam] Created listen socket on port %u\n", m_xPort.GetPort());
    m_eState = ASRSL_STATE_LISTENING;

    return true;
}
// match: 0x01416270
// Asura_SteamReliableSocket_Listener::Close
void Asura_SteamReliableSocket_Listener::Close()
{
    Asura_SteamReliableSocket_Connection *pxConnection;
    if (m_eState != ASRSL_STATE_LISTENING) {
        ASURA_ASSERT(false, "Steam reliable socket is not listening, cannot close");
        return;
    }



    Asura_PC_SteamworksClient::UnregisterCallback_ClientAccept(true, this);
    Asura_PC_SteamworksClient::UnregisterCallback_ClientReject(true, this);

    m_xAddress = Asura_NetAddress();
    m_xPort = Asura_NetPort();
    while (!m_xConnections.IsEmpty()) {
        pxConnection = m_xConnections.PopHeadObject();



        ASURA_ASSERT(pxConnection, "");
        if (pxConnection != NULL) {
            Asura_ReliableSocket_Info::UnregisterMachine(pxConnection->m_xAddress);



            if (Asura_PC_SteamworksServer::IsServerRunning()) {

                if (m_bAuthenticate) {


                    Asura_PC_SteamworksServer::HandleUserDisconnection(pxConnection->m_xAddress.GetAsCSteamID());
                }
            } else {
                if (m_bAuthenticate) {
                    if (!pxConnection->IsLocalUser()) {
                        Asura_PC_SteamworksClient::HandleUserDisconnection(pxConnection->m_xAddress.GetAsCSteamID());
                        Asura_PC_SteamworksClient::TerminateP2PConnection(pxConnection->m_xAddress.GetAsCSteamID());
                    }
                }
            }
            SendDisconnecting(pxConnection, ASURA_RS_DISCONNECT_SHUTDOWN);
            delete pxConnection;
            pxConnection = NULL;
        }
    }
    m_eState = ASRSL_STATE_INACTIVE;
} // pdbx: the closing brace's line entry is line 1242
// match: 0x014165F0
// Asura_SteamReliableSocket_Listener::Disconnect
void Asura_SteamReliableSocket_Listener::Disconnect(const Asura_ReliableConnectionID &xConnectionID, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason)



{
    Asura_SteamReliableSocket_Connection *pxConnection = FindConnection(xConnectionID);

    ASURA_ASSERTF(pxConnection, "Failed to find connection for connection ID %i", xConnectionID.AsInt());
    if (pxConnection != NULL) {
        SendDisconnecting(pxConnection, eReason);
    }
} // pdbx: the closing brace's line entry is line 1255
// match: 0x014166F0
// Asura_SteamReliableSocket_Listener::Disconnect_Internal
void Asura_SteamReliableSocket_Listener::Disconnect_Internal(const Asura_ReliableConnectionID &xConnectionID, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason)
{
    Asura_SteamReliableSocket_Connection *pxConnection;
    pxConnection = FindConnection(xConnectionID);
    if (pxConnection != NULL) {
        if (m_pfnCallback_Disconnection != NULL) {
            m_pfnCallback_Disconnection(xConnectionID, eReason);
        }
        if (Asura_PC_SteamworksServer::IsServerRunning()) {
            if (m_bAuthenticate) {
                Asura_PC_SteamworksServer::HandleUserDisconnection(pxConnection->m_xAddress.GetAsCSteamID());
            }
        } else {
            if (m_bAuthenticate) {
                if (!pxConnection->IsLocalUser()) {
                    Asura_PC_SteamworksClient::HandleUserDisconnection(pxConnection->m_xAddress.GetAsCSteamID());
                    Asura_PC_SteamworksClient::TerminateP2PConnection(pxConnection->m_xAddress.GetAsCSteamID());
                }
            }
        }
        Asura_ReliableSocket_Info::UnregisterMachine(pxConnection->m_xAddress);
        pxConnection->FlagForDeletion();
    }
} // pdbx: the closing brace's line entry is line 1291

























// match: 0x01416890
// Asura_SteamReliableSocket_Listener::Update
void Asura_SteamReliableSocket_Listener::Update()
{
    if (m_eState == ASRSL_STATE_INACTIVE) {
        return;
    }


    Asura_List_It<Asura_SteamReliableSocket_Connection> xIter(m_xConnections);

    while (!xIter.Done()) {

        Asura_SteamReliableSocket_Connection *pxConnection = xIter.GetCurrent();

        xIter.Next();

        if (pxConnection != NULL) {

            pxConnection->Update(*this);


            if (pxConnection->m_eState == ASRSC_STATE_CONNECTED) {

                pxConnection->m_fKeepAliveTimer = pxConnection->m_fKeepAliveTimer - Asura_Timers::GetFrameTime();
                if (0.0f >= pxConnection->m_fKeepAliveTimer) {

                    SendData(pxConnection, 12, 0, 0, NULL);
                }
            }


            switch (pxConnection->m_eState) {
            case ASRSC_STATE_AWAITING_CHALLENGE:
            case ASRSC_STATE_AWAITING_AUTH:
            case ASRSC_STATE_AWAITING_CONNECT:
            case ASRSC_STATE_DISCONNECTING:
                pxConnection->m_fTimeout = pxConnection->m_fTimeout - Asura_Timers::GetFrameTime();

                if (0.0f >= pxConnection->m_fTimeout) {

                    Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_TIMEOUT);
                }
                break;
            }
        }

    }

    FlushDeletedConnections();
}
// match: 0x01416A50
// Asura_SteamReliableSocket_Listener::FlushDeletedConnections
void Asura_SteamReliableSocket_Listener::FlushDeletedConnections()
{
    Asura_List_It<Asura_SteamReliableSocket_Connection> xIter(m_xConnections);
    while (!xIter.Done()) {
        Asura_SteamReliableSocket_Connection *pxConnection = xIter.GetCurrent();
        xIter.Next();
        if (pxConnection != NULL && pxConnection->IsFlaggedForDeletion()) {

            m_xConnections.RemoveFromList(pxConnection);

            delete pxConnection;
            pxConnection = NULL;
        }
    }
} // pdbx: the closing brace's line entry is line 1398
// match: 0x01416BA0
// stop: CRC relocation symbol numbering in switch ($LN/ucIgnore scopes; bytes and referents identical)
void Asura_SteamReliableSocket_Listener::HandleMessage(const Asura_SteamP2PReliableSocketMsg &xMsg, Asura_SteamReliableSocket_Connection *pxConnection)


























{
    if (pxConnection == NULL) {
        return;
    }
    const char *pcData = xMsg.GetDataPtr();
    const unsigned short usSize = static_cast<unsigned short>(xMsg.GetDataSize());
    Asura_ReliableSocket_Info::RecordData(m_xAddress, xMsg.GetSize(), Asura_ReliableSocket_Info::DIRECTION_RECV);
    switch (xMsg.GetType()) {
    case ASRS_MESSAGE_CHALLENGE:
        {
            ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] received challenge\n");
            if (pxConnection->m_eState != ASRSC_STATE_INACTIVE) {









                ASURA_ASSERT(false, "Got challenge message from client in the wrong state");
                return;
            }
            SendChallengeResponse(pxConnection);
            break;
        }
    case ASRS_MESSAGE_PEER_AUTH_BLOB:
        {
            ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] received auth blob\n");
            if (pxConnection->m_eState != ASRSC_STATE_AWAITING_AUTH) {
                return;
            }
            // RULE-EXCEPTION: R4, payload is an ASRS_Msg_PeerAuthData record
            const ASRS_Msg_PeerAuthData *pxMsgBody = reinterpret_cast<const ASRS_Msg_PeerAuthData *>(xMsg.GetDataPtr());









            ASURA_ASSERT(pxMsgBody && pxMsgBody->GetUsedSize() == usSize, "unexpected auth data size");
            if (pxMsgBody != NULL && pxMsgBody->GetUsedSize() == usSize) {
                Asura_PC_SteamworksClient::RegisterCallback_ClientAccept(Asura_SteamReliableSocket_Listener::_PeerClientAccepted, this);
                Asura_PC_SteamworksClient::RegisterCallback_ClientReject(Asura_SteamReliableSocket_Listener::_PeerClientRejected, this);
                if (!Asura_PC_SteamworksClient::HandleUserConnection(pxMsgBody->GetAuthTicketAddress(), pxMsgBody->usAuthTicketSize, pxMsgBody->uSteamID)) {
                    Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_REJECTED);
                }
            }
            break;
        }
    case ASRS_MESSAGE_CONNECT:
        {
            ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] received connect data\n");
            if (pxConnection->m_eState != ASRSC_STATE_AWAITING_CONNECT && pxConnection->m_eState != ASRSC_STATE_AWAITING_AUTH) {
                return;
            }
            ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason = ASURA_RS_DISCONNECT_SOCKET_ERROR;
            if (xMsg.GetMsgId() != Asura_NetTransport_System::Project_GetVersionID()) {
                eReason = ASURA_RS_DISCONNECT_WRONG_VERSION;
            } else {
                if (m_pfnCallback_Connection != NULL) {
                    eReason = static_cast<ASURA_RELIABLE_SOCKET_DISCONNECT_REASON>(m_pfnCallback_Connection(pxConnection->m_xID, xMsg.GetDataSize(), xMsg.GetDataPtr()));
                }
            }
            SendConnectDataResponse(pxConnection, eReason);
            if (eReason == ASURA_RS_DISCONNECT_NOT_DISCONNECTED && m_pfnCallback_InitialData != NULL) {
                m_pfnCallback_InitialData(pxConnection->m_xID);
            }
            break;
        }
    case ASRS_MESSAGE_EXTERNAL:
        if (m_pfnCallback_Message != NULL) {
            Asura_ReliableSocket_Info::RecordMessageDetails(xMsg.GetMsgId(), xMsg.GetDataSize(), Asura_ReliableSocket_Info::DIRECTION_RECV);
            m_pfnCallback_Message(pxConnection->m_xID, xMsg.GetMsgId(), usSize, pcData);
        }
        break;
    case ASRS_MESSAGE_DISCONNECT:
        {
            ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] received disconnecting notification\n");
            const ASRS_Msg_Disconnect *pxMsgBody = Asura_ReliableSocket_CheckAndExtractData<ASRS_Msg_Disconnect>(xMsg.GetDataPtr(), xMsg.GetDataSize());
            if (pxMsgBody != NULL) {
                pxConnection->m_eDisconnectReason = static_cast<ASURA_RELIABLE_SOCKET_DISCONNECT_REASON>(pxMsgBody->uReason);
                pxConnection->m_eState = ASRSC_STATE_DISCONNECTING;
                pxConnection->m_fTimeout = fASURA_PC_SRS_INTERNAL_DISCONNECT_TIMEOUT;
                SendDisconnectAck(pxConnection);
                Disconnect_Internal(pxConnection->m_xID, pxConnection->m_eDisconnectReason);
            }
            break;
        }
    case ASRS_MESSAGE_DISCONNECT_ACK:
        ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] received disconnect ack\n");
        if (pxConnection->m_eState != ASRSC_STATE_DISCONNECTING) {

































































                ASURA_ASSERT(false, "Got disconnection ack in wrong state");
                return;
            }
            Disconnect_Internal(pxConnection->m_xID, pxConnection->m_eDisconnectReason);
            break;
    case ASRS_MESSAGE_KEEP_ALIVE:
        break;
    default:








        ASURA_ASSERTF(false, "Unrecognised message type sent to steam reliable socket %u", xMsg.GetType());
        break;
    }
} // pdbx: the closing brace's line entry is line 1583
// match: 0x014171E0
// Asura_SteamReliableSocket_Listener::SendMessageA
bool Asura_SteamReliableSocket_Listener::SendMessageA(const Asura_ReliableConnectionID &xConnectionID, const unsigned short usMsgID, const unsigned short usMsgBodySize, const void *pMsgBody)

{
    Asura_SteamReliableSocket_Connection *pxConnection = FindConnection(xConnectionID);
    if (pxConnection == NULL) {


        ASURA_ASSERTF(false, "Failed to find connection with ID %i", xConnectionID.AsInt());
        return false;
    }
    return SendMessageA(pxConnection, usMsgID, usMsgBodySize, pMsgBody);
} // pdbx: the closing brace's line entry is line 1597
// match: 0x014172F0
// Asura_SteamReliableSocket_Listener::SendMessageA
bool Asura_SteamReliableSocket_Listener::SendMessageA(Asura_SteamReliableSocket_Connection *pxConnection, const unsigned short usMsgID, const unsigned short usMsgBodySize, const void *pMsgBody)

{
    if (pxConnection == NULL) {

        ASURA_ASSERT(false, "No connection pointer passed to SendMessage");
        return false;
    }
    if (pxConnection->m_eState != ASRSC_STATE_CONNECTED || !pxConnection->m_xAddress.GetAsCSteamID().IsValid()) {


        ASURA_ASSERT(false, "Steam reliable socket is not connected, cannot send data");
        return false;
    }
    Asura_ReliableSocket_Info::RecordMessageDetails(usMsgID, usMsgBodySize, Asura_ReliableSocket_Info::DIRECTION_SEND);
    return SendData(pxConnection, 9, usMsgID, usMsgBodySize, pMsgBody);
} // pdbx: the closing brace's line entry is line 1618
// match: 0x01417480
// Asura_SteamReliableSocket_Listener::SendData
bool Asura_SteamReliableSocket_Listener::SendData(Asura_SteamReliableSocket_Connection *pxConnection, unsigned short usType, unsigned short usMsgId, unsigned short usMsgSize, const void *pData)
{
    Asura_SteamP2PReliableSocketMsg xMsg;
    if (!xMsg.Set(usType, usMsgId, usMsgSize, pData)) {
        Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_SOCKET_ERROR);
        return false;
    }
    Asura_ReliableSocket_Info::RecordData(pxConnection->m_xAddress, xMsg.GetSize(), Asura_ReliableSocket_Info::DIRECTION_SEND);
    bool bOK = Asura_PC_SteamworksClient::SendDataToPeer(pxConnection->m_xAddress.GetAsCSteamID(), pxConnection->m_xPort.GetVPort(), 10, &xMsg, xMsg.GetSize(), true);
    if (!bOK) {
        Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_SOCKET_ERROR);
    }
    pxConnection->m_fKeepAliveTimer = fASURA_PC_SRS_KEEPALIVE_TIME;
    return bOK;
} // pdbx: the closing brace's line entry is line 1643
// match: 0x01417620
// Asura_SteamReliableSocket_Listener::SendMessageToAll
bool Asura_SteamReliableSocket_Listener::SendMessageToAll(const unsigned short usMsgID, const unsigned short usMsgBodySize, const void *pMsgBody)
{
    bool bAllOk = true;
    Asura_List_It<Asura_SteamReliableSocket_Connection> xIter(m_xConnections);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_SteamReliableSocket_Connection *pxConnection = xIter.GetCurrent();
        if (pxConnection->m_eState == ASRSC_STATE_CONNECTED && pxConnection->m_xAddress.GetAsCSteamID().IsValid()) {
            bAllOk = bAllOk & SendMessageA(pxConnection, usMsgID, usMsgBodySize, pMsgBody);
        }
    }
    return bAllOk;
} // pdbx: the closing brace's line entry is line 1663
// match: 0x01417750
// Asura_SteamReliableSocket_Listener::SendMessageToAllExcept
bool Asura_SteamReliableSocket_Listener::SendMessageToAllExcept(const unsigned short usMsgID, const unsigned short usMsgBodySize, const void *pMsgBody, const Asura_ReliableConnectionID &xException)
{
    bool bAllOk = true;
    Asura_List_It<Asura_SteamReliableSocket_Connection> xIter(m_xConnections);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_SteamReliableSocket_Connection *pxConnection = xIter.GetCurrent();
        if (pxConnection->m_xID != xException && pxConnection->m_eState == ASRSC_STATE_CONNECTED) {
            if (pxConnection->m_xAddress.GetAsCSteamID().IsValid()) {
                bAllOk = bAllOk & SendMessageA(pxConnection, usMsgID, usMsgBodySize, pMsgBody);
            }
        }
    }
    return bAllOk;
}
// match: 0x014178A0
// Asura_SteamReliableSocket_Listener::GetState
ASURA_RELIABLE_SOCKET_LISTENER_STATE Asura_SteamReliableSocket_Listener::GetState()

























{
    switch (m_eState) {
    case ASRSL_STATE_INACTIVE:
        return ASURA_RS_LISTENER_STATE_INACTIVE;
    case ASRSL_STATE_LISTENING:
        return ASURA_RS_LISTENER_STATE_LISTENING;
    default:
        ASURA_ASSERT(false, "Unexpected state in Asura_SteamReliableSocket_Listener::GetState");
        return ASURA_RS_LISTENER_STATE_INACTIVE;
    }
} // pdbx: the closing brace's line entry is line 1701
// match: 0x01417980
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_SteamReliableSocket_Listener::AddConnection
Asura_SteamReliableSocket_Connection *Asura_SteamReliableSocket_Listener::AddConnection(unsigned __int64 ulSteamID, unsigned short usPort) {
    Asura_SteamReliableSocket_Connection *pxConnection = new Asura_SteamReliableSocket_Connection;
    if (pxConnection != NULL) {
        pxConnection->m_xAddress.SetFromCSteamID(ulSteamID);
        pxConnection->m_eState = ASRSC_STATE_INACTIVE;
        pxConnection->m_xPort.Set(usPort);
        Asura_ReliableSocket_Info::RegisterMachine(pxConnection->m_xAddress);
        ASURA_OUTPUT_TO_DEBUGGER("Added steam socket connection from %s\n", Asura_NetTransport_System::GetStringFromAddress(pxConnection->m_xAddress, usPort));
        m_xConnections.AddToList(pxConnection, true);
    }
    return pxConnection;
} // pdbx: the closing brace's line entry is line 1722
// match: 0x01417B00
// Asura_SteamReliableSocket_Listener::FindConnection
Asura_SteamReliableSocket_Connection *Asura_SteamReliableSocket_Listener::FindConnection(Asura_ReliableConnectionID xConnectionID)
{
    Asura_List_It<Asura_SteamReliableSocket_Connection> xIter(m_xConnections);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_SteamReliableSocket_Connection *pxConnection = xIter.GetCurrent();
        if (pxConnection != NULL && pxConnection->m_xID == xConnectionID) {
            return pxConnection;
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1740
// match: 0x01417BF0
// Asura_SteamReliableSocket_Listener::FindConnection
const Asura_SteamReliableSocket_Connection *Asura_SteamReliableSocket_Listener::FindConnection(Asura_ReliableConnectionID xConnectionID) const
{
    Asura_List_ConstIt<Asura_SteamReliableSocket_Connection> xIter(m_xConnections);
    for (; !xIter.Done(); xIter.Next()) {
        const Asura_SteamReliableSocket_Connection *pxConnection = xIter.GetCurrent();
        if (pxConnection != NULL && pxConnection->m_xID == xConnectionID) {
            return pxConnection;
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1758







// match: 0x01417CE0
// Asura_SteamReliableSocket_Listener::FindConnection
Asura_SteamReliableSocket_Connection *Asura_SteamReliableSocket_Listener::FindConnection(CSteamID xSteamID)
{
    Asura_List_It<Asura_SteamReliableSocket_Connection> xIter(m_xConnections);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_SteamReliableSocket_Connection *pxConnection = xIter.GetCurrent();

        if (pxConnection != NULL && pxConnection->m_xAddress.m_uSteamID == xSteamID.ConvertToUint64()) {
            return pxConnection;
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1794
// match: 0x01417E00
// Asura_SteamReliableSocket_Listener::FindConnection
Asura_SteamReliableSocket_Connection *Asura_SteamReliableSocket_Listener::FindConnection(const unsigned int uIP, const unsigned short usPort)
{
    Asura_List_It<Asura_SteamReliableSocket_Connection> xIter(m_xConnections);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_SteamReliableSocket_Connection *pxConnection = xIter.GetCurrent();
        if (pxConnection != NULL && pxConnection->m_xAddress.m_uAddress == uIP && pxConnection->m_xPort.GetPort() == usPort) {
            return pxConnection;
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1814
// match: 0x01417F00
// Asura_SteamReliableSocket_Listener::SendChallengeResponse
void Asura_SteamReliableSocket_Listener::SendChallengeResponse(Asura_SteamReliableSocket_Connection *pxConnection)






































{
    if (pxConnection == NULL) {
        return;
    }


    ASURA_ASSERT(( pxConnection->m_eState == ASRSC_STATE_INACTIVE ) && ( pxConnection->m_xAddress.GetAsCSteamID().IsValid() ), "Wrong state in steam reliable socket");
    ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] Sending challenge response\n");
    bool bShouldAuthThisClient = false;
    ASRS_Msg_PeerAuthData xData;
    char *pcAuthData;
    unsigned int uAuthDataSize;

























    bShouldAuthThisClient = m_bAuthenticate && !pxConnection->IsLocalUser();
    xData.bShouldAuth = bShouldAuthThisClient;
    xData.uSteamID = Asura_PC_SteamworksClient::GetSteamID_Int64();
    xData.usAuthTicketSize = 0;

    if (bShouldAuthThisClient) {
        pcAuthData = NULL;
        uAuthDataSize = 0u;

        if (!Asura_PC_SteamworksClient::InitiateP2PConnection(pxConnection->m_xAddress.GetAsCSteamID())) {
            Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_UNKNOWN);
            return;
        }

        Asura_PC_SteamworksClient::GetAuthTicketForClient(pxConnection->m_xAddress.GetAsCSteamID(), pcAuthData, uAuthDataSize);
        Asura_Mem::Copy(xData.GetAuthTicketAddress(), pcAuthData, uAuthDataSize);
        xData.usAuthTicketSize = static_cast<unsigned short>(uAuthDataSize);
    }

    if (SendData(pxConnection, 2, 0, xData.GetUsedSize(), &xData)) {
        if (bShouldAuthThisClient) {
            pxConnection->m_eState = ASRSC_STATE_AWAITING_AUTH;
        } else {
            pxConnection->m_eState = ASRSC_STATE_AWAITING_CONNECT;
        }
        pxConnection->m_fTimeout = fASURA_PC_SRS_INTERNAL_CONNECT_TIMEOUT;
    } else {
        Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_UNKNOWN);
    }
}

// match: 0x01418250
// Asura_SteamReliableSocket_Listener::SendAuthDataResponse
void Asura_SteamReliableSocket_Listener::SendAuthDataResponse(Asura_SteamReliableSocket_Connection *pxConnection, const bool bAccept, EAuthSessionResponse eReason)



















{
    ASRS_Msg_AcceptReject xData;
    if (pxConnection == NULL) {
        return;
    }



    ASURA_ASSERT(( pxConnection->m_eState == ASRSC_STATE_AWAITING_AUTH && pxConnection->m_xAddress.GetAsCSteamID().IsValid() ) || pxConnection->m_eState == ASRSC_STATE_DISCONNECTING, "Wrong state in steam reliable socket");
    if (pxConnection->m_eState != ASRSC_STATE_AWAITING_AUTH) {

        ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] connection not awaiting auth, assuming shutdown\n");
        Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_SHUTDOWN);
        return;
    }

    ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] Sending auth data response\n");


    ASURA_ASSERT((eReason == k_EAuthSessionResponseOK && bAccept) || (eReason != k_EAuthSessionResponseOK && !bAccept), "unexpected reason");



    xData.bAccept = bAccept;


    if (SendData(pxConnection, 6, 0, 1, &xData)) {

        pxConnection->m_eState = ASRSC_STATE_AWAITING_CONNECT;
        pxConnection->m_fTimeout = fASURA_PC_SRS_INTERNAL_CONNECT_TIMEOUT;
    } else {
        Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_REJECTED);
    }

}
// match: 0x01418490
// Asura_SteamReliableSocket_Listener::SendConnectDataResponse
void Asura_SteamReliableSocket_Listener::SendConnectDataResponse(Asura_SteamReliableSocket_Connection *pxConnection, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eResponse)

{
    ASRS_Msg_ConnectResult xData;
    if (pxConnection == NULL) {
        return;
    }

    ASURA_ASSERT(( pxConnection->m_eState == ASRSC_STATE_AWAITING_CONNECT ) && ( pxConnection->m_xAddress.GetAsCSteamID().IsValid() ), "Wrong state in steam reliable socket");

    ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] Sending connect data response\n");



    xData.iResponse = eResponse;


    if (SendData(pxConnection, 8, 0, 4, &xData)) {
        pxConnection->m_eState = (eResponse == ASURA_RS_DISCONNECT_NOT_DISCONNECTED) ? ASRSC_STATE_CONNECTED : ASRSC_STATE_INACTIVE;
    } else {
        Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_UNKNOWN);
    }
}
// match: 0x01418610
// Asura_SteamReliableSocket_Listener::SendDisconnecting
void Asura_SteamReliableSocket_Listener::SendDisconnecting(Asura_SteamReliableSocket_Connection *pxConnection, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON eReason)



{
    ASRS_Msg_Disconnect xData;
    if (pxConnection->m_eState == ASRSC_STATE_DISCONNECTING) {
        return;
    }


    ASURA_ASSERT(( pxConnection->m_eState == ASRSC_STATE_CONNECTED ) && ( pxConnection->m_xAddress.GetAsCSteamID().IsValid() ), "Wrong state in steam reliable socket");

    ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] Sending Disconnection\n");


    xData.uReason = static_cast<unsigned short>(eReason);

    if (SendData(pxConnection, 10, 0, 2, &xData)) {

        pxConnection->m_fTimeout = fASURA_PC_SRS_INTERNAL_CONNECT_TIMEOUT;
        pxConnection->m_eState = ASRSC_STATE_DISCONNECTING;
        pxConnection->m_eDisconnectReason = eReason;
    } else {
        Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_UNKNOWN);
    }

}
// match: 0x014187B0
// Asura_SteamReliableSocket_Listener::SendDisconnectAck
void Asura_SteamReliableSocket_Listener::SendDisconnectAck(Asura_SteamReliableSocket_Connection *pxConnection)

{
    ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] Sending disconnect ack\n");

    ASURA_ASSERT(( pxConnection->m_eState == ASRSC_STATE_DISCONNECTING ) && ( pxConnection->m_xAddress.GetAsCSteamID().IsValid() ), "Wrong state in steam reliable socket");


    SendData(pxConnection, 11, 0, 0, NULL);


}
// match: 0x014188A0
// Asura_SteamReliableSocket_Listener::GetListenPort
unsigned short Asura_SteamReliableSocket_Listener::GetListenPort() const
{

    return m_xPort.GetPort();
}
// match: 0x01418900
// Asura_SteamReliableSocket_Listener::GetNumConnections
unsigned int Asura_SteamReliableSocket_Listener::GetNumConnections() const
{
    return m_xConnections.GetNumEntries();
}
// match: 0x01418960
void Asura_SteamReliableSocket_Listener::EnableAuthentication(const bool bEnable)
{
    if (m_eState == ASRSL_STATE_INACTIVE) {
        m_bAuthenticate = bEnable;
    } else {




        ASURA_ASSERT(false, "Reliable socket listener is listening. You must enable authorisation before you begin listening");
    }
} // pdbx: the closing brace's line entry is line 2038
// match: 0x01418A20
// Asura_SteamReliableSocket_Listener::_PeerClientAccepted
void Asura_SteamReliableSocket_Listener::_PeerClientAccepted(CSteamID xSteamID, void *pUserData)
{
    Asura_SteamReliableSocket_Listener *pxSocket = static_cast<Asura_SteamReliableSocket_Listener *>(pUserData);
    if (pxSocket != NULL) {
        pxSocket->PeerClientAccepted(xSteamID);
    }
} // pdbx: the closing brace's line entry is line 2049
// match: 0x01418A90
// Asura_SteamReliableSocket_Listener::_PeerClientRejected
void Asura_SteamReliableSocket_Listener::_PeerClientRejected(CSteamID xSteamID, EAuthSessionResponse eReason, void *pUserData)
{
    Asura_SteamReliableSocket_Listener *pxSocket = static_cast<Asura_SteamReliableSocket_Listener *>(pUserData);
    if (pxSocket != NULL) {
        pxSocket->PeerClientRejected(xSteamID, eReason);
    }
} // pdbx: the closing brace's line entry is line 2060
// match: 0x01418B00
// Asura_SteamReliableSocket_Listener::PeerClientAccepted
void Asura_SteamReliableSocket_Listener::PeerClientAccepted(CSteamID xSteamID)
{
    Asura_SteamReliableSocket_Connection *pxConnection;
    pxConnection = FindConnection(xSteamID);
    if (pxConnection != NULL) {
        if (pxConnection->m_xAddress.GetAsCSteamID() == xSteamID) {
            SendAuthDataResponse(pxConnection, true, k_EAuthSessionResponseOK);
        }
    }
} // pdbx: the closing brace's line entry is line 2071
// match: 0x01418BA0
// Asura_SteamReliableSocket_Listener::PeerClientRejected
void Asura_SteamReliableSocket_Listener::PeerClientRejected(CSteamID xSteamID, EAuthSessionResponse eReason)
{
    Asura_SteamReliableSocket_Connection *pxConnection;
    pxConnection = FindConnection(xSteamID);
    if (pxConnection != NULL) {
        if (pxConnection->m_xAddress.GetAsCSteamID() == xSteamID) {
            if (eReason == k_EAuthSessionResponseAuthTicketCanceled) {
                ASURA_OUTPUT_TO_DEBUGGER("[Steam reliable socket listener] connection canceled by remote end\n");
                Disconnect_Internal(pxConnection->m_xID, ASURA_RS_DISCONNECT_SHUTDOWN);
                return;
            }
            SendAuthDataResponse(pxConnection, false, eReason);
        }
    }
} // pdbx: the closing brace's line entry is line 2090
// match: 0x01418C70
// Asura_SteamReliableSocket_Listener::_ServerClientAccepted
void Asura_SteamReliableSocket_Listener::_ServerClientAccepted(CSteamID xSteamID, void *pUserData)
{
    Asura_SteamReliableSocket_Listener *pxSocket = static_cast<Asura_SteamReliableSocket_Listener *>(pUserData);
    if (pxSocket != NULL) {
        pxSocket->ServerClientAccepted(xSteamID);
    }
} // pdbx: the closing brace's line entry is line 2101
// match: 0x01418CE0
// Asura_SteamReliableSocket_Listener::_ServerClientRejected
void Asura_SteamReliableSocket_Listener::_ServerClientRejected(CSteamID xSteamID, EAuthSessionResponse eReason, void *pUserData)
{
    Asura_SteamReliableSocket_Listener *pxSocket = static_cast<Asura_SteamReliableSocket_Listener *>(pUserData);
    if (pxSocket != NULL) {
        pxSocket->ServerClientRejected(xSteamID, eReason);
    }
} // pdbx: the closing brace's line entry is line 2112
// match: 0x01418D50
// Asura_SteamReliableSocket_Listener::ServerClientAccepted
void Asura_SteamReliableSocket_Listener::ServerClientAccepted(CSteamID xSteamID)
{
    Asura_SteamReliableSocket_Connection *pxConnection;
    pxConnection = FindConnection(xSteamID);
    if (pxConnection != NULL) {
        SendAuthDataResponse(pxConnection, true, k_EAuthSessionResponseOK);
    }
} // pdbx: the closing brace's line entry is line 2123
// match: 0x01418DD0
// Asura_SteamReliableSocket_Listener::ServerClientRejected
void Asura_SteamReliableSocket_Listener::ServerClientRejected(CSteamID xSteamID, EAuthSessionResponse eReason)
{
    Asura_SteamReliableSocket_Connection *pxConnection;
    pxConnection = FindConnection(xSteamID);
    if (pxConnection != NULL) {
        SendAuthDataResponse(pxConnection, false, eReason);
    }
} // pdbx: the closing brace's line entry is line 2134
// match: 0x01418E50
// Asura_SteamReliableSocket_Listener::PrintConnectionDetails
bool Asura_SteamReliableSocket_Listener::PrintConnectionDetails(Asura_ReliableConnectionID xConnectionID, wchar_t *wszBuffer, const unsigned int uBufferSize) const
{
    const Asura_SteamReliableSocket_Connection *pxConnection = FindConnection(xConnectionID);
    if (pxConnection == NULL) {
        return false;
    }
    Asura_NetAddress xAddress = pxConnection->m_xAddress;
    xAddress.m_uSteamID = CSteamID().ConvertToUint64();
    Asura_PrintfToBfr(wszBuffer, L"%S", uBufferSize, true, Asura_NetTransport_System::GetStringFromAddress(xAddress, pxConnection->m_xPort.GetPort()));
    return true;
} // pdbx: the closing brace's line entry is line 2154

// pdbx: globals the PDB places in Asura_PC_SteamworksReliableSocket.obj (their lines are not recorded):
//   0x019C026C  const float fASURA_PC_SRS_INTERNAL_CONNECT_TIMEOUT;
//   0x019C0270  const float fASURA_PC_SRS_INTERNAL_DISCONNECT_TIMEOUT;
//   0x019C0274  const float fASURA_PC_SRS_KEEPALIVE_TIME;
//   0x01E618C0  Asura_SteamReliableSocket_Listener *Asura_SteamReliableSocket_Listener::s_pxInstances[2];
//   0x01E618C8  unsigned int Asura_SteamReliableSocket_Listener::s_uNumInstances;
//   0x01E618CC  Asura_SteamReliableSocket_Client *Asura_SteamReliableSocket_Client::s_pxInstances[2];
//   0x01E618D4  unsigned int Asura_SteamReliableSocket_Client::s_uNumInstances;
//   0x01E6191C  void *(__cdecl *Asura_List<Asura_SteamReliableSocket_Connection>::s_pMemSupplyFuncPtr)();
//   0x01E61924  void (__cdecl *Asura_List<Asura_SteamReliableSocket_Connection>::s_pMemReturnFuncPtr)(void *);

// pdbx: functions the PDB places in Asura_PC_SteamworksReliableSocket.obj whose lines are in other files (or that have none):
//   0x01418FA0  Asura_List<Asura_SteamReliableSocket_Connection>::Asura_List<Asura_SteamReliableSocket_Connection>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:73
//   0x01419000  Asura_List<Asura_SteamReliableSocket_Connection>::~Asura_List<Asura_SteamReliableSocket_Connection>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:77
//   0x01419050  Asura_List<Asura_SteamReliableSocket_Connection>::AddToList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:91
//   0x014196C0  Asura_List<Asura_SteamReliableSocket_Connection>::RemoveFromListIfPresent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:229
//   0x014191C0  Asura_List<Asura_SteamReliableSocket_Connection>::RemoveFromList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:247
//   0x01419280  Asura_List<Asura_SteamReliableSocket_Connection>::PopHeadObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:280
//   0x01419750  Asura_List<Asura_SteamReliableSocket_Connection>::ClearList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:350
//   0x01419390  Asura_List<Asura_SteamReliableSocket_Connection>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:376
//   0x014193E0  Asura_List<Asura_SteamReliableSocket_Connection>::GetNumEntries  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:380
//   0x014198D0  Asura_List<Asura_SteamReliableSocket_Connection>::RemoveNodeFromList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:410
//   0x01419420  Asura_List_It<Asura_SteamReliableSocket_Connection>::Asura_List_It<Asura_SteamReliableSocket_Connection>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:466
//   0x01419480  Asura_List_It<Asura_SteamReliableSocket_Connection>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:481
//   0x014194C0  Asura_List_It<Asura_SteamReliableSocket_Connection>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:500
//   0x01419520  Asura_List_It<Asura_SteamReliableSocket_Connection>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:509
//   0x01419830  Asura_List_It<Asura_SteamReliableSocket_Connection>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:515
//   0x01419570  Asura_List_ConstIt<Asura_SteamReliableSocket_Connection>::Asura_List_ConstIt<Asura_SteamReliableSocket_Connection>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:535
//   0x014195D0  Asura_List_ConstIt<Asura_SteamReliableSocket_Connection>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:550
//   0x01419610  Asura_List_ConstIt<Asura_SteamReliableSocket_Connection>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:556
//   0x01419670  Asura_List_ConstIt<Asura_SteamReliableSocket_Connection>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:565
//   0x01419880  Asura_List_ConstIt<Asura_SteamReliableSocket_Connection>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:571
//   0x014199E0  Asura_ReliableSocket_CheckAndExtractData<ASRS_Msg_AcceptReject>  c:\sourcecode\asura_root\asura\independent\network\asura_reliablesocket.h:76
//   0x01419AB0  Asura_ReliableSocket_CheckAndExtractData<ASRS_Msg_ConnectResult>  c:\sourcecode\asura_root\asura\independent\network\asura_reliablesocket.h:76
//   0x01419B80  Asura_ReliableSocket_CheckAndExtractData<ASRS_Msg_Disconnect>  c:\sourcecode\asura_root\asura\independent\network\asura_reliablesocket.h:76
//   0x014137F0  Asura_NetPort::GetVPort  c:\sourcecode\asura_root\asura\independent\network\asura_reliablesocket.h:313
//   0x014133B0  Asura_PC_Steamworks::GetLoopbackAddress  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:473
//   0x014146D0  ASRS_Msg_PeerAuthData::GetAuthTicketAddress  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksmessages.h:87
//   0x01414D50  ASRS_Msg_PeerAuthData::GetAuthTicketAddress  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksmessages.h:91
//   0x01414710  ASRS_Msg_PeerAuthData::GetUsedSize  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksmessages.h:95
//   0x01416850  Asura_SteamReliableSocket_Connection::FlagForDeletion  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksreliablesocket.h:157
//   0x01415960  Asura_SteamReliableSocket_Connection::IsFlaggedForDeletion  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksreliablesocket.h:158
//   0x01415610  Asura_SteamReliableSocket_Connection::GetNextConnectionID  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksreliablesocket.h:180
//   0x01414CE0  CSteamID::operator!=  c:\sourcecode\asura_root\middleware\steam\steamclientpublic.h:624
//   0x01412DF0  Asura_SteamReliableSocket_Client::`scalar deleting destructor'  (no line entries)
//   0x01415C40  Asura_SteamReliableSocket_Listener::`scalar deleting destructor'  (no line entries)
//   0x01416580  Asura_SteamReliableSocket_Connection::`scalar deleting destructor'  (no line entries)
