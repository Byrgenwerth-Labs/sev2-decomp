#include "Network/Asura_NetSocket.h"
#include "Network/Asura_NetConnection.h"
#include "Network/Asura_NetTransport_System.h"
#include "Debugging/Asura_Logfile.h"

#define ASURA_NETTRANSPORT_MSG_ENUM_HOSTS_REQUEST 0xF000
#define ASURA_NETTRANSPORT_MSG_ENUM_HOSTS_RESPONSE 0xF001
#define ASURA_NETTRANSPORT_MSG_CONNECTION_REQUEST 0xF002
#define ASURA_NETTRANSPORT_MSG_CONNECTION_REJECTED 0xF004
#define ASURA_NETTRANSPORT_MSG_CONNECTION_CLOSED 0xF005
#define ASURA_NETTRANSPORT_MSG_ACK 0xF006
#define ASURA_NETTRANSPORT_MSG_CHALLENGE_REQUEST 0xF00A
#define ASURA_NETTRANSPORT_MSG_CHALLENGE_RESPONSE 0xF00B
#define ASURA_NETTRANSPORT_MSG_TEST 0xF00E

// data: 0x01BCDA73
static bool dbg_bDumpAllSentNetTraffic = false;
// data: 0x01BCDA7A
static bool dbg_bDropPackets = false;
// data: 0x01A2F2D0
static float dbg_fDropRate = 0.1f;





























// match: 0x01065C10
Asura_NetSocket::Asura_NetSocket(int iType, int iProtocol)
    : m_iType(iType), m_iProtocol(iProtocol)
{
    m_xAddress = 0;
    m_usPort = 0;
    m_xSocket = 0xFFFFFFFF;
    m_bConnected = false;
    m_bCloseRequested = false;
    m_bError = false;
    m_bListening = false;
    m_bUseAlternativeProtocol = false;
    m_ppxConnections = NULL;
    m_uNumConnections = 0;
    m_uMaxNumConnections = 0;
}




// match: 0x01065D80
void Asura_NetSocket::Destroy(Asura_NetSocket *pxSocket)
{
    pxSocket->CloseAllConnections(true, ASURA_CLOSE_LOCAL);
    pxSocket->API_Close();
    delete pxSocket;
}




// match: 0x01065E50
Asura_NetSocket::~Asura_NetSocket()
{
    DeallocateConnectionsArray();
}



// match: 0x01065EB0
void Asura_NetSocket::CloseAllConnections(bool bForce, Asura_Close_Reason eReason)
{
    for (unsigned int u = 0; u < m_uNumConnections; ++u) {
        m_ppxConnections[u]->Close(bForce, eReason);
    }
    UpdateConnections();
}
// match: 0x01065F50
Asura_NetConnection *Asura_NetSocket::CreateConnection(Asura_NetAddress xRemoteAddress, unsigned short uRemotePort, int iTimeOut, bool bBlocking, bool bInitiate)
{
    Asura_NetConnection *pxConnection = FindConnection(xRemoteAddress, uRemotePort);
    if (pxConnection) {

        ASURA_ASSERT(0, "Already a connection on this address and port");
    } else {


        ASURA_ASSERTF(m_uNumConnections < m_uMaxNumConnections, "Cannot create any more connections! ( %u < %u )", m_uNumConnections, m_uMaxNumConnections);

        if (m_uNumConnections < m_uMaxNumConnections) {
            pxConnection = m_ppxConnections[m_uNumConnections];
            pxConnection->Activate(this, xRemoteAddress, uRemotePort, iTimeOut, bBlocking, bInitiate);
            ++m_uNumConnections;
        }
    }
    return pxConnection;
}
// match: 0x01066160
void Asura_NetSocket::AllocateConnectionsArray(unsigned int uMaxNumConnections)
{
    ASURA_ASSERT(!m_ppxConnections && !m_uNumConnections, "already allocated");
    ASURA_ASSERT(uMaxNumConnections > 0, "");

    m_ppxConnections = new Asura_NetConnection *[uMaxNumConnections];
    for (unsigned int i = 0; i < uMaxNumConnections; ++i) {

        m_ppxConnections[i] = new Asura_NetConnection;
    }
    m_uMaxNumConnections = uMaxNumConnections;
}
// match: 0x01066360
void Asura_NetSocket::DeallocateConnectionsArray()
{
    ASURA_ASSERT(m_uNumConnections == 0, "connections still active when deleting array");
    ASURA_ASSERT(m_ppxConnections || !m_uMaxNumConnections, "not allocated");
    for (unsigned int i = 0; i < m_uMaxNumConnections; ++i) {
        delete m_ppxConnections[i];
    }
    delete[] m_ppxConnections;
    m_ppxConnections = NULL;
    m_uMaxNumConnections = 0;
}

