#include "Network/Asura_NetConnection.h"
#include "Network/Asura_NetSocket.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_MessageHeader.h"
#include "Network/Asura_InternetSimulation.h"
#include "Network/Online/Asura_Lobby.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Time_System.h"
#include "Debugging/Asura_Logfile.h"
#include "Core/Asura_Hash.h"
#include <stdarg.h>
#define ASURA_NETCONNECTION_MAX_EXPECTED_SNS 64
#define ASURA_NETCONNECTION_MAX_SIMPLEMESSAGE_LENGTH 256
#define ASURA_NTS_CHANGE_BYTE_ORDER_RETVAL(x) (x)
// data: 0x0197898C
const unsigned short g_ausReservedSN[3] = { 0x0000, 0xFEFD, 0xFDFC };
// data: 0x01BAED48
unsigned int Asura_NetConnection::s_uNumSavedClientRequests = 0;
// data: 0x01BAED4C
static bool dbg_bOutputAllReceivedMessages = false;
// data: 0x01BAED4D
static bool dbg_bOutputReliableMessages = false;
// data: 0x01BAED4E
static bool dbg_bOutputSentMessages = false;
// match: 0x010390A0
void __cdecl Asura_NetConnection::LogToFile(const char *szMessage, ...)
{
    char szBuffer[256];
    char szBuffer2[256];
    Asura_PrintfToBfr(szBuffer, "Asura_NetConnection[%d] : %s\n", sizeof(szBuffer), true,
        (m_pxMachineInfo != NULL) ? Asura_NetTransport_System::GetMachineIndexFromInfo(m_pxMachineInfo) : -1, szMessage);
    va_list list;
    va_start(list, szMessage);
    Asura_PrintfToBfr(szBuffer2, szBuffer, list, sizeof(szBuffer2), true);
    va_end(list);
    static char *dbg_szLofFileName[2] = { "logfiles\\server.txt", "logfiles\\client.txt" };
    const char *szLogfile = dbg_szLofFileName[Asura_Network::IsServer() ? 0 : 1];
    static unsigned int ls_uLastFrame = 0;
    unsigned int uCurFrame = Asura_Timers::GetFrameNumber();
    if (ls_uLastFrame != uCurFrame) {
        ls_uLastFrame = uCurFrame;
        const wchar_t *wszDateAndTime = Asura_Time_System::GetCurrentDateAndTimeString(ASURA_DATE_MINIMAL);
        static wchar_t ls_awcLastDateAndTime[128] = L"";
        if (wcscmp(wszDateAndTime, ls_awcLastDateAndTime) != 0) {
            Asura_PrintfToBfr(ls_awcLastDateAndTime, L"%s", 128, true, wszDateAndTime);
            __Asura_LogfileOutput(szLogfile, "\nframe %u: %S\n", uCurFrame, wszDateAndTime);
        } else {
            __Asura_LogfileOutput(szLogfile, "\nframe %u\n", uCurFrame);
        }
    }
    __Asura_LogfileOutput(szLogfile, szBuffer2);
    __Asura_OutputToDebugger(szBuffer2);
}
// match: 0x01039330
Asura_NetConnection::Asura_NetConnection()
{
    m_bActive = false;
}
// match: 0x010393A0
Asura_NetConnection::~Asura_NetConnection()
{
}












































// match: 0x01039400
void Asura_NetConnection::Activate(Asura_NetSocket *pxSocket, Asura_NetAddress xAddress, unsigned short uRemotePort, int iTimeOut, bool bBlocking, bool bInitiate)
{
    ASURA_ASSERT(!IsActive(), "Net connection already active");
    m_bActive = true;
    m_xAddress = xAddress;
    m_usPort = uRemotePort;
    m_pxSocket = pxSocket;
    m_eState = ASURA_CONNECTION_CONNECTING;
    m_bInitiated = bInitiate;
    m_eConnectionResult = ASURA_NETWORK_NETWORKERROR;
    m_pxMachineInfo = NULL;
    m_usSequenceNumber = 1;
    m_uLastReceiveTime = Asura_Timers::GetMSecsSinceStart();
    m_uLastKeepAliveSendTime = 0;
    m_uLastPongSendTime = 0;
    m_uReceivedSNCount = 0;
    m_uLastAckSendTime = 0;
    m_uLastResendTime = 0;
    m_uNumberOfExpectedSNs = 0;
    m_usHighestSNReceived = 0;
    m_fClosingTimer = 0.0f;
    m_pcClientRequestData = NULL;
    m_ausNBOReceivedSNs[0] = 61449;
    m_ausNBOReceivedSNs[1] = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
    bool bSuccess = true;
    if (bInitiate) {
        Asura_Network_Challenge xMessage;
        xMessage.m_uChallenge = 0;
        xMessage.m_uAdditionalDataSize = Platform_GetMessageDataSize(61450);
        const unsigned int uMsgSize = 4 + sizeof(Asura_Network_Challenge) + xMessage.m_uAdditionalDataSize;







        char *pcMsgData = new char[uMsgSize];
        if (pcMsgData != NULL) {
            unsigned short *pusMsgData = reinterpret_cast<unsigned short *>(pcMsgData); // RULE-EXCEPTION: R4, network packet header serialization into raw byte buffer
            pusMsgData[0] = 61450;
            pusMsgData[1] = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
            unsigned int uMsgPos = 4;
            Asura_Mem::Copy(pcMsgData + uMsgPos, &xMessage, sizeof(Asura_Network_Challenge));
            uMsgPos += sizeof(Asura_Network_Challenge);
            Platform_FillMessageData(61450, pcMsgData + uMsgPos);
            bSuccess = Send(pcMsgData, uMsgSize, true);
            delete[] pcMsgData;
        } else {
            bSuccess = false;
        }
    }
    if (bSuccess) {
        m_eConnectionResult = ASURA_NETWORK_SUCCESS;
    } else {
        m_eConnectionResult = ASURA_NETWORK_NETWORKERROR;
    }
}