// match: 0x010665A0
void Asura_NetSocket::FatalError()
{
    if (m_bError) {
        return;
    }
    m_bError = true;
    CloseAllConnections(true, ASURA_CLOSE_ERROR_SOCKETERROR);
    Asura_NetTransport_System::SocketError(this);
    API_Close();
}

// match: 0x01066640
// stop: relocation CRC mismatch (0x8DF43F98 vs 0x197EBB83) on ASURA_ASSERT ucIgnore scopes; 100% byte-identical (data CRC 0x7A6240A8)
bool Asura_NetSocket::HandleMessage(const char *pcMessage, int iLength, Asura_NetAddress xAddress, unsigned short usPort)
{
    ASURA_ASSERT(pcMessage, "No message");
    if (!pcMessage) {
        return false;
    }

    if (dbg_bDropPackets) {
        if (Asura_Random::GetFloat() < dbg_fDropRate) {
            return true;
        }
    }

    if (!Platform_GetData(pcMessage, iLength)) {

        ASURA_ASSERT(0, "Failed to retrieve message data.");
        return false;
    }

    Asura_NetConnection *pxConnection = FindConnection(xAddress, usPort);
    if (pxConnection && pxConnection->GetMachineInfo()) {
        Asura_NetTransport_System::GetMachineInfo(pxConnection)->AddReceivedBytes(iLength);
    } else {
        Asura_NetTransport_System::AddDirectReceivedBytes(iLength);
    }

    const unsigned short usMessageID = *static_cast<const unsigned short *>(static_cast<const void *>(pcMessage + 4));
    if (usMessageID == ASURA_NETTRANSPORT_MSG_TEST) {
        Asura_NetTransport_System::ProcessTestNetMsg(xAddress, usPort, pcMessage, iLength);
        return true;
    }

    if (!pxConnection) {
        if (usMessageID == ASURA_NETTRANSPORT_MSG_ENUM_HOSTS_REQUEST) {
            if (!Asura_NetTransport_System::s_bServerReportingOn) {
                return false;
            }
            Asura_NetTransport_System::ProcessEnumHostsRequest(xAddress, usPort, pcMessage, iLength);
            return true;
        } else if (usMessageID == ASURA_NETTRANSPORT_MSG_ENUM_HOSTS_RESPONSE) {
            Asura_NetTransport_System::ProcessEnumHostsResponse(xAddress, usPort, pcMessage, iLength);
            return true;
        }

        if (usMessageID != ASURA_NETTRANSPORT_MSG_CONNECTION_REQUEST) {
            if (usMessageID == ASURA_NETTRANSPORT_MSG_CONNECTION_CLOSED) {
                return true;
            } else if (usMessageID == ASURA_NETTRANSPORT_MSG_ACK) {
                return true;
            } else if (usMessageID == ASURA_NETTRANSPORT_MSG_CHALLENGE_REQUEST) {
                if (iLength < static_cast<int>(sizeof(Asura_Network_ChallengeResponseMsg))) {
                    return true;
                }
                const unsigned short usNBOGameVer = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
                const unsigned short *pusGameVer = static_cast<const unsigned short *>(static_cast<const void *>(pcMessage + 6));
                if (*pusGameVer == usNBOGameVer) {
                    const unsigned int uAdditionalDataSize = Asura_NetConnection::Platform_GetMessageDataSize(ASURA_NETTRANSPORT_MSG_CHALLENGE_RESPONSE);
                    const unsigned int uMsgSize = sizeof(Asura_Network_ChallengeResponseMsg) + uAdditionalDataSize;






























                    char *pcMsgData = new char[uMsgSize];
                    if (pcMsgData) {
                        unsigned int uMsgPos = 0;
                        Asura_Network_ChallengeResponseMsg *pxResponse = static_cast<Asura_Network_ChallengeResponseMsg *>(static_cast<void *>(pcMsgData + uMsgPos));
                        pxResponse->m_usNBOSequenceNumber = 0;
                        pxResponse->m_usNBOMsgID = ASURA_NETTRANSPORT_MSG_CHALLENGE_RESPONSE;
                        pxResponse->m_usNBOGameVer = usNBOGameVer;
                        pxResponse->m_xData.m_uChallenge = Asura_NetTransport_System::s_auServerChallenge[0];
                        uMsgPos += sizeof(Asura_Network_ChallengeResponseMsg);

                        Asura_NetConnection::Platform_FillMessageData(ASURA_NETTRANSPORT_MSG_CHALLENGE_RESPONSE, pcMsgData + uMsgPos);

                        const char *pcData = static_cast<const char *>(static_cast<const void *>(&pxResponse->m_usNBOMsgID));
                        pxResponse->m_usNBOChecksum = Asura_NetTransport_System::ComputeChecksum(pcData, uMsgSize - 4);
                        Send(xAddress, usPort, pcMsgData, uMsgSize, true);
                        Asura_NetTransport_System::AddDirectSendBytes(uMsgSize);
                        delete[] pcMsgData;
                    }
                    return true;
                } else {
                    SendClosed(xAddress, usPort, ASURA_CLOSE_ERROR_WRONGVERSION);
                }
                return true;
            } else {
                if (Asura_NetTransport_System::HandleMessage(xAddress, usPort, pcMessage + 4, iLength - 4)) {
                    return true;
                } else {
                    return true;
                }
            }
        }





















        ASURA_ASSERT(usMessageID == ASURA_NETTRANSPORT_MSG_CONNECTION_REQUEST, "");

        if (!m_bListening) {
            return true;
        }

        const unsigned short usChecksum = *static_cast<const unsigned short *>(static_cast<const void *>(pcMessage + 2));
        if (usChecksum != Asura_NetTransport_System::ComputeChecksum(pcMessage + 4, iLength - 4)) {







            ASURA_ASSERT(false, "checksum failed");
            return true;
        }

        const Asura_Network_ConnectData *pxConnectData = static_cast<const Asura_Network_ConnectData *>(static_cast<const void *>(pcMessage + 8));
        const unsigned int uCurHash = Asura_GetHashID_Binary(&Asura_NetTransport_System::s_auServerChallenge[0], sizeof(unsigned int));
        const unsigned int uChallengeResponse = pxConnectData->m_uNBOChallengeResponse;
        if (uCurHash != uChallengeResponse) {
            unsigned int uPrevHash = Asura_GetHashID_Binary(&Asura_NetTransport_System::s_auServerChallenge[1], sizeof(unsigned int));
            if (uPrevHash != uChallengeResponse) {
                RejectConnection(xAddress, usPort, 14);
                return true;
            }
        }

        pxConnection = CreateConnection(xAddress, usPort, 0, false, false);
        if (pxConnection) {
            Asura_Network_Result eResult = pxConnection->GetResult();
            if (eResult != ASURA_NETWORK_SUCCESS) {
                if (eResult != ASURA_NETWORK_DUPLICATEADDRESS) {
                    return SendClosed(xAddress, usPort, ASURA_CLOSE_ERROR_SOCKETERROR);
                }
                return true;
            }
        } else {
            __Asura_OutputToDebugger("rejecting connection - out of connection objects\n");
            RejectConnection(xAddress, usPort, 8);
            return true;
        }
    }

    if (!pxConnection) {












        ASURA_ASSERT(false, "failed to create connection");
        return true;
    }

    const unsigned short usChecksum = *static_cast<const unsigned short *>(static_cast<const void *>(pcMessage + 2));
    if (usChecksum != Asura_NetTransport_System::ComputeChecksum(pcMessage + 4, iLength - 4)) {



        ASURA_ASSERT(false, "checksum failed");
        pxConnection->Close(true, ASURA_CLOSE_ERROR_CHECKSUM);
        return true;
    }

    if (pxConnection->GetState() == ASURA_CONNECTION_CLOSED) {
        if (usMessageID != ASURA_NETTRANSPORT_MSG_CONNECTION_CLOSED) {
            return pxConnection->SendClosed(ASURA_CLOSE_ERROR_COMMUNICATION);
        }
        return true;
    }

    return pxConnection->HandleMessage(pcMessage, iLength);
}