// match: 0x010397E0
void Asura_NetConnection::Deactivate()
{
    ASURA_ASSERT(IsActive(), "Net connection deactivated when not active");
    m_xOutgoingBuffer.Reset();
    m_bActive = false;
    ClearClientRequestData();
}

// match: 0x010398B0
bool Asura_NetConnection::Accept()
{
    ASURA_ASSERT(m_eState == ASURA_CONNECTION_CONNECTING, "Already connected or closed this connection");
    if (m_eState == ASURA_CONNECTION_CONNECTING) {
        m_eState = ASURA_CONNECTION_CONNECTED;
        return SendSimple(61443, true, NULL, 0);
    } else {
        return false;
    }
}
// match: 0x01039990
bool Asura_NetConnection::Close(bool bForce, Asura_Close_Reason eReason)
{
    m_eCloseReason = eReason;
    m_eState = ASURA_CONNECTION_CLOSED;
    LogToFile("Closing connection. reason[%d].", eReason);
    if (m_eCloseReason == ASURA_CLOSE_LOCAL) {
        return SendClosed(ASURA_CLOSE_REMOTE);
    } else {
        return m_pxSocket->SendClosed(m_xAddress, m_usPort, m_eCloseReason);
    }
}
// match: 0x01039A70
bool Asura_NetConnection::HandleAccept(const char *pcMessage, int iLength)
{
    Asura_NetTransport_System::Client_ClientConnected(this, ASURA_NETWORK_SUCCESS, NULL, 0);
    return true;
}








// match: 0x01039AD0
bool Asura_NetConnection::HandleAck(const char *pcMessage, int iLength)
{
    pcMessage += 2;
    iLength -= 2;


    ASURA_ASSERT(iLength >= 0, "No SNs in ACK");
    const int iNumberOfSNs = iLength / 2;
    const unsigned short *pusMessage = reinterpret_cast<const unsigned short *>(pcMessage); // RULE-EXCEPTION: R4, network ACK payload is an array of u16 sequence numbers
    for (int i = 0; i < iNumberOfSNs; ++i) {
        m_xOutgoingBuffer.RemoveMessage(pusMessage[i]);
    }
    Asura_Network_MachineInfo *pxMachineInfo = Asura_NetTransport_System::GetMachineInfo(this);
    if (pxMachineInfo != NULL) {
        pxMachineInfo->AddAcks(iNumberOfSNs);
    }
    return true;
}




// match: 0x01039C60
bool Asura_NetConnection::HandleClose(const char *pcMessage, int iLength)
{
    pcMessage += 2;
    iLength -= 2;


    ASURA_ASSERT(iLength == sizeof(u_short), "No reason for close given");
    const unsigned short *pusReason = reinterpret_cast<const unsigned short *>(pcMessage); // RULE-EXCEPTION: R4, network close payload is a u16 reason code
    m_eCloseReason = static_cast<Asura_Close_Reason>(*pusReason);
    m_eState = ASURA_CONNECTION_CLOSED;
    LogToFile("Received close connection message. reason [%d].", m_eCloseReason);
    return true;
}
// match: 0x01039D60
bool Asura_NetConnection::HandleReject(const char *pcMessage, int iLength)
{
    if (m_eState != ASURA_CONNECTION_CONNECTING) {
        return false;
    }
    m_eState = ASURA_CONNECTION_CLOSED;
    LogToFile("Closing connection : Received a Reject connection message");
    if (!SendClosed(ASURA_CLOSE_ERROR_COMMUNICATION)) {
        return false;
    }
    pcMessage += 2;
    iLength -= 2;
    Asura_NetTransport_System::Client_ClientConnected(this, ASURA_NETWORK_REJECTED, pcMessage, iLength);
    return true;
}







// match: 0x01039E30
bool Asura_NetConnection::HandlePing(const char *pcMessage, int iLength)
{
    pcMessage += 2;
    iLength -= 2;



    ASURA_ASSERT(iLength == sizeof(unsigned int), "Incorrect message data length");
    if (iLength != sizeof(unsigned int)) {
        return false;
    }
    unsigned int uCurTime = Asura_Timers::GetMSecsSinceStart();
    if (uCurTime - m_uLastPongSendTime >= 500) {
        m_uLastPongSendTime = uCurTime;
        return SendSimple(61448, false, pcMessage, iLength);
    } else {
        return true;
    }
}






// match: 0x01039F50
bool Asura_NetConnection::HandlePong(const char *pcMessage, int iLength)
{
    pcMessage += 2;
    iLength -= 2;
    if (m_pxMachineInfo == NULL)
        return true;




    ASURA_ASSERT(iLength == sizeof(unsigned int), "Incorrect message data length");
    const unsigned int uCurTime = Asura_Timers::GetMSecsSinceStart();
    const unsigned int uPingTime = *reinterpret_cast<const unsigned int *>(pcMessage); // RULE-EXCEPTION: R4, network pong payload is a u32 timestamp
    m_pxMachineInfo->SetPing(uCurTime - uPingTime);
    return true; }
// match: 0x0103A110
// stop: relocation CRC only (2027/2027 bytes and all referents identical; ucIgnore scope / $LN label numbering)
bool Asura_NetConnection::HandleClientRequest(const char *pcMessage, int iLength)
{
    if (m_eState != ASURA_CONNECTION_CONNECTING) {
        return true;
    }
    const unsigned short usGameVer = *reinterpret_cast<const unsigned short *>(pcMessage); // RULE-EXCEPTION: R4, network packet header version field
    if (usGameVer != Asura_NetTransport_System::Project_GetVersionID()) {
        Asura_Network_ConnectionRejectedData xRejectionReason;
        xRejectionReason.m_uNBOReason = 10;
        LogToFile("Rejecting connection. Reason [ASURA_NDR_VERSION]");
        Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
        return true;
    }
    pcMessage += 2;
    iLength -= 2;
    if (Asura_Network::GetNumberOfMachines() >= Asura_Network::GetMaxNumberOfMachines()) {
        Asura_Network_ConnectionRejectedData xRejectionReason;
        xRejectionReason.m_uNBOReason = 8;
        Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
        return true;
    }
    if (iLength < static_cast<int>(sizeof(Asura_Network_ConnectData))) {
        Asura_Network_ConnectionRejectedData xRejectionReason;
        xRejectionReason.m_uNBOReason = 10;
        LogToFile("Rejecting connection. Reason[ASURA_NDR_VERSION]");
        Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
        return true;
    }
    const Asura_Network_ConnectData *pxConnectData = reinterpret_cast<const Asura_Network_ConnectData *>(pcMessage); // RULE-EXCEPTION: R4, network connect data payload
    LogToFile("Received a connection request from client");
    unsigned int uExtraConnectDataSize = Asura_NetTransport_System::Project_GetExtraConnectDataSize();
    if (iLength < static_cast<int>(sizeof(Asura_Network_ConnectData) + uExtraConnectDataSize)) {
        Asura_Network_ConnectionRejectedData xRejectionReason;
        xRejectionReason.m_uNBOReason = 10;
        LogToFile("Rejecting connection. Reason [ASURA_NDR_VERSION]");
        Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
        return true;
    }
    const unsigned short usGameVersion = pxConnectData->m_usNBOGameVersion;
    if (usGameVersion != Asura_NetTransport_System::Project_GetVersionID()) {
        Asura_Network_ConnectionRejectedData xRejectionReason;
        xRejectionReason.m_uNBOReason = 10;
        LogToFile("Rejecting connection. Reason [ASURA_NDR_VERSION]");
        Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
        return true;
    }
    const unsigned short usNumPlayers = pxConnectData->m_usNBONumPlayers;
    if (usNumPlayers > Asura_NetTransport_System::GetMaxPlayersPerMachine()) {






























        ASURA_ASSERT(false, "too many players in connect request. Need to call Asura_NetTransport_System::SetMaxPlayersPerMachine()?");
        Asura_Network_ConnectionRejectedData xRejectionReason;
        xRejectionReason.m_uNBOReason = 10;
        LogToFile("Rejecting connection. Reason [ASURA_NDR_VERSION]");
        Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
        return true;
    }
    const unsigned int uNumPlayersIfAccepted = Asura_Network::GetNumberOfPlayers() + usNumPlayers;
    if (uNumPlayersIfAccepted > Asura_Network::GetMaxNumberOfPlayers()) {
        Asura_Network_ConnectionRejectedData xRejectionReason;
        xRejectionReason.m_uNBOReason = 8;
        LogToFile("Rejecting connection. Reason [ASURA_NDR_SERVERFULL]");
        Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
        return true;
    }
    const unsigned int uPasswordHash = pxConnectData->m_uNBOPasswordHash;
    if (Asura_NetTransport_System::GetPasswordHash() != 0) {
        if (uPasswordHash != Asura_NetTransport_System::GetPasswordHash()) {
            Asura_Network_ConnectionRejectedData xRejectionReason;
            xRejectionReason.m_uNBOReason = 9;
            LogToFile("Rejecting connection. Reason [ASURA_NDR_PASSWORD]");
            Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
            return true;
        }
    }
    const unsigned int uCurHash = Asura_GetHashID_Binary(&Asura_NetTransport_System::s_auServerChallenge[0], sizeof(unsigned int));
    const unsigned int uChallengeResponse = pxConnectData->m_uNBOChallengeResponse;
    if (uCurHash != uChallengeResponse) {
        const unsigned int uPrevHash = Asura_GetHashID_Binary(&Asura_NetTransport_System::s_auServerChallenge[1], sizeof(unsigned int));
        if (uPrevHash != uChallengeResponse) {
            Asura_Network_ConnectionRejectedData xRejectionReason;
            xRejectionReason.m_uNBOReason = 14;
            LogToFile("Rejecting connection. Reason [ASURA_NDR_WRONG_CHALLENGE_RESPONSE]");
            Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
            return true;
        }
    }
    unsigned int uProjectRejectionReason;
    const void *pExtraConnectData = pxConnectData + 1;
    if (!Asura_NetTransport_System::Project_CheckExtraConnectData(pExtraConnectData, uProjectRejectionReason)) {
        Asura_Network_ConnectionRejectedData xRejectionReason;
        xRejectionReason.m_uNBOReason = uProjectRejectionReason;
        LogToFile("Rejecting connection. Reason [%d]", uProjectRejectionReason);
        Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
        return true;
    }
    Platform_ProcessMessageData(61442, reinterpret_cast<const char *>(pxConnectData) + sizeof(Asura_Network_ConnectData) + pxConnectData->m_uNBOExtraDataSize); // RULE-EXCEPTION: R4, extra platform data follows connect data in packet buffer
    if (Platform_HandlesClientRequests()) {
        if (s_uNumSavedClientRequests < 16) {





























            ASURA_ASSERT(!m_pcClientRequestData, "There is already some saved message data... I'm about to blat it!");
            ClearClientRequestData();
            m_pcClientRequestData = new char[iLength];
            Asura_Mem::Copy(m_pcClientRequestData, pcMessage, iLength);
            ++s_uNumSavedClientRequests;
            return true;
        } else {
            Asura_Network_ConnectionRejectedData xRejectionReason;
            xRejectionReason.m_uNBOReason = 11;
            LogToFile("Rejecting connection. Reason [%d]", 11);
            Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
            return true;
        }
    }
    if (Asura_Lobby_System::IsInitialised()) {
        Asura_Lobby_GameConnectData xLobbyData = pxConnectData->m_xNBOLobbyData;
        xLobbyData.ChangeByteOrder();
        if (!Asura_Lobby_System::PlayerIsInLobby(xLobbyData)) {
            Asura_Network_ConnectionRejectedData xRejectionReason;
            xRejectionReason.m_uNBOReason = 21;
            LogToFile("Rejecting connection. Reason [%d]", 21);
            Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
            return true;
        }
    }
    const char *szAddress = Asura_NetTransport_System::GetStringFromAddress(m_xAddress, m_usPort);
    int iLatency = 1;
    if (Accept()) {
        Asura_NetTransport_System::ProcessMachineConnection(this, pxConnectData, iLatency, pExtraConnectData);
        LogToFile("connection from %s accepted", szAddress);
        __Asura_OutputToDebugger("connection from %s accepted.\n", szAddress, 0);
    } else {
        LogToFile("connection from %s failed", szAddress);
        __Asura_OutputToDebugger("connection from %s failed.\n", szAddress, 0);
    }
    return true;
}


