// match: 0x01067180
void Asura_NetSocket::RejectConnection(Asura_NetAddress xAddress, unsigned short &usPort, int iRejectReason)
{
    Asura_NTS_ConnectionRejectedMessage xRejectionMessage;
    const unsigned int uResponseSize = sizeof(Asura_NTS_ConnectionRejectedMessage);
    Asura_NTS_PacketHeader *pxHeader = &xRejectionMessage.m_xHeader;
    pxHeader->m_usNBOSequenceNumber = 0;
    pxHeader->m_usNBOMsgID = ASURA_NETTRANSPORT_MSG_CONNECTION_REJECTED;
    pxHeader->m_usNBOGameVer = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());

    Asura_Network_ConnectionRejectedData *pxReason = &xRejectionMessage.m_xData;
    pxReason->m_uNBOReason = iRejectReason;

    pxHeader->m_usNBOCheckSum = Asura_NetTransport_System::ComputeChecksum(&pxHeader->m_usNBOMsgID, uResponseSize - 4);
    Send(xAddress, usPort, static_cast<const char *>(static_cast<const void *>(&xRejectionMessage)), uResponseSize, true);
    Asura_NetTransport_System::AddDirectSendBytes(uResponseSize);
}

// match: 0x010672D0
Asura_NetConnection *Asura_NetSocket::FindConnection(Asura_NetAddress xAddress, unsigned short usPort) const
{
    for (unsigned int u = 0; u < m_uNumConnections; ++u) {
        if (m_ppxConnections[u]->GetAddress() == xAddress && m_ppxConnections[u]->GetPort() == usPort) {
            return m_ppxConnections[u];
        }
    }
    return NULL;
}