// match: 0x0103AC90
bool Asura_NetConnection::HandleChallengeResponse(const char *pcMessage, int iLength)
{
    pcMessage += 2;
    iLength -= 2;
    const Asura_Network_Challenge *pxResponse = reinterpret_cast<const Asura_Network_Challenge *>(pcMessage); // RULE-EXCEPTION: R4, network challenge response payload
    Platform_ProcessMessageData(61451, pxResponse + 1);
    Asura_NetTransport_System::s_auServerChallenge[0] = pxResponse->m_uChallenge;
    const unsigned int uPlatformDataSize = Platform_GetMessageDataSize(61442);
    const unsigned int uMessageSize = 4 + Asura_NetTransport_System::GetSizeOfConnectData() + uPlatformDataSize;








    char *pcMsgData = new char[uMessageSize];
    if (pcMsgData != NULL) {
        unsigned short *pusMsgData = reinterpret_cast<unsigned short *>(pcMsgData); // RULE-EXCEPTION: R4, network packet header
        pusMsgData[0] = 61442;
        pusMsgData[1] = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
        char *pcMsgPointer = pcMsgData + 4;
        Asura_NetTransport_System::FillOutConnectData(pcMsgPointer);
        Asura_Network_ConnectData *pxUserConnectData = reinterpret_cast<Asura_Network_ConnectData *>(pcMsgPointer); // RULE-EXCEPTION: R4, network connect data payload
        pxUserConnectData->m_uExtraPlatformDataSize = Platform_GetMessageDataSize(61442);
        Platform_FillMessageData(61442, pcMsgPointer + sizeof(Asura_Network_ConnectData) + pxUserConnectData->m_uNBOExtraDataSize);
        const bool bSuccess = Send(pcMsgData, uMessageSize, true);










        ASURA_ASSERT(bSuccess, "Connection request message failed.");
        delete[] pcMsgData;
    }
    return true;
}
// match: 0x0103AEA0
bool Asura_NetConnection::HandleNetSimSettings(const char *pcMessage, int iLength)
{

    ASURA_ASSERT(!Asura_Network::IsServer(), "shouldn't receive net sim settings on server");
    if (Asura_Network::IsServer()) {
        return true;
    }
    pcMessage += 2;
    iLength -= 2;
    if (iLength == sizeof(Asura_NetSim_Settings)) {
        const Asura_NetSim_Settings *pxSettings = reinterpret_cast<const Asura_NetSim_Settings *>(pcMessage); // RULE-EXCEPTION: R4, network sim settings payload
        Asura_NetSim_Settings xSettingsCopy = *pxSettings;
        if (xSettingsCopy.m_uLatencyMean != 0) {
            Asura_InternetSimulation::SetEnabled(true);
            Asura_InternetSimulation::SetSettings(xSettingsCopy);
        } else {
            Asura_InternetSimulation::SetEnabled(false);
        }
    }
    return true;
}














// match: 0x0103B020
// stop: relocation CRC only (1244/1244 bytes and all referents identical; ucIgnore scope / $LN label numbering)
bool Asura_NetConnection::HandleMessage(const char *pcMessage, int iLength)
{
    ASURA_ASSERT(iLength >= 6, "No data in message");
    if (iLength < 6) {
        return true;
    }
    const unsigned short usSequenceNumber = *reinterpret_cast<const unsigned short *>(pcMessage); // RULE-EXCEPTION: R4, network packet sequence number
    const unsigned short usMessageID = *reinterpret_cast<const unsigned short *>(pcMessage + 4); // RULE-EXCEPTION: R4, network packet message ID
    bool bReliable = (usSequenceNumber != 0);
    if (dbg_bOutputAllReceivedMessages) {
        LogMessage(usMessageID, usSequenceNumber, ANTSCON_RECEIVED);
        __Asura_OutputToDebugger("\n", usSequenceNumber);
    }
    if (bReliable) {
        if (dbg_bOutputReliableMessages && !dbg_bOutputAllReceivedMessages) {
            LogMessage(usMessageID, usSequenceNumber, ANTSCON_RECEIVED);
        }
        if (RegisterSequenceNumber(usSequenceNumber)) {
            if (dbg_bOutputReliableMessages) {
                __Asura_OutputToDebugger("...duplicate rejected\n", usSequenceNumber);
            }
            if (usMessageID == 61450) {
                const unsigned int uMaxIdleTimeMSecs = 10000;
                if (GetIdleTime() > uMaxIdleTimeMSecs) {
                    Asura_Network_ConnectionRejectedData xRejectionReason;
                    xRejectionReason.m_uNBOReason = 15;
                    LogToFile("Rejecting connection. Duplicate connection request after 10 seconds inactivity. ");
                    Reject(reinterpret_cast<const char *>(&xRejectionReason), sizeof(Asura_Network_ConnectionRejectedData)); // RULE-EXCEPTION: R4, network rejection payload
                }
            }
            return true;
        }
        if (dbg_bOutputReliableMessages) {
            __Asura_OutputToDebugger("...accepted\n", usSequenceNumber);
        }
    }
    m_uLastReceiveTime = Asura_Timers::GetMSecsSinceStart();
    pcMessage += 4;
    iLength -= 4;
    if (usMessageID < 61440) {
        const Asura_MessageHeader *pxHeader = reinterpret_cast<const Asura_MessageHeader *>(pcMessage); // RULE-EXCEPTION: R4, network message header payload
        const int iMessageSize = pxHeader->GetDataSize() + sizeof(Asura_MessageHeader);































        ASURA_ASSERT(iMessageSize == iLength, "data sizes do not match");
        if (iMessageSize != iLength) {
            return false;
        }
        if (Asura_Network::IsReadyForMessages() || pxHeader->m_usMsgID == 157 || bReliable) {
            Asura_Network::AddMessageToQueue(pxHeader, pcMessage + sizeof(Asura_MessageHeader), bReliable);
        }
    } else {
        pcMessage += 2;
        iLength -= 2;
        switch (usMessageID) {
        case 61440:
        case 61441:
            LogToFile("ignoring enum hosts or reply message for active connection");
            return true;
        case 61442:
            return HandleClientRequest(pcMessage, iLength);
        case 61443:
            return HandleAccept(pcMessage, iLength);
        case 61444:
            return HandleReject(pcMessage, iLength);
        case 61445:
            return HandleClose(pcMessage, iLength);
        case 61446:
            return true;
        case 61447:
            return HandlePing(pcMessage, iLength);
        case 61448:
            return HandlePong(pcMessage, iLength);
        case 61449:
            return HandleAck(pcMessage, iLength);
        case 61450:
            return true;
        case 61451:
            return HandleChallengeResponse(pcMessage, iLength);
        case 61452:
            return HandleNetSimSettings(pcMessage, iLength);
        default:
            if (!Asura_NetTransport_System::HandleMessage(m_xAddress, m_usPort, pcMessage - 2, iLength + 2)) {











                ASURA_ASSERTF(0, "Unrecognised message ID: %u", usMessageID);
                return false;
            }
            return true;
        }
    }
    return true;
}
// match: 0x0103B680
bool Asura_NetConnection::Ping()
{
    const unsigned int uCurrentTime = Asura_Timers::GetMSecsSinceStart();
    return SendSimple(61447, false, reinterpret_cast<const char *>(&uCurrentTime), sizeof(unsigned int)); // RULE-EXCEPTION: R4, network ping payload
}