// match: 0x01067450
bool Asura_NetSocket::ResetConnection(Asura_NetAddress xAddress, unsigned short usPort)
{
    Asura_NetConnection *pxConnection = FindConnection(xAddress, usPort);
    if (pxConnection) {
        pxConnection->Reset();
    }
    return true;
}

// match: 0x010674F0
bool Asura_NetSocket::Send(Asura_NetAddress xAddress, unsigned short usPort, const char *pcMessage, int iLength, bool bEncrypted)
{
    ASURA_ASSERT(pcMessage, "No message.");
    if (!pcMessage) {
        return true;
    }

    if (iLength <= 2) {


        ASURA_ASSERT(0, "Message appears to only consist of sequence number or less.");
        return true;
    }

    Asura_NetSocket_MessageInfo xMessageInfo;
    xMessageInfo.m_xAddress = xAddress;
    xMessageInfo.m_usPort = usPort;
    xMessageInfo.m_pcMessage = pcMessage;
    xMessageInfo.m_iLength = iLength;
    xMessageInfo.m_bEncrypted = bEncrypted;

    bool bSuccess = API_SendTo(&xMessageInfo);
    if (dbg_bDumpAllSentNetTraffic && bSuccess) {
        __Asura_OutputToDebugger("sent to %s: ", Asura_NetTransport_System::GetStringFromAddress(xAddress, usPort));
        for (int i = 0; i < iLength; ++i) {
            __Asura_OutputToDebugger("%02x ", static_cast<unsigned char>(pcMessage[i]));
        }
        __Asura_OutputToDebugger("\n");
    }
    return bSuccess;
}

// match: 0x01067770
bool Asura_NetSocket::SendClosed(Asura_NetAddress xAddress, unsigned short usPort, Asura_Close_Reason eReason)
{
    const unsigned int uResponseSize = sizeof(Asura_NTS_CloseMessage);
    Asura_NTS_CloseMessage xMessage;
    Asura_NTS_PacketHeader *pxHeader = &xMessage.m_xHeader;
    pxHeader->m_usNBOSequenceNumber = 0;
    pxHeader->m_usNBOMsgID = ASURA_NETTRANSPORT_MSG_CONNECTION_CLOSED;
    pxHeader->m_usNBOGameVer = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
    xMessage.m_usNBOReason = static_cast<unsigned short>(eReason);
    pxHeader->m_usNBOCheckSum = Asura_NetTransport_System::ComputeChecksum(&pxHeader->m_usNBOMsgID, uResponseSize - 4);
    const bool bOK = Send(xAddress, usPort, static_cast<const char *>(static_cast<const void *>(&xMessage)), uResponseSize, true);
    Asura_NetTransport_System::AddDirectSendBytes(uResponseSize);
    return bOK;
}

// match: 0x010678B0
void Asura_NetSocket::SetBroadcastEnabled(bool bEnabled)
{
    API_SetBroadcastEnabled(bEnabled);
}

// match: 0x01067920
void Asura_NetSocket::Update()
{
    API_ReceiveMessages();
    UpdateConnections();
    Platform_Update();
}

// match: 0x010679A0
void Asura_NetSocket::UpdateConnections()
{
    for (unsigned int i = 0; i < m_uNumConnections; ++i) {
        m_ppxConnections[i]->Update();
        if (m_ppxConnections[i]->GetState() == ASURA_CONNECTION_CLOSED) {
            if (!m_ppxConnections[i]->GetInitiated()) {
                Asura_NetTransport_System::Server_ClientDisconnected(m_ppxConnections[i]);
            } else {
                Asura_NetTransport_System::Client_ClientDisconnected(m_ppxConnections[i]);
            }
            m_ppxConnections[i]->Deactivate();
            Asura_NetConnection *pxTemp = m_ppxConnections[m_uNumConnections - 1];
            m_ppxConnections[m_uNumConnections - 1] = m_ppxConnections[i];
            m_ppxConnections[i] = pxTemp;
            --m_uNumConnections;
            --i;
        }
    }
}