// match: 0x0103B730
bool Asura_NetConnection::RegisterSequenceNumber(unsigned short usSequenceNumber)
{
    m_ausNBOReceivedSNs[m_uReceivedSNCount + 2] = usSequenceNumber;
    ++m_uReceivedSNCount;
    if (m_uReceivedSNCount == 32) {
        SendAck();
    }
    if (usSequenceNumber == m_usHighestSNReceived) {
        return true;
    }
    bool bDuplicate = true;
    if (usSequenceNumber > m_usHighestSNReceived) {
        unsigned int uNumToAdd = usSequenceNumber - m_usHighestSNReceived;
        if (m_uNumberOfExpectedSNs + uNumToAdd > ASURA_NETCONNECTION_MAX_EXPECTED_SNS) {
            LogToFile("Closing connection. Reason ASURA_NETCONNECTION_MAX_EXPECTED_SNS [%d - %d - %d]",
                m_uNumberOfExpectedSNs, m_uNumberOfExpectedSNs + uNumToAdd, ASURA_NETCONNECTION_MAX_EXPECTED_SNS);
            m_eState = ASURA_CONNECTION_CLOSED;
            return true;
        }
        for (unsigned short us = static_cast<unsigned short>(m_usHighestSNReceived + 1); us < usSequenceNumber; ++us) {
            m_ausExpectedSNs[m_uNumberOfExpectedSNs] = us;
            ++m_uNumberOfExpectedSNs;
        }

















        ASURA_ASSERT(m_uNumberOfExpectedSNs <= ASURA_NETCONNECTION_MAX_EXPECTED_SNS, "buffer overflow");
        m_usHighestSNReceived = usSequenceNumber;
        bDuplicate = false;
    } else {
        for (unsigned int u = 0; u < m_uNumberOfExpectedSNs; ++u) {
            if (m_ausExpectedSNs[u] == usSequenceNumber) {
                --m_uNumberOfExpectedSNs;
                m_ausExpectedSNs[u] = m_ausExpectedSNs[m_uNumberOfExpectedSNs];
                m_ausExpectedSNs[m_uNumberOfExpectedSNs] = 0;
                bDuplicate = false;
                break;
            }
        }
    }
    return bDuplicate;
}
// match: 0x0103BA30
bool Asura_NetConnection::Reset()
{
    return true;
}
// match: 0x0103BA70
void Asura_NetConnection::Reject(const char *pcMessage, int iLength)
{
    SendSimple(61444, false, pcMessage, iLength);
    Close(true, ASURA_CLOSE_LOCAL);
}






// match: 0x0103BAF0
// stop: relocation CRC only (1239/1239 bytes and all referents identical; ucIgnore scope / $LN label numbering)
bool Asura_NetConnection::Send(const void *pvMessage, int iLength, bool bReliable)
{
    bool bSuccess = false;

    ASURA_ASSERT(pvMessage, "No message.");
    ASURA_ASSERT(iLength >= 0, "Zero or negative size message.");
    if (pvMessage == NULL || iLength < 0)
        return false;




        char *pcFullMessage = new char[iLength + 4];
        ASURA_ASSERT(pcFullMessage, "Failed to allocate message buffer");
        if (pcFullMessage == NULL) {
            if (bReliable) {
                LogToFile("Out of memory for reliable message storage.");
                Close(false, ASURA_CLOSE_ERROR_BUFFERFULL);
            }
            return false;
        }
        unsigned short *pusSequenceNumber = reinterpret_cast<unsigned short *>(pcFullMessage); // RULE-EXCEPTION: R4, packet sequence number header
        unsigned short *pusChecksum = reinterpret_cast<unsigned short *>(pcFullMessage + 2); // RULE-EXCEPTION: R4, packet checksum header
        *pusChecksum = static_cast<unsigned short>(Asura_NetTransport_System::ComputeChecksum(pvMessage, iLength));
        if (bReliable) {
            *pusSequenceNumber = GetNextValidSequenceNumber();
            if (!m_xOutgoingBuffer.AddMessage(Asura_Timers::GetMSecsSinceStart(), pcFullMessage, iLength + 4)) {
                delete[] pcFullMessage;
                LogToFile("Connection closed due to outgoing buffer overflow");
                Close(false, ASURA_CLOSE_ERROR_BUFFERFULL);
                return false;
            }
        } else {
            *pusSequenceNumber = 0;
        }
        Asura_Mem::Copy(pcFullMessage + 4, pvMessage, iLength);
        if (!m_pxSocket->Send(m_xAddress, m_usPort, pcFullMessage, iLength + 4, true)) {
            if (!bReliable)
                delete[] pcFullMessage;

            int iLastError = m_pxSocket->API_GetLastError();
            switch (iLastError) {
            case 10054:
                return Reset();
            case 10065:
                LogToFile("Host unreachable");
                return Close(true, ASURA_CLOSE_ERROR_HOSTUNREACHABLE);
            case 10040:
                LogToFile("Message too large.");























                ASURA_ASSERT(0, "Asura_NetConection : Message too large.");
                return Close(false, ASURA_CLOSE_ERROR_MESSAGETOOLARGE);
            case 10055:
                break;
            case 0:
                LogToFile("Unhandled error 0 from send, ignoring.");
                break;
            default:



                ASURA_ASSERTF(false, "unhandled error from send (%d)", iLastError);
                return Close(true, ASURA_CLOSE_ERROR_SOCKETERROR);
            }
            return false;
        } else {
            if (dbg_bOutputSentMessages) {
                unsigned short usMessageID = *static_cast<const unsigned short *>(pvMessage);
                LogMessage(usMessageID, *pusSequenceNumber, ANTSCON_SENT);
            }
            Asura_Network_MachineInfo *pxMachineInfo = Asura_NetTransport_System::GetMachineInfo(this);
            if (pxMachineInfo != NULL) {
                pxMachineInfo->AddSentBytes(iLength + 4);
            }
            bSuccess = true;
        }
        if (!bReliable) {
            delete[] pcFullMessage;
        }

    return bSuccess;
}
// match: 0x0103C1A0
unsigned short Asura_NetConnection::GetNextValidSequenceNumber()
{
    bool bValid = false;
    while (!bValid) {
        if (m_usSequenceNumber == 65535) {
            m_usSequenceNumber = 0;
        }
        ++m_usSequenceNumber;
        bValid = true;
        for (unsigned int uReservedNumber = 0; uReservedNumber < 3; ++uReservedNumber) {
            if (g_ausReservedSN[uReservedNumber] == m_usSequenceNumber) {
                bValid = false;
            }
        }
    }
    return m_usSequenceNumber;
}















// match: 0x0103C280
bool Asura_NetConnection::SendSimple(unsigned short usID, bool bReliable, const char *pcData, int iLength)
{
    if (pcData == NULL || iLength == 0) {
        return Send(&usID, sizeof(unsigned short), bReliable);
    } else {





        ASURA_ASSERT(iLength + 4 <= int(ASURA_NETCONNECTION_MAX_SIMPLEMESSAGE_LENGTH), "Simple message buffer overflow.");
        if (iLength + 4 > ASURA_NETCONNECTION_MAX_SIMPLEMESSAGE_LENGTH) {
            return false;
        }
        unsigned short ausMessageData[ASURA_NETCONNECTION_MAX_SIMPLEMESSAGE_LENGTH / 2];
        unsigned short *pusMessageData = ausMessageData;
        *pusMessageData++ = usID;
        *pusMessageData++ = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
        Asura_Mem::Copy(&ausMessageData[2], pcData, iLength);
        const bool bSuccess = Send(ausMessageData, iLength + 4, bReliable);
        return bSuccess;
    }
}

// match: 0x0103C480
bool Asura_NetConnection::SendAck()
{
    bool bSuccess = true;
    if (m_uReceivedSNCount != 0) {
        for (unsigned int u = 0; u < m_uReceivedSNCount; ++u) {




            ASURA_ASSERT(ASURA_NTS_CHANGE_BYTE_ORDER_RETVAL(m_ausNBOReceivedSNs[u + 2]), "Invalid serial number.");
        }
        bSuccess = Send(m_ausNBOReceivedSNs, (m_uReceivedSNCount + 2) * sizeof(unsigned short), false);
        m_uReceivedSNCount = 0;
    }
    return bSuccess;
}
// match: 0x0103C5C0
bool Asura_NetConnection::SendKeepAlive()
{
    return SendSimple(61446, false, NULL, 0);
}
// match: 0x0103C620
bool Asura_NetConnection::SendClosed(Asura_Close_Reason eCloseReason)
{
    Platform_CloseConnection();
    LogToFile("Sending close message. reason [%d]", eCloseReason);
    const unsigned short usCloseReason = static_cast<unsigned short>(eCloseReason);
    return SendSimple(61445, false, reinterpret_cast<const char *>(&usCloseReason), sizeof(unsigned short)); // RULE-EXCEPTION: R4, network close reason payload
}
// match: 0x0103C6F0
bool Asura_NetConnection::SendRetries()
{
    bool bSuccess = true;
    unsigned int uCurrentTime = Asura_Timers::GetMSecsSinceStart();
    for (unsigned int u = 0; u < m_xOutgoingBuffer.GetNumberOfEntries(); ++u) {
        const Asura_Network_Buffer_Entry *pxEntry = m_xOutgoingBuffer.GetMessage(u);
        if (uCurrentTime - pxEntry->GetSendTime() > 500) {
            bSuccess &= m_pxSocket->Send(m_xAddress, m_usPort, pxEntry->GetBuffer(), pxEntry->GetBufferSize(), true);
            if (bSuccess) {
                Asura_Network_MachineInfo *pxMachineInfo = Asura_NetTransport_System::GetMachineInfo(this);
                if (pxMachineInfo != NULL) {
                    pxMachineInfo->AddSentBytes(pxEntry->GetBufferSize());
                    pxMachineInfo->IncrementNumRetries();
                }
                if (dbg_bOutputSentMessages) {
                    const unsigned short usSequenceNumber = *reinterpret_cast<const unsigned short *>(pxEntry->GetBuffer()); // RULE-EXCEPTION: R4, packet sequence number
                    const unsigned short usMessageID = *reinterpret_cast<const unsigned short *>(pxEntry->GetBuffer() + 4); // RULE-EXCEPTION: R4, packet message ID
                    LogMessage(usMessageID, usSequenceNumber, ANTSCON_RETRY);
                }
            }
        }
    }
    return bSuccess;
}















// match: 0x0103CA00
bool Asura_NetConnection::SetClosed(float fTime)
{
    ASURA_ASSERT(GetState() == ASURA_CONNECTION_CONNECTED, "connection not connected, but SetClosed() called");
    m_eState = ASURA_CONNECTION_CLOSING;
    m_fClosingTimer = fTime;
    return true;
}
// match: 0x0103CB10
unsigned int Asura_NetConnection::GetIdleTime() const
{
    unsigned int uCurrentTime = Asura_Timers::GetMSecsSinceStart();
    return uCurrentTime - m_uLastReceiveTime;
}
// match: 0x0103CB70
bool Asura_NetConnection::HasTimedOut() const
{
    return Asura_NetTransport_System::CanConnectionsTimeOut() && (GetIdleTime() > Asura_NetTransport_System::GetConnectionsTimeOutLimit());
}


// match: 0x0103CC00
bool Asura_NetConnection::Update()
{
    ASURA_ASSERT(IsActive(), "Net connection being used when not active");
    unsigned int uCurrentTime = Asura_Timers::GetMSecsSinceStart();
    if (HasTimedOut()) {
        LogToFile("Connection Timed Out [%d secs / %d secs]", GetIdleTime() / 1000, Asura_NetTransport_System::GetConnectionsTimeOutLimit() / 1000);
        if (!m_bInitiated) {
            LogToFile("Closing connection : not initiated");
            m_eCloseReason = ASURA_CLOSE_ERROR_COMMUNICATION;
            Asura_NetTransport_System::Server_ClientDisconnected(this);
        }
        Close(false, ASURA_CLOSE_ERROR_COMMUNICATION);
    }
    if (uCurrentTime - m_uLastKeepAliveSendTime > 1000) {
        SendKeepAlive();
        m_uLastKeepAliveSendTime = uCurrentTime;
    }
    if (uCurrentTime - m_uLastAckSendTime > 250) {
        SendAck();
        m_uLastAckSendTime = uCurrentTime;
    }
    if (uCurrentTime - m_uLastResendTime > 500) {
        SendRetries();
        m_uLastResendTime = uCurrentTime;
    }
    if (m_eState == ASURA_CONNECTION_CLOSING) {
        m_fClosingTimer -= Asura_Timers::GetFrameTime();
        if (m_fClosingTimer <= 0.0f) {
            Close(true, ASURA_CLOSE_LOCAL);
        }
    }
    return true;
}
// match: 0x0103CE50
void Asura_NetConnection::CheckBufferIntegrity()
{
    m_xOutgoingBuffer.CheckIntegrity();
}
// match: 0x0103CEB0
void Asura_NetConnection::LogMessage(unsigned short usMessageID, unsigned short usSN, Asura_NetConnection::MsgLogType eType)
{
    const char *szType;
    switch (eType) {
    case ANTSCON_SENT:
        szType = "sent";
        break;
    case ANTSCON_RECEIVED:
        szType = "received";
        break;
    case ANTSCON_RETRY:
        szType = "retry send";
        break;
    default:
        szType = "";
        break;
    }
    const char *szDesc = NULL;
    if (!Asura_NetTransport_System::GetMsgIDDesc(usMessageID, &szDesc)) {
        Asura_Network::GetMsgIDDesc(usMessageID, &szDesc);
    }
    if (szDesc != NULL) {
        __Asura_OutputToDebugger("SN %u, ID %s (0x%x) %s\n", usSN, szDesc, usMessageID, szType);
    } else {
        __Asura_OutputToDebugger("SN %u, ID %u (0x%x) %s\n", usSN, usMessageID, usMessageID, szType);
    }
}
// match: 0x0103D020
void Asura_NetConnection::ClearClientRequestData()
{
    if (m_pcClientRequestData != NULL) {
        delete[] m_pcClientRequestData;
        m_pcClientRequestData = NULL;
        --s_uNumSavedClientRequests;
    }
}
