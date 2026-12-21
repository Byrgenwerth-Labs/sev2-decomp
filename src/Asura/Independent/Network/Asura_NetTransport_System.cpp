#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_NetSocket.h"
#include "Network/Asura_NetConnection.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_ReliableSocket.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_MessageHeader.h"
#include "Network/Asura_InternetSimulation.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Online/Asura_Lobby.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_CommandLine.h"
#include "Debugging/Asura_LogFile.h"
#include "Debugging/Asura_DebugText.h"
#include "Core/Asura_Handle.h"
#include "Network/Asura_Guid.h"
#include "Interface/Asura_CommandConsole.h"

#define ASURA_NETTRANSPORT_BUFFER_SIZE_LIMIT 16384
#define ASURA_NETWORK_BUFFER_MAX_MESSAGES 128
#define ASURA_NETTRANSPORT_SYSTEM_BUFFERSIZE 2048

// data: 0x0197F9F0
static const float fTIME_BETWEEN_BANDWIDTH_CALCULATIONS = 5.0f;
// data: 0x01A2F2F8
static unsigned int dbg_uPingInterval = 2000;
// data: 0x01A2F2FC
static float dbg_fEnumHostsRefreshTime = 1.5f;
// data: 0x01A2F300
static float dbg_fEnumHostsExpiryTime = 2.0f;
// data: 0x01A2F304
static float dbg_fOutgoingBufferStateUsageThreshold = 0.5f;
// data: 0x01BCDB38
static int g_aiBuffer[512];
// data: 0x01A2F314
static char *g_pcBufferPtr = reinterpret_cast<char *>(g_aiBuffer); // RULE-EXCEPTION: R4, wire packet buffer cast
// data: 0x01BCE38C
static bool g_bDisplayStats = false;
// data: 0x01A2F308
bool Asura_NetTransport_System::s_bSocketCreatedByANTS = true;
// data: 0x01A2F30C
unsigned int Asura_NetTransport_System::s_uNetConnectionTimeOut = 20000;
// data: 0x01A2F310
unsigned int Asura_NetTransport_System::s_uMaxPlayersPerMachine = 1;
// data: 0x01BCE338
Asura_NetAddress Asura_NetTransport_System::s_xAddressToConnectTo;
// data: 0x01BCE348
float Asura_NetTransport_System::s_fLastSessionRequestBroadcastTime = 0.0f;
// data: 0x01BCE34C
Asura_Network_SessionInfo **Asura_NetTransport_System::s_ppxSessionsStorage = NULL;
// data: 0x01BCE350
Asura_Network_LatencyData *Asura_NetTransport_System::s_pxLatencyDataScratch = NULL;
// data: 0x01BCE354
unsigned int Asura_NetTransport_System::s_uLastLatencySendMachine = 0;
// data: 0x01BCE358
unsigned int Asura_NetTransport_System::s_uLastLatencySendTime = 0;
// data: 0x01BCE35C
unsigned int Asura_NetTransport_System::s_uServerChallengeTime = 0;
// data: 0x01BCE360
unsigned int Asura_NetTransport_System::s_auServerChallenge[2] = { 0, 0 };
// data: 0x01BCE368
unsigned int Asura_NetTransport_System::s_uDirectReceiveBytes = 0;
// data: 0x01BCE36C
unsigned int Asura_NetTransport_System::s_uDirectSendBytes = 0;
// data: 0x01BCE370
unsigned int Asura_NetTransport_System::s_uPeakReceiveBPS = 0;
// data: 0x01BCE374
unsigned int Asura_NetTransport_System::s_uPeakSendBPS = 0;
// data: 0x01BCE378
unsigned int Asura_NetTransport_System::s_uReceiveBPS = 0;
// data: 0x01BCE37C
unsigned int Asura_NetTransport_System::s_uSendBPS = 0;
// data: 0x01BCE380
unsigned int Asura_NetTransport_System::s_uServerSessionID = 0;
// data: 0x01BCE384
float Asura_NetTransport_System::s_fTimeOfLastBandwidthCalculation = 0.0f;
// data: 0x01BCE388
unsigned int Asura_NetTransport_System::s_uNumberOfActiveSessions = 0;
// data: 0x01BCE38D
bool Asura_NetTransport_System::s_bDoConnectionTimeouts = false;
// data: 0x01BCE38E
bool Asura_NetTransport_System::s_bServerReportingOn = false;
// data: 0x01BCE38F
bool Asura_NetTransport_System::s_bPortSetExternally = false;
// data: 0x01BCE390
unsigned int Asura_NetTransport_System::s_uInitialiseCount = 0;
// data: 0x01BCE394
Asura_NetSocket *Asura_NetTransport_System::s_pxSocket = NULL;
// data: 0x01BCE398
unsigned short Asura_NetTransport_System::s_usPort = 0;
// data: 0x01BCE39C
unsigned short Asura_NetTransport_System::s_usServerPort = 0;

// data: 0x01BCE3F4
float Asura_NetTransport_System::s_fTimeBetweenBandwidthCalculations = fTIME_BETWEEN_BANDWIDTH_CALCULATIONS;

// data: 0x01BCE3A0
int Asura_NetTransport_System::s_iNetAdapter = 0;
// data: 0x01BCE3A4
unsigned int Asura_NetTransport_System::s_uPasswordHash = 0;
// data: 0x01BCE3A8
unsigned char *Asura_NetTransport_System::s_pucSessionData = NULL;
// data: 0x01BCE3AC
unsigned int Asura_NetTransport_System::s_uSessionDataSize = 0;
// data: 0x01BCE3B0
Asura_Network_MachineInfo *Asura_NetTransport_System::s_pxMachineInfo = NULL;
// data: 0x01BCE3B4
unsigned int Asura_NetTransport_System::s_uMaxNumberOfMachines = 0;
// data: 0x01BCE3B8
Asura_NetTransport_System::ClientConnectionState Asura_NetTransport_System::s_eClientConnectionState = Asura_NetTransport_System::CCS_NotConnected;
// data: 0x01BCE3BC
int Asura_NetTransport_System::s_iPacketHeaderSize = 0;































// match: 0x010692D0
Asura_Network_Buffer::Asura_Network_Buffer() : m_pxIndexTree(new Asura_HashTree), m_uNumberOfMessages(0u), m_uTotalMessageSize(0u)
{
    m_fCurrentBufferUsage = 0.0f;
    m_fPeakBufferUsage = 0.0f;
} // pdbx: the closing brace's line entry is line 153
// match: 0x010694C0
Asura_Network_Buffer::~Asura_Network_Buffer()
{
    Reset();
    delete m_pxIndexTree;
} // pdbx: the closing brace's line entry is line 159


// match: 0x01069890
void Asura_Network_Buffer::Reset()
{
    m_pxIndexTree->Reset();
    for (unsigned int u = 0; u < m_uNumberOfMessages; ++u) {

        ASURA_ASSERT(m_axMessageBuffer[u].IsValid(), "Missing message data");
        m_axMessageBuffer[u].DeleteBuffer();
        m_axMessageBuffer[u].RemoveEntry();
    }
    m_uNumberOfMessages = 0u;
    m_uTotalMessageSize = 0u;
    m_fCurrentBufferUsage = 0.0f;
    m_fPeakBufferUsage = 0.0f;
} // pdbx: the closing brace's line entry is line 175
// match: 0x01069BF0
// stop: incomplete: unrec float check and buffer entry field stores in AddMessage
bool Asura_Network_Buffer::AddMessage(unsigned int uSendTime, char *pcMessage, unsigned int uMessageLength)
{
    // pdbx: partial lift (8 of 206 instructions unrecognised)
    unsigned short usSN;
    int iIndex;
    static unsigned char ucIgnore;
    ASURA_ASSERT(pcMessage && uMessageLength, "No message.");
    if (pcMessage != NULL) {
        if (uMessageLength == 0u) {
            return false;
        }
        ASURA_ASSERT(m_uTotalMessageSize + uMessageLength <= ASURA_NETTRANSPORT_BUFFER_SIZE_LIMIT, "outgoing network buffer overflow");
        if (m_uTotalMessageSize + uMessageLength > 16384u) {
            __Asura_OutputToDebugger("outgoing buffer: out of memory ( %u + %u > %u )\n", m_uTotalMessageSize, uMessageLength, 16384);
            PrintContentsToDebugger();
            return false;
        }
        // unrec +0x0146: fxch st(1)
        // unrec +0x0148: fcompi st(1)
        // unrec +0x014A: fstp st(0)
        // unrec +0x014C: jbe 0x1069d4f
        __Asura_OutputToDebugger("outgoing buffer: message is dangerously large ( %d ) could cause client disconnection. Consider increasing ASURA_NETTRANSPORT_BUFFER_SIZE_LIMIT.\n", uMessageLength);
        ASURA_ASSERT(m_uNumberOfMessages < ASURA_NETWORK_BUFFER_MAX_MESSAGES, "Too many messages");
        if (m_uNumberOfMessages >= 128u) {




            __Asura_OutputToDebugger("outgoing buffer: too many messages\n");
            return false;
        }

        usSN = *pcMessage;

        if (m_pxIndexTree->FindNodeIndexByHash(usSN, true, iIndex)) {

            ASURA_ASSERT(0, "Message already exists in buffer");
            return false;
        }
        ASURA_ASSERT(iIndex >= 0 && iIndex < int(ASURA_NETWORK_BUFFER_MAX_MESSAGES), "Index out of range");
        // unrec +0x02AE: mov dword ptr [ecx + eax + 4], edx
        // unrec +0x02BE: mov dword ptr [ecx + eax + 8], edx
        // unrec +0x02CE: mov dword ptr [ecx + eax + 0xc], edx

        // unrec +0x02E1: mov word ptr [ecx + eax + 0x10], dx

        m_uNumberOfMessages = m_uNumberOfMessages + 1;
        m_uTotalMessageSize = m_uTotalMessageSize + uMessageLength;

        CalculateBufferUsage();

    }
    return true;
} // pdbx: the closing brace's line entry is line 243













// match: 0x0106A3D0
void Asura_Network_Buffer::RemoveMessage(unsigned short usSN)
{
    int iIndex = -1;
    if (!m_pxIndexTree->DeleteNodeByHash(usSN, iIndex)) {
        return;
    }
    m_uNumberOfMessages--;
    m_uTotalMessageSize -= m_axMessageBuffer[iIndex].m_uBufferSize;
    m_axMessageBuffer[iIndex].DeleteBuffer();
    m_axMessageBuffer[iIndex] = m_axMessageBuffer[m_uNumberOfMessages];
    m_axMessageBuffer[m_uNumberOfMessages].RemoveEntry();
    CalculateBufferUsage();
} // pdbx: the closing brace's line entry is line 261














// match: 0x0106A8D0
const Asura_Network_Buffer_Entry *Asura_Network_Buffer::GetMessageA(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < m_uNumberOfMessages, "Index out of range.");
    if (uIndex >= m_uNumberOfMessages) {
        return NULL;
    }

    ASURA_ASSERT(m_axMessageBuffer[uIndex].IsValid(), "Message is invalid.");
    return &m_axMessageBuffer[uIndex];
} // pdbx: the closing brace's line entry is line 282
// match: 0x0106AA20
void Asura_Network_Buffer::CheckIntegrity() const
{
    unsigned int u;
    u = 0u;
    for (; u < m_uNumberOfMessages; u = u + 1) {
        ASURA_ASSERT(m_axMessageBuffer[u].IsValid(), "Message is invalid.");
    }
} // pdbx: the closing brace's line entry is line 292

// match: 0x0106AB10
// stop: incomplete: unrec header copy and debug print in PrintContentsToDebugger
void Asura_Network_Buffer::PrintContentsToDebugger() const
{
    // pdbx: partial lift (19 of 117 instructions unrecognised)
    unsigned int i;
    Asura_MessageHeader xHeader;
    const char *szDesc;
    const unsigned char *pucData;
    const unsigned char *pucEnd;
    const void *pUnpackedBuffer;
    unsigned int uSizeOfPackedData;
    Asura_MessageHeader xPackedHeader;
    __Asura_OutputToDebugger("buffer contents:\n");
    i = 0u;
    for (; i < m_uNumberOfMessages; i = i + 1) {
        // unrec +0x005D: mov edx, dword ptr [ecx + eax + 8]
        // unrec +0x0061: add edx, 4
        // unrec +0x0064: mov eax, dword ptr [edx]
        // unrec +0x0066: mov dword ptr [ebp - 0x30], eax
        // unrec +0x0069: mov ecx, dword ptr [edx + 4]
        // unrec +0x006C: mov dword ptr [ebp - 0x2c], ecx
        // unrec +0x006F: mov eax, dword ptr [edx + 8]
        // unrec +0x0072: mov dword ptr [ebp - 0x28], eax
        // unrec +0x0075: mov ecx, dword ptr [edx + 0xc]
        // unrec +0x0078: mov dword ptr [ebp - 0x24], ecx
        // unrec +0x007B: mov edx, dword ptr [edx + 0x10]
        // unrec +0x007E: mov dword ptr [ebp - 0x20], edx
        szDesc = NULL;
        Asura_Network::GetMsgIDDesc(xHeader.GetMsgID(), &szDesc);
        // unrec +0x00A9: lea ecx, [ecx + eax + 4]
        // unrec +0x00AD: call 0xb042f6
        // unrec +0x00B2: push eax
        // unrec +0x00C8: call 0xb08a95
        if (xHeader.GetMsgID() == 154) {
            pucData = reinterpret_cast<const unsigned char *>(m_axMessageBuffer[i].GetBuffer() + 24); // RULE-EXCEPTION: R4, wire packet buffer cast
            pucEnd = xHeader.GetDataSize() + pucData;
            while (pucData < pucEnd) {
                uSizeOfPackedData = 0u;
                pUnpackedBuffer = Asura_MessagePacking::UnpackBufferToMessageHeader(pucData, true, xPackedHeader, uSizeOfPackedData);
                Asura_Network::GetMsgIDDesc(xPackedHeader.GetMsgID(), &szDesc);
                __Asura_OutputToDebugger("    -%s, size: %u, from: %u, classfn: %u\n", szDesc, xPackedHeader.GetDataSize() + 20, xPackedHeader.GetFromGuid(), xPackedHeader.GetEntityClassification());
                pucData = static_cast<const unsigned char *>(pUnpackedBuffer) + xPackedHeader.GetDataSize();
            }
        }
    }
} // pdbx: the closing brace's line entry is line 321
// match: 0x0106ADF0
float Asura_Network_Buffer::GetPeakBufferUsage(bool bReset) const
{
    float fResult;
    if (bReset) {
        fResult = m_fPeakBufferUsage;
        m_fPeakBufferUsage = 0.0f;
        return fResult;
    }
    return m_fPeakBufferUsage;
} // pdbx: the closing brace's line entry is line 334
// match: 0x0106AE70
void Asura_Network_Buffer::CalculateBufferUsage()
{
    const float fUsageBySize = static_cast<float>(m_uTotalMessageSize) / 16384.0f;
    const float fUsageByCount = static_cast<float>(m_uNumberOfMessages) / 128.0f;
    m_fCurrentBufferUsage = Asura_Maths::Max<float>(fUsageByCount, fUsageBySize);
    m_fPeakBufferUsage = Asura_Maths::Max<float>(m_fCurrentBufferUsage, m_fPeakBufferUsage);
} // pdbx: the closing brace's line entry is line 342
// match: 0x0106AFD0
void Asura_NetTransport_System::Initialise()
{
    Asura_NetTransport_System::s_uInitialiseCount = Asura_NetTransport_System::s_uInitialiseCount + 1;
    __Asura_OutputToDebugger("Asura_NetTransport_System reference count = %d\n", Asura_NetTransport_System::s_uInitialiseCount);
    if (Asura_NetTransport_System::s_uInitialiseCount > 1u) {
        return;
    }
    if (!Asura_NetTransport_System::s_usServerPort) {
        Asura_NetTransport_System::s_usServerPort = static_cast<unsigned short>(Asura_NetworkUtilities::GetNetSocketDefaultPort());
    }
    Asura_NetTransport_System::Platform_Initialise();
    if (Asura_NetTransport_System::s_pxSocket == NULL) {
        Asura_NetTransport_System::GetSocket();
        Asura_NetTransport_System::s_bSocketCreatedByANTS = true;
    } else {
        Asura_NetTransport_System::s_bSocketCreatedByANTS = false;
    }
    Asura_NetTransport_System::s_iPacketHeaderSize = Asura_NetworkUtilities::GetNetSocketProtocolHeaderSize();
    Asura_NetTransport_System::s_pucSessionData = NULL;
    Asura_NetTransport_System::s_uSessionDataSize = 0u;
    Asura_NetTransport_System::s_fLastSessionRequestBroadcastTime = 0.0f;
    Asura_NetTransport_System::s_fTimeOfLastBandwidthCalculation = 0.0f;
    Asura_NetTransport_System::s_uPeakSendBPS = 0u;
    Asura_NetTransport_System::s_uPeakReceiveBPS = 0u;
    Asura_NetTransport_System::s_uDirectSendBytes = 0u;
    Asura_NetTransport_System::s_uDirectReceiveBytes = 0u;
    Asura_NetTransport_System::s_uInitialiseCount = 1u;
    __Asura_OutputToDebugger("Asura_NetTransport_System :: Initialised\n");
} // pdbx: the closing brace's line entry is line 402














// match: 0x0106B130
void Asura_NetTransport_System::Shutdown()
{
    if (Asura_NetTransport_System::s_uInitialiseCount == 0u) {

        ASURA_ASSERT(false, "not initialised, must be mismatched Initialise()/Shutdown() calls");
        return;
    }
    Asura_NetTransport_System::s_uInitialiseCount = Asura_NetTransport_System::s_uInitialiseCount - 1;
    __Asura_OutputToDebugger("Asura_NetTransport_System reference count = %d\n", Asura_NetTransport_System::s_uInitialiseCount);
    if (Asura_NetTransport_System::s_uInitialiseCount != 0u) {
        return;
    }
    if (Asura_NetTransport_System::s_pxSocket != NULL && Asura_NetTransport_System::s_bSocketCreatedByANTS) {

        Asura_NetSocket::Destroy(Asura_NetTransport_System::s_pxSocket);
        Asura_NetTransport_System::s_pxSocket = NULL;
        if (!Asura_NetTransport_System::s_bPortSetExternally) {

            Asura_NetTransport_System::s_usPort = 0;
        }
    }

    Asura_NetTransport_System::s_uSessionDataSize = 0u;
    delete[] Asura_NetTransport_System::s_pucSessionData;
    Asura_NetTransport_System::s_pucSessionData = NULL;

    Asura_NetTransport_System::s_iPacketHeaderSize = 0;

    Asura_NetTransport_System::Platform_Shutdown();

    __Asura_OutputToDebugger("Asura_NetTransport_System :: Shutdown\n");
}






// match: 0x0106B2D0
// stop: incomplete: 4-byte SIZE diff in InitialiseGameNetworking (1104 vs 1100)
void Asura_NetTransport_System::InitialiseGameNetworking()
{
    // pdbx: partial lift (9 of 253 instructions unrecognised)
    static unsigned char ucIgnore;
    unsigned int uMessageSize;
    char *pcUserConnectData;
    Asura_NetAddress xNetAddress;
    const void *pExtraConnectData;
    Asura_NetTransport_System::Initialise();
    ASURA_ASSERT(!s_pxMachineInfo, "Asura Network Transport System already initialised");
    if (Asura_NetTransport_System::s_pxMachineInfo != NULL) {
        return;
    }
    if (Asura_Network::IsServer()) {
        if (Asura_Network::IsExternalNetworkActive()) {
            Asura_NetTransport_System::s_uMaxNumberOfMachines = Asura_Network::GetMaxNumberOfMachines();
        } else {
            Asura_NetTransport_System::s_uMaxNumberOfMachines = 1u;
        }
        Asura_NetTransport_System::s_pxMachineInfo = new Asura_Network_MachineInfo[Asura_NetTransport_System::s_uMaxNumberOfMachines];
        ASURA_ASSERT(s_pxSocket, "no socket, Initialise() was supposed to create it");
        Asura_NetTransport_System::s_pxSocket->AllocateConnectionsArray(Asura_NetTransport_System::s_uMaxNumberOfMachines);
        Asura_NetTransport_System::s_fTimeOfLastBandwidthCalculation = 0.0f;
        Asura_NetTransport_System::s_uPeakSendBPS = 0u;
        Asura_NetTransport_System::s_uPeakReceiveBPS = 0u;
        Asura_NetTransport_System::s_uDirectSendBytes = 0u;
        Asura_NetTransport_System::s_uDirectReceiveBytes = 0u;


        __Asura_OutputToDebugger("Asura_NetTransport_System :: Game Networking Initialised\n");
        Asura_NetTransport_System::SetConnectionsTimeOutEnabled(Asura_NetTransport_System::s_bDoConnectionTimeouts);
        Asura_NetTransport_System::SetConnectionsTimeOutLimit(Asura_NetTransport_System::s_uNetConnectionTimeOut);


        Asura_InternetSimulation::Initialise();



        if (Asura_NetTransport_System::s_uMaxNumberOfMachines > 1u) {

            ASURA_ASSERT(Asura_Network::GetMaxNumberOfPlayers() > 1, "expecting more than one player");
            Asura_NetTransport_System::s_pxLatencyDataScratch = new Asura_Network_LatencyData[Asura_Network::GetMaxNumberOfPlayers()];
        }
        Asura_NetTransport_System::s_uLastLatencySendTime = 0u;
        Asura_NetTransport_System::s_uLastLatencySendMachine = 0u;








        if (Asura_Network::IsServer()) {
            if (Asura_Network::GetNumberOfPlayers()) {
                if (Asura_Network::IsExternalNetworkActive()) {
                    uMessageSize = Asura_NetTransport_System::GetSizeOfConnectData();
                    pcUserConnectData = new char[uMessageSize];
                    if (pcUserConnectData != NULL) {
                        const unsigned int uFirstLocalGUID = Asura_Network::GetClientID();
                        Asura_NetTransport_System::FillOutConnectData(pcUserConnectData);
                        pExtraConnectData = pcUserConnectData + 64;

                        xNetAddress = 0;
                        Asura_NetTransport_System::Project_ProcessConnection(xNetAddress, 0, uFirstLocalGUID, pExtraConnectData);
                        if (Asura_Lobby_System::IsInitialised()) {
                            ASURA_ASSERT(Asura_Network::GetNumberOfPlayers() == 1, "Asura_Lobby does not currently support mutiple local players");
                            Asura_Lobby_System::SetLocalPlayerGuid(uFirstLocalGUID);
                        }
                    }
                    delete[] pcUserConnectData;
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 523




// match: 0x0106B920
void Asura_NetTransport_System::ShutdownGameNetworking()
{
    Asura_NetTransport_System::s_uServerSessionID = 0u;
    Asura_InternetSimulation::Shutdown();
    Asura_NetTransport_System::s_eClientConnectionState = CCS_NotConnected;
    memset(&Asura_NetTransport_System::s_xAddressToConnectTo, 0, sizeof(Asura_NetTransport_System::s_xAddressToConnectTo));
    if (Asura_NetTransport_System::s_pxSocket != NULL) {
        Asura_NetTransport_System::s_pxSocket->CloseAllConnections(true, ASURA_CLOSE_LOCAL);
        Asura_NetTransport_System::s_pxSocket->DeallocateConnectionsArray();
    }
    if (Asura_Network::IsServer()) {
        if (Asura_Network::GetNumberOfPlayers()) {
            Asura_NetTransport_System::Project_ProcessDisconnection(Asura_Network::GetClientID());
        }
    }



    delete[] Asura_NetTransport_System::s_pxMachineInfo;
    Asura_NetTransport_System::s_pxMachineInfo = NULL;
    Asura_NetTransport_System::s_uMaxNumberOfMachines = 0u;

    __Asura_OutputToDebugger("Asura_NetTransport_System :: Game Networking Shutdown\n");


    if (Asura_NetTransport_System::s_pxLatencyDataScratch != NULL) {

        delete[] Asura_NetTransport_System::s_pxLatencyDataScratch;
        Asura_NetTransport_System::s_pxLatencyDataScratch = NULL;
    }


    Asura_NetTransport_System::Shutdown();
}









// match: 0x0106BA90
Asura_NetSocket *Asura_NetTransport_System::GetSocket()
{
    if (Asura_NetTransport_System::s_pxSocket == NULL) {
        Asura_NetTransport_System::s_pxSocket = Asura_NetworkUtilities::CreateNetSocket();
        Asura_NetAddress xAddress;
        xAddress = 0;
        Asura_NetTransport_System::s_pxSocket->Bind(xAddress, Asura_NetTransport_System::s_usPort);
        if (!Asura_NetTransport_System::s_usPort) {
            Asura_NetTransport_System::s_usPort = static_cast<unsigned short>(Asura_NetTransport_System::s_pxSocket->GetPort());
        }





        ASURA_ASSERT(GetPort() == s_pxSocket->GetPort(), "local port mismatch");
        Asura_NetTransport_System::s_bSocketCreatedByANTS = false;




        ASURA_ASSERT(s_pxSocket->IsConnected(), "failed to create local socket");
    }
    return Asura_NetTransport_System::s_pxSocket;
} // pdbx: the closing brace's line entry is line 594

// match: 0x0106BDE0
void Asura_NetTransport_System::CloseSocket()
{
    ASURA_ASSERT(!s_pxMachineInfo, "Can't remove socket when ANTS initialised");
    if (Asura_NetTransport_System::s_pxSocket != NULL && Asura_NetTransport_System::s_pxMachineInfo == NULL && !Asura_NetTransport_System::s_bSocketCreatedByANTS) {
        Asura_NetSocket::Destroy(Asura_NetTransport_System::s_pxSocket);
        Asura_NetTransport_System::s_pxSocket = NULL;
        if (!Asura_NetTransport_System::s_bPortSetExternally) {
            Asura_NetTransport_System::s_usPort = 0;

        }
    }
} // pdbx: the closing brace's line entry is line 609


// match: 0x0106BEE0
const char *Asura_NetTransport_System::GetNetAdapterIPStr(int iAdapter)
{
    unsigned int uIP;
    unsigned short usPort;
    static char s_szAddress[32];
    uIP = Asura_NetTransport_System::GetNetAdapterIP(iAdapter);
    usPort = static_cast<unsigned short>(Asura_NetTransport_System::GetPort());
    Asura_PrintfToBfr(s_szAddress, "%u.%u.%u.%u:%d", 32u, true, uIP & 255, uIP >> 8 & 255, uIP >> 16 & 255, uIP >> 24 & 255, usPort);
    return s_szAddress;
} // pdbx: the closing brace's line entry is line 621

// match: 0x0106BFF0
const wchar_t *Asura_NetTransport_System::GetNetAdapterIPWStr(int iAdapter)
{
    static wchar_t s_wszAddress[32];
    const char *szIP;
    szIP = Asura_NetTransport_System::GetNetAdapterIPStr(iAdapter);
    Asura_PrintfToBfr(s_wszAddress, L"%S", 32u, true, szIP);
    return s_wszAddress;
} // pdbx: the closing brace's line entry is line 632

// match: 0x0106C070
// stop: CRC relocation CRC differs on $LN labels; bytes identical
void Asura_NetTransport_System::Update()
{
    if (Asura_Network::IsExternalNetworkActive()) {
        if (Asura_Network::IsServer()) {
            unsigned int uCurrentTime = Asura_Timers::GetMSecsSinceStart();
            if (Asura_NetTransport_System::s_uServerChallengeTime < uCurrentTime) {
                Asura_NetTransport_System::s_auServerChallenge[1] = Asura_NetTransport_System::s_auServerChallenge[0];
                Asura_NetTransport_System::s_auServerChallenge[0] = Asura_Random::GetIntU();
                Asura_NetTransport_System::s_uServerChallengeTime = uCurrentTime + 5000;
                for (unsigned int u = 0; u < Asura_NetTransport_System::s_uMaxNumberOfMachines; ++u) {
                    Asura_Network_MachineInfo &xMachineInfo = Asura_NetTransport_System::s_pxMachineInfo[u];
                    if (xMachineInfo.IsValid()) {
                        Asura_NetSim_Settings xSettings;
                        if (Asura_InternetSimulation::IsEnabled()) {
                            xSettings = Asura_InternetSimulation::GetSettings();
                        } else {
                            xSettings.m_uLatencyStddev = 0u;
                            xSettings.m_uLatencyMean = 0u;
                            xSettings.m_fDropPercent = 0.0f;
                        }


                        xMachineInfo.GetConnectionHandle()->SendSimple(61452, false, reinterpret_cast<const char *>(&xSettings), 12); // RULE-EXCEPTION: R4, wire packet buffer cast
                    }
                }
            }


            Asura_NetTransport_System::SendLatenciesToClients();
        }
    }
    if (Asura_NetTransport_System::s_pxMachineInfo != NULL) {

        unsigned int uCurrentTime = Asura_Timers::GetMSecsSinceStart();
        for (unsigned int u = 0; u < Asura_NetTransport_System::s_uMaxNumberOfMachines; ++u) {
            Asura_Network_MachineInfo &xMachineInfo = Asura_NetTransport_System::s_pxMachineInfo[u];
            if (xMachineInfo.IsValid()) {

                unsigned int uTimeSinceLastPing = uCurrentTime - xMachineInfo.GetTimeOfLastPing();
                if (uTimeSinceLastPing > dbg_uPingInterval) {

                    xMachineInfo.GetConnectionHandle()->Ping();
                    xMachineInfo.SetTimeOfLastPing(uCurrentTime);
                }
            }
        }
    }



    switch (Asura_NetTransport_System::s_eClientConnectionState) {
    case CCS_NotConnected:
        break;
    case CCS_ReadyToConnect:
        Asura_NetTransport_System::ConnectToHost(Asura_NetTransport_System::s_xAddressToConnectTo, Asura_NetTransport_System::s_usServerPort);
        Asura_NetTransport_System::s_eClientConnectionState = CCS_WaitingForConnection;
        break;
    default:
        break;
    }
    Asura_NetTransport_System::UpdateSocket();
    Asura_NetTransport_System::Platform_Update();

    Asura_NetTransport_System::PlatformProject_UpdateInternetSession();

    if (Asura_NetTransport_System::IsGameNetworkingInitialised()) {

        Asura_NetTransport_System::UpdateBandwidthStats();
    }
}























// match: 0x0106C430
void Asura_NetTransport_System::UpdateSocket()
{
    if (Asura_NetTransport_System::s_pxSocket != NULL) {

        Asura_NetTransport_System::s_pxSocket->Update();
    }
}


// match: 0x0106C490
void Asura_NetTransport_System::EndOfFrame()
{
    if (Asura_NetTransport_System::s_pxSocket != NULL) {
        Asura_NetTransport_System::s_pxSocket->Update();
    }

    if (g_bDisplayStats) {

        Asura_DebugText::IncrementDefaultTextY(1u);
        Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFFu, 0, "BPS In:  %d (Max: %d)", Asura_NetTransport_System::s_uReceiveBPS, Asura_NetTransport_System::s_uPeakReceiveBPS);
        Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFFu, 0, "BPS Out: %d (Max: %d)", Asura_NetTransport_System::s_uSendBPS, Asura_NetTransport_System::s_uPeakSendBPS);
        if (Asura_NetTransport_System::GetLatency() != 999u) {

            Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFFu, 0, "Latency: %d", Asura_NetTransport_System::GetLatency());
        }

        Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFFu, 0, "Bandwidth up/down: %d/%d", Asura_NetLinkManager::GetApproxUploadBandwidth(), Asura_NetLinkManager::GetApproxDownloadBandwidth());
        Asura_DebugText::IncrementDefaultTextY(1u);

    }
}




// match: 0x0106C670
void Asura_NetTransport_System::AddConsoleCmdsAndVars()
{
    const wchar_t *wszBandwidthIn;
    const wchar_t *wszBandwidthOut;
    const wchar_t *wszBandwidthInMax;
    const wchar_t *wszBandwidthOutMax;
    const wchar_t *wszDisplayStats;
    Asura_CommandConsole::AddVar(L"Network.DoTimeouts", &Asura_NetTransport_System::s_bDoConnectionTimeouts);
    Asura_CommandConsole::AddVar(L"Network.TimeoutMilliseconds", &Asura_NetTransport_System::s_uNetConnectionTimeOut, 0u, 0x7FFFFFFF);


    wszBandwidthIn = L"Network.Stats.LiveValues.BpsIn";
    wszBandwidthOut = L"Network.Stats.LiveValues.BpsOut";
    wszBandwidthInMax = L"Network.Stats.LiveValues.BpsInMax";
    wszBandwidthOutMax = L"Network.Stats.LiveValues.BpsOutMax";
    wszDisplayStats = L"Network.Stats.ShowSummmaryOnScreen";

    Asura_CommandConsole::AddVar(wszBandwidthIn, &Asura_NetTransport_System::s_uReceiveBPS, 0u, 0x7FFFFFFF).MakeReadOnly();
    Asura_CommandConsole::AddVar(wszBandwidthOut, &Asura_NetTransport_System::s_uSendBPS, 0u, 0x7FFFFFFF).MakeReadOnly();
    Asura_CommandConsole::AddVar(wszBandwidthInMax, &Asura_NetTransport_System::s_uPeakReceiveBPS, 0u, 0x7FFFFFFF).MakeReadOnly();
    Asura_CommandConsole::AddVar(wszBandwidthOutMax, &Asura_NetTransport_System::s_uPeakSendBPS, 0u, 0x7FFFFFFF).MakeReadOnly();

    Asura_CommandConsole::AddVar(wszDisplayStats, &g_bDisplayStats);

}
// match: 0x0106C7C0
bool Asura_NetTransport_System::ConsoleCmd_BandwidthLog(bool bEnable, bool bInterrogate, bool bHelp)
{














    return true;
}






// match: 0x0106C7F0
bool Asura_NetTransport_System::StartServerAndHostSession(bool bInternetGame)
{
    bool bOK;
    if (Asura_NetTransport_System::s_uServerSessionID == 0u) {

        Asura_NetTransport_System::s_uServerSessionID = Asura_Random::GetIntU();
    }
    Asura_NetTransport_System::s_auServerChallenge[0] = Asura_Random::GetIntU();
    Asura_NetTransport_System::s_auServerChallenge[1] = Asura_Random::GetIntU();
    Asura_NetTransport_System::s_uServerChallengeTime = Asura_Timers::GetMSecsSinceStart() + 5000;

    Asura_NetTransport_System::Platform_StartServer(bInternetGame);
    ASURA_ASSERT(s_pxSocket, "no socket");
    if (Asura_NetTransport_System::s_pxSocket != NULL) {

        bOK = true;

        Asura_NetTransport_System::s_pxSocket->SetListening(true);
        if (bInternetGame) {

            return bOK;

        } else {


            Asura_NetTransport_System::s_pxSocket->SetBroadcastEnabled(true);


            if (!Asura_Lobby_System::IsInitialised()) {



                Asura_NetTransport_System::SetServerLANReporting(true);
            }

            return bOK;
        }
    }
    return false;
}

// match: 0x0106C9A0
void Asura_NetTransport_System::StopServer()
{
    Asura_NetTransport_System::Platform_StopServer();
    ASURA_ASSERT(s_pxSocket, "no socket");
    if (Asura_NetTransport_System::s_pxSocket != NULL) {

        Asura_NetTransport_System::s_pxSocket->SetListening(false);
    }

    Asura_NetTransport_System::s_bServerReportingOn = false;
}

// match: 0x0106CA70
void Asura_NetTransport_System::SetServerLANReporting(bool bEnable)
{
    Asura_NetTransport_System::s_bServerReportingOn = bEnable;
}

// match: 0x0106CAB0
void Asura_NetTransport_System::SendMessageToClient(unsigned int uMachine, const Asura_Message *pxMessage)
{
    Asura_Network_MachineInfo *pxMachineInfo;
    pxMachineInfo = Asura_NetTransport_System::GetMachineInfoFromIndex(uMachine);
    if (pxMachineInfo != NULL) {
        if (pxMachineInfo->IsValid()) {
            Asura_NetTransport_System::SendAsuraMessage(pxMachineInfo->GetConnectionHandle(), pxMessage);
        }
    }
} // pdbx: the closing brace's line entry is line 883
// match: 0x0106CB40
void Asura_NetTransport_System::SendMessageToAllClients(const Asura_Message *pxMessage)
{
    bool bGuaranteed;
    unsigned int uTotalSize;
    unsigned int u;
    Asura_NetConnection *pxConnection;
    bGuaranteed = pxMessage->IsUsingGuaranteedDelivery();
    uTotalSize = Asura_NetTransport_System::SetTempGlobalBufferFromAsuraMessage(pxMessage);









    u = 0u;
    for (; u < Asura_NetTransport_System::s_uMaxNumberOfMachines; u = u + 1) {
        if (Asura_NetTransport_System::s_pxMachineInfo[u].IsValid()) {

            pxConnection = Asura_NetTransport_System::s_pxMachineInfo[u].GetConnectionHandle();
            pxConnection->Send(g_pcBufferPtr, uTotalSize, bGuaranteed);
            pxConnection->CheckBufferIntegrity();
        }
    }
}


// match: 0x0106CC30
void Asura_NetTransport_System::SetServerName(const wchar_t *wszServerName)
{
}


























// match: 0x0106CC60
unsigned int Asura_NetTransport_System::GetLatencyForMachine(unsigned int uMachine)
{
    ASURA_ASSERT(uMachine < s_uMaxNumberOfMachines, "invalid machine index");
    const Asura_Network_MachineInfo *pxInfo = &Asura_NetTransport_System::s_pxMachineInfo[uMachine];
    return pxInfo->GetPing();
} // pdbx: the closing brace's line entry is line 952
// match: 0x0106CD20
float Asura_NetTransport_System::GetPacketLossPercentForMachine(unsigned int uMachine)
{
    ASURA_ASSERT(uMachine < s_uMaxNumberOfMachines, "invalid machine index");
    const Asura_Network_MachineInfo *pxInfo = &Asura_NetTransport_System::s_pxMachineInfo[uMachine];
    return pxInfo->GetPacketLossPercent();
} // pdbx: the closing brace's line entry is line 959
// match: 0x0106CDE0
void Asura_NetTransport_System::CloseConnection(unsigned int uMachine, float fTime)
{
    ASURA_ASSERT(uMachine < s_uMaxNumberOfMachines, "invalid machine index");
    if (uMachine >= Asura_NetTransport_System::s_uMaxNumberOfMachines) {
        return;
    }
    Asura_Network_MachineInfo *pxInfo = &Asura_NetTransport_System::s_pxMachineInfo[uMachine];


    ASURA_ASSERT(pxInfo->GetConnectionHandle(), "no connection");
    if (!pxInfo->GetConnectionHandle()) {
        return;
    }
    pxInfo->GetConnectionHandle()->SetClosed(fTime);
} // pdbx: the closing brace's line entry is line 978





// match: 0x0106CF40
void Asura_NetTransport_System::StartClient(Asura_NetAddress xAddress)
{
    ASURA_ASSERT(s_pxSocket, "no socket");
    if (Asura_NetTransport_System::s_pxSocket == NULL) {
        return;
    }
    Asura_NetTransport_System::s_xAddressToConnectTo = xAddress;
    Asura_NetTransport_System::s_eClientConnectionState = CCS_ReadyToConnect;
} // pdbx: the closing brace's line entry is line 994





// match: 0x0106D030
void Asura_NetTransport_System::StopClient()
{
} // pdbx: the closing brace's line entry is line 1003



























// match: 0x0106D060
void Asura_NetTransport_System::StartSessionManager(bool bUseCustomSocket)
{
    if (!bUseCustomSocket) {

        ASURA_ASSERT(s_pxSocket, "no socket");
        if (Asura_NetTransport_System::s_pxSocket == NULL) {
            return;
        }
        Asura_NetTransport_System::s_pxSocket->SetBroadcastEnabled(true);
    }


    Asura_NetTransport_System::s_uNumberOfActiveSessions = 0u;
    Asura_NetTransport_System::s_ppxSessionsStorage = new Asura_Network_SessionInfo *[16];



    Asura_NetTransport_System::Platform_SendEnumHostsBroadcast();
}

// match: 0x0106D170
void Asura_NetTransport_System::StopSessionManager()
{
    for (unsigned int u = 0; u < Asura_NetTransport_System::s_uNumberOfActiveSessions; ++u) {
        delete Asura_NetTransport_System::s_ppxSessionsStorage[u];
    }
    Asura_NetTransport_System::s_uNumberOfActiveSessions = 0u;
    delete[] Asura_NetTransport_System::s_ppxSessionsStorage;
    Asura_NetTransport_System::s_ppxSessionsStorage = NULL;
} // pdbx: the closing brace's line entry is line 1058

// match: 0x0106D270
void Asura_NetTransport_System::SendMessageToServer(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(s_pxMachineInfo, "Asura_NetTransport_System::SendMessageToServer, Asura Network Transport System not initialised");
    if (Asura_NetTransport_System::s_pxMachineInfo != NULL) {
        if (Asura_NetTransport_System::s_pxMachineInfo->IsValid()) {
            Asura_NetTransport_System::SendAsuraMessage(Asura_NetTransport_System::s_pxMachineInfo->GetConnectionHandle(), pxMessage);
        }
    }
} // pdbx: the closing brace's line entry is line 1067
// match: 0x0106D350
unsigned int Asura_NetTransport_System::GetLatency()
{
    if (Asura_NetTransport_System::s_pxMachineInfo != NULL) {
        if (Asura_NetTransport_System::s_pxMachineInfo->IsValid()) {
            return Asura_NetTransport_System::s_pxMachineInfo->GetPing();
        }
    }
    return 999u;
} // pdbx: the closing brace's line entry is line 1078
// match: 0x0106D3D0
float Asura_NetTransport_System::GetPacketLossPercent()
{
    if (Asura_NetTransport_System::s_pxMachineInfo != NULL) {
        if (Asura_NetTransport_System::s_pxMachineInfo->IsValid()) {
            return Asura_NetTransport_System::s_pxMachineInfo->GetPacketLossPercent();
        }
    }
    return 0.0f;
} // pdbx: the closing brace's line entry is line 1088
// match: 0x0106D450
// stop: CRC relocation CRC differs on $LN/ucIgnore labels; bytes identical
void Asura_NetTransport_System::UpdateLANSessions()
{
    ASURA_ASSERT(IsInitialised(), "Asura Network Transport System not initialised");
    if (!Asura_NetTransport_System::IsInitialised()) return;

    ASURA_ASSERT(Asura_Network_Session_System::IsInitialised(), "Asura Network Session System not initialised");
    if (!Asura_Network_Session_System::IsInitialised()) {
        return;
    }
    float fCurrentTime = Asura_Timers::GetLocalUnscaledTime();
    if (fCurrentTime - Asura_NetTransport_System::s_fLastSessionRequestBroadcastTime > dbg_fEnumHostsRefreshTime) {
        Asura_NetTransport_System::Platform_SendEnumHostsBroadcast();
    }
    for (unsigned int u = 0; u < Asura_NetTransport_System::s_uNumberOfActiveSessions; ++u) {
        Asura_Network_SessionInfo *pxSession = Asura_NetTransport_System::s_ppxSessionsStorage[u];



        ASURA_ASSERT(pxSession, "no session data");
        float fTimeSinceLastUpdate = fCurrentTime - pxSession->GetLastUpdateTime();
        if (fTimeSinceLastUpdate > dbg_fEnumHostsExpiryTime) {
            delete pxSession;
            Asura_NetTransport_System::s_ppxSessionsStorage[u] = Asura_NetTransport_System::s_ppxSessionsStorage[--Asura_NetTransport_System::s_uNumberOfActiveSessions];
        } else {
            Asura_Network_Session_System::SetSession(u, *pxSession);
        }
    }
    for (unsigned int u = Asura_NetTransport_System::s_uNumberOfActiveSessions; u < 16u; ++u) {
        Asura_Network_Session_System::ClearSession(u);
    }
    Asura_Network_Session_System::SetNumberOfSessions(Asura_NetTransport_System::s_uNumberOfActiveSessions);
} // pdbx: the closing brace's line entry is line 1133













// match: 0x0106D850
void Asura_NetTransport_System::SetPassword(const char *szPassword)
{
    ASURA_ASSERT(szPassword, "no password");
    if (szPassword != NULL) {
        Asura_NetTransport_System::s_uPasswordHash = Asura_GetHashID(szPassword);
    }
} // pdbx: the closing brace's line entry is line 1144

// match: 0x0106D910
void Asura_NetTransport_System::GetNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive)
{
    uSend = Asura_NetTransport_System::s_uSendBPS;
    uReceive = Asura_NetTransport_System::s_uReceiveBPS;
} // pdbx: the closing brace's line entry is line 1150

// match: 0x0106D960
void Asura_NetTransport_System::GetPeakNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive)
{
    uSend = Asura_NetTransport_System::s_uPeakSendBPS;
    uReceive = Asura_NetTransport_System::s_uPeakReceiveBPS;
} // pdbx: the closing brace's line entry is line 1157
// match: 0x0106D9B0
void Asura_NetTransport_System::ResetNetworkBandwidthStats()
{
    Asura_NetTransport_System::s_uPeakSendBPS = 0u;
    Asura_NetTransport_System::s_uPeakReceiveBPS = 0u;
    if (Asura_NetTransport_System::s_pxMachineInfo != NULL) {
        if (Asura_NetTransport_System::s_pxMachineInfo->IsValid()) {
            Asura_NetTransport_System::s_pxMachineInfo->ResetPacketLossStats();
        }
    }
} // pdbx: the closing brace's line entry is line 1167
// match: 0x0106DA40
void Asura_NetTransport_System::SetTimeBetweenBandwidthCalculations(float fInterval)
{
    if (fInterval > 0.0f) {
        Asura_NetTransport_System::s_fTimeBetweenBandwidthCalculations = fInterval;
    }
} // pdbx: the closing brace's line entry is line 1178




// match: 0x0106DA90
void Asura_NetTransport_System::StartGame()
{
    Asura_NetTransport_System::Platform_StartGame();
} // pdbx: the closing brace's line entry is line 1184




// match: 0x0106DAE0
// stop: incomplete: 4-byte SIZE diff in ProcessMachineConnection (711 vs 715)
void Asura_NetTransport_System::ProcessMachineConnection(Asura_NetConnection *pxConnection, const Asura_Network_ConnectData *pxConnectData, unsigned int uPing, const void *pExtraConnectData)
{
    // pdbx: partial lift (11 of 180 instructions unrecognised)
    int iMachineHandle;
    const unsigned short usNumPlayers = pxConnectData->m_usNBONumPlayers;
    unsigned int u;
    Asura_Lobby_GameConnectData xLobbyData;
    unsigned int uClientGuid;
    Asura_MsgData_ValidClientGuid *pxData;
    Asura_Message *pxMessage;
    iMachineHandle = Asura_Network::AddMachineToGame(usNumPlayers);
    ASURA_ASSERT(iMachineHandle != ASURA_INVALID_HANDLE, "Too many machines! Should have been stopped before now!");
    ASURA_ASSERT(static_cast<u_int>(iMachineHandle) < s_uMaxNumberOfMachines, "too many machines");
    Asura_NetTransport_System::s_pxMachineInfo[iMachineHandle].SetConnectionHandle(pxConnection);
    Asura_NetTransport_System::s_pxMachineInfo[iMachineHandle].InitPing(uPing);
    u = 0u;
    for (; u < usNumPlayers; u = u + 1) {
        uClientGuid = 999u;
        xLobbyData.m_xPlayerID.m_xSteamID.m_uSteamID = pxConnectData->m_xNBOLobbyData.m_xPlayerID.m_xSteamID.m_uSteamID;
        xLobbyData.ChangeByteOrder();
        if (Asura_Lobby_System::IsMigratingGame()) {
            uClientGuid = Asura_Lobby_System::GetPlayerGuid(xLobbyData);
            ASURA_ASSERT(uClientGuid > ASURA_GUID_UNREGISTERED, "Connecting player not migrating?");
        }
        if (uClientGuid == 999u) {

            uClientGuid = Asura_Network::GetNewClientGuid(iMachineHandle);
        }

        Asura_Network::AddPlayerToMachine(uClientGuid, iMachineHandle);

        pxMessage = Asura_Network::CreateMessage(157, 4u, 0, NULL);


        pxData = static_cast<Asura_MsgData_ValidClientGuid *>(pxMessage->GetData());

        pxData->Guid = uClientGuid;

        pxMessage->To = 11u;
        pxMessage->From = uClientGuid;
        pxMessage->UseGuaranteedDelivery();

        Asura_Network::Send(pxMessage, true, true);

        Asura_NetTransport_System::Project_ProcessConnection(pxConnection->GetAddress(), pxConnection->GetPort(), uClientGuid, pExtraConnectData);
        if (Asura_Lobby_System::IsInitialised()) {
            Asura_Lobby_System::SetPlayerGuid(xLobbyData, uClientGuid);
        }

    }
}





















// match: 0x0106DEE0
void Asura_NetTransport_System::Server_ClientDisconnected(Asura_NetConnection *pxConnection)
{
    Asura_Network_MachineInfo *pxMachineInfo;
    int iMachineIndex;
    unsigned int uPlayer;
    unsigned int uGuid;
    pxMachineInfo = Asura_NetTransport_System::GetMachineInfo(pxConnection);
    if (pxMachineInfo == NULL) {
        return;
    }
    iMachineIndex = static_cast<int>(pxMachineInfo - Asura_NetTransport_System::s_pxMachineInfo);
    uPlayer = 0u;
    for (; uPlayer < Asura_Network::GetNumberOfPlayers(); uPlayer = uPlayer + 1) {
        uGuid = Asura_Network::GetPlayerGuid(uPlayer);
        if (Asura_Network::GetMachineForPlayer(uGuid, false) == iMachineIndex) {
            Asura_NetTransport_System::Project_ProcessDisconnection(uGuid);
        }
    }



    Asura_Network::RemoveMachineFromGame(iMachineIndex);

    pxMachineInfo->ClearConnection();
}
// match: 0x0106DFD0
void Asura_NetTransport_System::ProcessEnumHostsRequest(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, unsigned int uDataLength)
{
    Platform_ProcessEnumHostsRequest(xAddress, usPort, pcData, uDataLength);
} // pdbx: the closing brace's line entry is line 1293


// match: 0x0106E050
void Asura_NetTransport_System::ProcessEnumHostsResponse(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, int iDataSize)
{
    __Asura_OutputToDebugger("Received an enum hosts response from %s with %i bytes of data.\n", GetStringFromAddress(xAddress, usPort), iDataSize);
    Platform_ProcessEnumHostsResponse(xAddress, usPort, pcData, iDataSize);
} // pdbx: the closing brace's line entry is line 1301
// match: 0x0106E120
void Asura_NetTransport_System::SendEnumHostsBroadcast()
{
    __Asura_OutputToDebugger("Sending an enum hosts broadcast.\n");
    Asura_NetTransport_System::Platform_SendEnumHostsBroadcast();
} // pdbx: the closing brace's line entry is line 1307

// match: 0x0106E180
void Asura_NetTransport_System::BroadcastTestNetMsg(const void *pData, unsigned int uDataSize)
{
    if (Asura_NetTransport_System::s_pxSocket == NULL) {
        __Asura_OutputToDebugger("can't send a test net msg broadcast; no socket.\n");
        return;
    }
    __Asura_OutputToDebugger("Sending a test net msg broadcast.\n");
    const unsigned int uSizeToSend = uDataSize + 8;


    char *pcDataToSend = new char[uSizeToSend];
    Asura_NTS_PacketHeader *pxHeader = reinterpret_cast<Asura_NTS_PacketHeader *>(pcDataToSend); // RULE-EXCEPTION: R4, wire packet buffer cast
    pxHeader->m_usNBOSequenceNumber = 0;
    pxHeader->m_usNBOCheckSum = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetApplicationGuid() & 65535);
    pxHeader->m_usNBOMsgID = 61454;
    pxHeader->m_usNBOGameVer = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
    Asura_Mem::Copy(pxHeader + 1, pData, uDataSize);
    Asura_NetAddress xBroadcast;
    xBroadcast = 0xFFFFFFFF;
    Asura_NetTransport_System::s_pxSocket->Send(xBroadcast, static_cast<unsigned short>(Asura_NetworkUtilities::GetNetSocketDefaultPort()), pcDataToSend, uSizeToSend, true);
    Asura_NetTransport_System::s_pxSocket->Send(xBroadcast, 27015, pcDataToSend, uSizeToSend, true);
    delete[] pcDataToSend;
} // pdbx: the closing brace's line entry is line 1343











// match: 0x0106E3A0
void Asura_NetTransport_System::ProcessTestNetMsg(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, unsigned int uDataLength)
{
    __Asura_OutputToDebugger("Received a test net msg broadcast from %s.\n", GetStringFromAddress(xAddress, usPort));
    const Asura_NTS_PacketHeader *pxHeader = reinterpret_cast<const Asura_NTS_PacketHeader *>(pcData); // RULE-EXCEPTION: R4, wire packet buffer cast
    if (pxHeader->m_usNBOSequenceNumber) {
        __Asura_OutputToDebugger("ignoring test net msg broadcast - bad sequence number.\n");
        return;
    }
    const unsigned short usChecksum = pxHeader->m_usNBOCheckSum;
    if (usChecksum != (static_cast<unsigned short>(Asura_NetTransport_System::Project_GetApplicationGuid()) & 0xFFFF)) {
        __Asura_OutputToDebugger("ignoring test net msg broadcast - wrong game.\n");
        return;
    }
    const unsigned short usMessageID = pxHeader->m_usNBOMsgID;
    if (usMessageID != 61454) {
        __Asura_OutputToDebugger("ignoring test net msg broadcast - wrong msg ID.\n");
        return;
    }
    const unsigned short usGamever = pxHeader->m_usNBOGameVer;
    if (usGamever != Asura_NetTransport_System::Project_GetVersionID()) {
        __Asura_OutputToDebugger("ignoring test net msg broadcast - wrong game version.\n");
        return;
    }
    const void *pTestData = pxHeader + 1;
    Asura_NetMsg_System::ProcessTestData(pTestData, uDataLength - 8);
} // pdbx: the closing brace's line entry is line 1383














// match: 0x0106E510
void Asura_NetTransport_System::ConnectToHost(Asura_NetAddress xAddress, unsigned short uPort)
{
    Asura_NetConnection *pxConnection = Asura_NetTransport_System::s_pxSocket->CreateConnection(xAddress, uPort, 0, false, true);
    Asura_Network_Result eResult = pxConnection ? pxConnection->GetResult() : ASURA_NETWORK_OUTOFMEMORY;
    ASURA_ASSERTF(eResult == ASURA_NETWORK_SUCCESS, "connection failed, reason = %d.\n", eResult);
    if (eResult != ASURA_NETWORK_SUCCESS) {
        Asura_Network::SetWaitingForConnection(false);
        Asura_Network::SetConnectionOkay(false);
    }
} // pdbx: the closing brace's line entry is line 1396




// match: 0x0106E6A0
unsigned int Asura_NetTransport_System::GetSizeOfConnectData()
{
    return Asura_NetTransport_System::Project_GetExtraConnectDataSize() + 64;
} // pdbx: the closing brace's line entry is line 1404
// match: 0x0106E6F0
void Asura_NetTransport_System::FillOutConnectData(char *pcUserConnectData)
{
    Asura_Network_ConnectData *pxUserConnectData;
    pxUserConnectData = reinterpret_cast<Asura_Network_ConnectData *>(pcUserConnectData); // RULE-EXCEPTION: R4, wire packet buffer cast
    pxUserConnectData->m_usNBOGameVersion = static_cast<unsigned short>(Asura_NetTransport_System::Project_GetVersionID());
    pxUserConnectData->m_usNBONumPlayers = 1;
    pxUserConnectData->m_uNBOPasswordHash = Asura_NetTransport_System::s_uPasswordHash;
    pxUserConnectData->m_uNBOServerSessionID = Asura_NetTransport_System::s_uServerSessionID;
    pxUserConnectData->m_uNBOChallengeResponse = Asura_GetHashID_Binary(&Asura_NetTransport_System::s_auServerChallenge, 4u);
    pxUserConnectData->m_xNBOLobbyData.Fill();
    pxUserConnectData->m_xNBOLobbyData.ChangeByteOrder();
    pxUserConnectData->m_uNBOExtraDataSize = Asura_NetTransport_System::Project_GetExtraConnectDataSize();
    Asura_NetTransport_System::Project_FillOutExtraConnectData(pxUserConnectData + 1);
} // pdbx: the closing brace's line entry is line 1422





// match: 0x0106E8A0
void Asura_NetTransport_System::Client_ClientConnected(Asura_NetConnection *pxConnection, Asura_Network_Result eResult, const char *pucMessage, int iMessageLen)
{
    const Asura_Network_ConnectionRejectedData *pxResultCode;
    Asura_Network::SetWaitingForConnection(false);
    if (eResult == ASURA_NETWORK_SUCCESS) {
        Asura_Network::SetConnectionOkay(true);
        Asura_NetTransport_System::s_pxMachineInfo->SetConnectionHandle(pxConnection);
        Asura_NetTransport_System::s_pxMachineInfo->InitPing(0u);
        Asura_NetTransport_System::s_eClientConnectionState = CCS_Connected;
    } else {
        if (iMessageLen == 4) {
            pxResultCode = reinterpret_cast<const Asura_Network_ConnectionRejectedData *>(pucMessage); // RULE-EXCEPTION: R4, wire packet buffer cast
            const unsigned int uReason = pxResultCode->m_uNBOReason;
            Asura_Network::SetReasonForDisconnection(static_cast<ASURA_NETWORK_DISCONNECT_REASON>(uReason));
        } else {
            Asura_Network::SetReasonForDisconnection(ASURA_NDR_VERSION);
        }
        Asura_NetTransport_System::s_eClientConnectionState = CCS_NotConnected;
    }
    Asura_NetTransport_System::Platform_Client_ClientConnected(pxConnection);
} // pdbx: the closing brace's line entry is line 1455










// match: 0x0106E990
void Asura_NetTransport_System::Client_ClientDisconnected(Asura_NetConnection *pxConnection)
{
    // pdbx: partial lift (6 of 74 instructions unrecognised)
    ASURA_ASSERT(!s_pxMachineInfo->IsValid() || s_pxMachineInfo->GetConnectionHandle() == pxConnection, "unexpected connection ptr");
    Asura_NetTransport_System::s_pxMachineInfo->ClearConnection();
    if (!Asura_Network::GetReasonForDisconnection()) {
        switch (pxConnection->GetCloseReason()) {
        case ASURA_CLOSE_ERROR_SOCKETERROR:
        case ASURA_CLOSE_ERROR_OUTOFMEMORY:
        case ASURA_CLOSE_ERROR_BUFFERFULL:
        case ASURA_CLOSE_ERROR_MESSAGETOOLARGE:
            Asura_Network::SetReasonForDisconnection(ASURA_NDR_NETWORKING_ERROR);
            break;
        case ASURA_CLOSE_ERROR_COMMUNICATION:
            Asura_Network::SetReasonForDisconnection(ASURA_NDR_TIMEOUT);
            break;
        case ASURA_CLOSE_LOCAL:
            break;
        case ASURA_CLOSE_REMOTE:
        case ASURA_CLOSE_ERROR_HOSTUNREACHABLE:
            Asura_Network::SetReasonForDisconnection(ASURA_NDR_SERVERQUIT);
            break;
        case ASURA_CLOSE_ERROR_WRONGVERSION:
            Asura_Network::SetReasonForDisconnection(ASURA_NDR_VERSION);
            break;
        case ASURA_CLOSE_ERROR_CHECKSUM:
            Asura_Network::SetReasonForDisconnection(ASURA_NDR_CHECKSUM);
            break;
        default:
            Asura_Network::SetReasonForDisconnection(ASURA_NDR_UNKNOWN);
            break;
        }
    }
    Asura_NetTransport_System::s_eClientConnectionState = CCS_NotConnected;
    Asura_Network::SetConnectionOkay(false);
    Asura_Network::SetWaitingForConnection(false);
    Asura_NetTransport_System::Platform_Client_ClientDisconnected(pxConnection);
} // pdbx: the closing brace's line entry is line 1519
























// match: 0x0106EBE0
void Asura_NetTransport_System::SocketError(Asura_NetSocket *pxSocket)
{
    ASURA_ASSERT(false, "fatal error on network socket");
    ASURA_ASSERT(pxSocket == s_pxSocket, "unexpected socket ptr");
    Asura_NetTransport_System::s_pxSocket = NULL;
    Asura_Network::SetConnectionOkay(false);
    Asura_Network::SetWaitingForConnection(false);
} // pdbx: the closing brace's line entry is line 1528


// match: 0x0106ED10
void Asura_NetTransport_System::PingCallback(Asura_NetConnection *pxConnection, int iLatency)
{
    Asura_Network_MachineInfo *pxMachineInfo;
    pxMachineInfo = Asura_NetTransport_System::GetMachineInfo(pxConnection);
    pxMachineInfo->SetPing(iLatency);
} // pdbx: the closing brace's line entry is line 1536
// match: 0x0106ED70
bool Asura_NetTransport_System::HandleMessage(Asura_NetAddress xAddress, unsigned short usPort, const char *pcMessage, int iLength)
{
    // pdbx: partial lift (9 of 40 instructions unrecognised)
    const unsigned short usMessageID = *reinterpret_cast<const unsigned short *>(pcMessage); // RULE-EXCEPTION: R4, wire packet buffer cast
    const char *pcMessageWithoutHeader = pcMessage + 4;
    const int iLengthWithoutHeader = iLength - 4;
    switch (usMessageID) {
    case 61457:
        Asura_NetTransport_System::HandleClientLatencies(pcMessageWithoutHeader, iLengthWithoutHeader);
        return true;
    }
    return Platform_HandleMessage(xAddress, usPort, pcMessage, iLength);
} // pdbx: the closing brace's line entry is line 1558









// match: 0x0106EE50
unsigned short Asura_NetTransport_System::ComputeChecksum(const void *pData, int iLength)
{
    unsigned int uLength;
    unsigned int uHash;
    unsigned int uChecksum;
    uLength = iLength;
    if (uLength > 2048u) {
        ASURA_ASSERT(false, "packet too long");
        return 0;
    }
    uHash = Asura_GetHashID_Binary(pData, uLength);
    uChecksum = (uHash >> 16 ^ uHash & 65535) & 65535;
    return static_cast<unsigned short>(uChecksum);
} // pdbx: the closing brace's line entry is line 1577


// match: 0x0106EF50
unsigned int Asura_NetTransport_System::SetTempGlobalBufferFromAsuraMessage(const Asura_Message *pxMessage)
{
    Asura_MessageHeader *pxHeader;
    unsigned int uHeaderSize;
    unsigned int uTotalSize;
    pxHeader = reinterpret_cast<Asura_MessageHeader *>(g_pcBufferPtr); // RULE-EXCEPTION: R4, wire packet buffer cast
    pxHeader->operator=(*pxMessage);
    uHeaderSize = 20u;
    uTotalSize = pxHeader->GetDataSize() + uHeaderSize;


    ASURA_ASSERTF(uTotalSize < ASURA_NETTRANSPORT_SYSTEM_BUFFERSIZE, "Packet buffer size too small for message %s - message will not be sent", Asura_Network::GetMsgIDDesc(pxMessage->GetMsgID()));
    if (uTotalSize >= 2048u) {
        return 0u;
    }
    Asura_Mem::Copy(g_pcBufferPtr + uHeaderSize, pxMessage->GetData(), pxHeader->GetDataSize());
    pxHeader->ChangeByteOrder();
    return uTotalSize;
} // pdbx: the closing brace's line entry is line 1601




// match: 0x0106F170
void Asura_NetTransport_System::SendAsuraMessage(Asura_NetConnection *pxConnection, const Asura_Message *pxMessage)
{
    unsigned int uTotalSize;
    uTotalSize = Asura_NetTransport_System::SetTempGlobalBufferFromAsuraMessage(pxMessage);
    pxConnection->Send(g_pcBufferPtr, uTotalSize, pxMessage->IsUsingGuaranteedDelivery());
    pxConnection->CheckBufferIntegrity();
} // pdbx: the closing brace's line entry is line 1608
// match: 0x0106F200
bool Asura_NetTransport_System::ShouldAddMessageToQueue(unsigned int uMsgID)
{
    if (Asura_Network::IsReadyForMessages()) {
        return Asura_NetTransport_System::Project_ShouldAddMessageToQueue(uMsgID);
    }
    switch (uMsgID) {
    case 157:
        return true;
    default:
        return false;
    }
} // pdbx: the closing brace's line entry is line 1629







// match: 0x0106F290
bool Asura_NetTransport_System::GetOutgoingBufferState(unsigned int uPlayerGuid)
{
    float fResult = -1.0f;
    int xMachine = Asura_Network::GetMachineForPlayer(uPlayerGuid, false);
    Asura_Network_MachineInfo *pxMachineInfo = Asura_NetTransport_System::GetMachineInfoFromIndex(xMachine);

    ASURA_ASSERT(pxMachineInfo, "");
    if (pxMachineInfo != NULL) {
        Asura_NetConnection *pxConnection = pxMachineInfo->GetConnectionHandle();

        ASURA_ASSERT(pxConnection, "");
        if (pxConnection != NULL) {
            fResult = pxConnection->GetOutgoingBuffer().GetBufferUsage();
        }
    }
    return dbg_fOutgoingBufferStateUsageThreshold > fResult;
} // pdbx: the closing brace's line entry is line 1649



// match: 0x0106F430
void Asura_NetTransport_System::UpdateBandwidthStats()
{
    float fCurrentTime = Asura_Timers::GetLocalUnscaledTime();
    float fTimeSinceLastBandwidthCalculation = fCurrentTime - Asura_NetTransport_System::s_fTimeOfLastBandwidthCalculation;
    if (fTimeSinceLastBandwidthCalculation > Asura_NetTransport_System::s_fTimeBetweenBandwidthCalculations) {
        unsigned int uSentCount = 0u;
        unsigned int uReceivedCount = 0u;
        for (unsigned int u = 0; u < Asura_NetTransport_System::s_uMaxNumberOfMachines; ++u) {
            Asura_Network_MachineInfo &xMachineInfo = Asura_NetTransport_System::s_pxMachineInfo[u];
            if (xMachineInfo.IsValid()) {
                unsigned int uMachineSent = 0u;
                unsigned int uMachineReceived = 0u;
                xMachineInfo.GetAndClearBytes(Asura_Timers::GetLocalUnscaledTime(), uMachineSent, uMachineReceived);
                uSentCount = uSentCount + uMachineSent;
                uReceivedCount = uReceivedCount + uMachineReceived;
            }
        }
        float fSentThisPeriod = static_cast<float>(uSentCount);
        float fReceivedThisPeriod = static_cast<float>(uReceivedCount);
        fSentThisPeriod = Asura_NetTransport_System::s_uDirectSendBytes + fSentThisPeriod;
        Asura_NetTransport_System::s_uDirectSendBytes = 0u;
        fReceivedThisPeriod = Asura_NetTransport_System::s_uDirectReceiveBytes + fReceivedThisPeriod;
        Asura_NetTransport_System::s_uDirectReceiveBytes = 0u;
        Asura_NetTransport_System::s_uSendBPS = Asura_Maths::FloatToInt(fSentThisPeriod / fTimeSinceLastBandwidthCalculation);
        Asura_NetTransport_System::s_uReceiveBPS = Asura_Maths::FloatToInt(fReceivedThisPeriod / fTimeSinceLastBandwidthCalculation);
        if (Asura_NetTransport_System::s_uSendBPS > Asura_NetTransport_System::s_uPeakSendBPS) {
            Asura_NetTransport_System::s_uPeakSendBPS = Asura_NetTransport_System::s_uSendBPS;
        }
        if (Asura_NetTransport_System::s_uReceiveBPS > Asura_NetTransport_System::s_uPeakReceiveBPS) {
            Asura_NetTransport_System::s_uPeakReceiveBPS = Asura_NetTransport_System::s_uReceiveBPS;
        }






        Asura_NetTransport_System::s_fTimeOfLastBandwidthCalculation = fCurrentTime;
    }
}





















































// match: 0x0106F8E0
void Asura_NetTransport_System::HandleClientLatencies(const char *pcMessage, int iLength)
{
    const Asura_Network_LatencyData *pxLatencies = reinterpret_cast<const Asura_Network_LatencyData *>(pcMessage); // RULE-EXCEPTION: R4, wire packet buffer cast
    for (unsigned int uRecord = 0; iLength > 0; ++uRecord, iLength -= sizeof(Asura_Network_LatencyData)) {
        unsigned int uGuid = pxLatencies[uRecord].uGuid;
        short sLatency = pxLatencies[uRecord].sLatency;
        Asura_Lobby_System::SetPlayerLatencyByGuid(uGuid, sLatency);
    }
} // pdbx: the closing brace's line entry is line 1757


// match: 0x0106F990
// stop: CRC relocation CRC differs on $LN/ucIgnore labels; bytes identical
void Asura_NetTransport_System::SendLatenciesToClients()
{
    // pdbx: partial lift (2 of 226 instructions unrecognised)
    if (Asura_Network::IsExternalNetworkActive()) {
        if (Asura_Network::IsServer() && Asura_NetTransport_System::s_pxMachineInfo != NULL) {
            ASURA_ASSERT(s_pxLatencyDataScratch, "No data scratchpad, can't send latencies");
            if (Asura_NetTransport_System::s_pxLatencyDataScratch == NULL) {
                return;
            }
            unsigned int uNumMachines = Asura_Network::GetNumberOfMachines() - 1;
            unsigned int uTimeBetweenSends = dbg_uPingInterval / Asura_Maths::Max<unsigned int>(uNumMachines, 1);
            if (Asura_NetTransport_System::s_uLastLatencySendTime + uTimeBetweenSends < Asura_Timers::GetMSecsSinceStart()) {
                unsigned int uNumPlayers = Asura_Network::GetNumberOfPlayers();



                ASURA_ASSERT(uNumPlayers <= Asura_Network::GetMaxNumberOfPlayers(), "too many players to send pings");
                if (uNumPlayers != 0u) {
                    if (uNumPlayers <= Asura_Network::GetMaxNumberOfPlayers()) {
                        Asura_Network_LatencyData *pxRecords = Asura_NetTransport_System::s_pxLatencyDataScratch;
                        unsigned int uSizeOfRecords = uNumPlayers * sizeof(Asura_Network_LatencyData);
                        Asura_Mem::Set(pxRecords, 0, uSizeOfRecords);
                        for (unsigned int uPlayers = 0; uPlayers < uNumPlayers; ++uPlayers) {
                            pxRecords[uPlayers].uGuid = Asura_Network::GetPlayerGuid(uPlayers);
                            int xMachine = Asura_Network::GetMachineForPlayer(pxRecords[uPlayers].uGuid, true);
                            if (xMachine != 0) {
                                pxRecords[uPlayers].sLatency = static_cast<short>(Asura_NetTransport_System::GetLatencyForMachine(xMachine));
                            } else {
                                pxRecords[uPlayers].sLatency = 0;
                            }
                        }
                        Asura_NetTransport_System::HandleClientLatencies(reinterpret_cast<const char *>(pxRecords), uSizeOfRecords); // RULE-EXCEPTION: R4, wire packet buffer cast



                        if (uNumMachines != 0u) {
                            unsigned int uMachine = Asura_NetTransport_System::s_uLastLatencySendMachine + 1;
                            while ((1 & 1) != 0) {
                                if (uMachine >= Asura_NetTransport_System::s_uMaxNumberOfMachines) {
                                    uMachine = 0u;
                                }

                                Asura_Network_MachineInfo &xMachineInfo = Asura_NetTransport_System::s_pxMachineInfo[uMachine];
                                if (xMachineInfo.IsValid()) {











                                    ASURA_ASSERT((uNumMachines == 1) || uMachine != s_uLastLatencySendMachine, "Not enough machines?");


                                    xMachineInfo.GetConnectionHandle()->SendSimple(61457, false, reinterpret_cast<const char *>(pxRecords), uSizeOfRecords); // RULE-EXCEPTION: R4, wire packet buffer cast


                                    Asura_NetTransport_System::s_uLastLatencySendMachine = uMachine;
                                    break;
                                } else {
                                    if (uMachine == Asura_NetTransport_System::s_uLastLatencySendMachine) {

                                        ASURA_ASSERT(false, "No valid machines?");
                                        break;
                                    }
                                }
                                uMachine = uMachine + 1;
                            }
                        }

                        Asura_NetTransport_System::s_uLastLatencySendTime = Asura_Timers::GetMSecsSinceStart();
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1838
// match: 0x0106FE10
bool Asura_NetTransport_System::SendMessageToAddress(const void *pMessage, int iLength, Asura_NetAddress xAddress, bool bEncrypted)
{
    return SendMessageToAddressAndPort(pMessage, iLength, xAddress, s_usPort, bEncrypted); }
// match: 0x0106FEA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_NetTransport_System::SendMessageToAddressAndPort(const void *pMessage, int iLength, Asura_NetAddress xAddress, unsigned short usPort, bool bEncrypted) {
    ASURA_ASSERT(s_pxSocket, "No socket or not initialised yet?");
    ASURA_ASSERT(pMessage && iLength, "No message");
    if (Asura_NetTransport_System::s_pxSocket == NULL) {
        return false;
    }



    char *pcFullMessage = new char[iLength + 4];
    *reinterpret_cast<unsigned short *>(pcFullMessage) = 0; // RULE-EXCEPTION: R4, wire packet buffer cast
    *reinterpret_cast<unsigned short *>(pcFullMessage + 2) = Asura_NetTransport_System::ComputeChecksum(pMessage, iLength); // RULE-EXCEPTION: R4, wire packet buffer cast
    Asura_Mem::Copy(pcFullMessage + 4, pMessage, iLength);
    bool bSuccess = s_pxSocket->Send(xAddress, usPort, pcFullMessage, iLength + 4, bEncrypted);
    Asura_NetTransport_System::AddDirectSendBytes(iLength + 4);
    delete[] pcFullMessage;
    return bSuccess;
} // pdbx: the closing brace's line entry is line 1865







// match: 0x010700C0
unsigned int Asura_NetTransport_System::GetIdleTimeForMachine(unsigned int uMachine)
{
    ASURA_ASSERT(uMachine < s_uMaxNumberOfMachines, "invalid machine index");
    if (Asura_NetTransport_System::s_pxMachineInfo != NULL) {
        const Asura_Network_MachineInfo *pxInfo = &Asura_NetTransport_System::s_pxMachineInfo[uMachine];
        return pxInfo->GetIdleTime();
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 1881

// match: 0x01070190
void Asura_NetTransport_System::SetConnectionsTimeOutLimit(unsigned int uTimeInMS)
{
    __Asura_OutputToDebugger("Asura_NetTransport_System : Connection Timeout limit set to %d secs.\n", uTimeInMS / 1000);
    Asura_NetTransport_System::s_uNetConnectionTimeOut = uTimeInMS;
} // pdbx: the closing brace's line entry is line 1888

// match: 0x01070200
unsigned int Asura_NetTransport_System::GetConnectionsTimeOutLimit()
{
    return Asura_NetTransport_System::s_uNetConnectionTimeOut;
} // pdbx: the closing brace's line entry is line 1893
// match: 0x01070240
bool Asura_NetTransport_System::CanConnectionsTimeOut()
{
    return Asura_NetTransport_System::IsConnectionsTimeOutEnabled() && Asura_NetTransport_System::s_uNetConnectionTimeOut > 0u;
} // pdbx: the closing brace's line entry is line 1898
// match: 0x010702C0
bool Asura_NetTransport_System::IsConnectionsTimeOutEnabled()
{
    return Asura_NetTransport_System::s_bDoConnectionTimeouts;
} // pdbx: the closing brace's line entry is line 1903
// match: 0x01070300
void Asura_NetTransport_System::SetConnectionsTimeOutEnabled(bool bOnOff)
{
    __Asura_OutputToDebugger("Asura_NetTransport_System : Connection Timeout enabled : (%s).\n", bOnOff ? "true" : "false");
    Asura_NetTransport_System::s_bDoConnectionTimeouts = bOnOff;
} // pdbx: the closing brace's line entry is line 1910
// match: 0x01070390
// stop: CRC relocation CRC differs on $LN labels; bytes identical
unsigned int Asura_NetTransport_System::GetIdleTime()
{
    // pdbx: partial lift (1 of 49 instructions unrecognised)
    unsigned int uIdleTime;
    unsigned int uLowestIdleTime;
    unsigned int u;
    Asura_Network_MachineInfo *pxMachineInfo;
    uIdleTime = 0u;
    if (Asura_NetTransport_System::s_uMaxNumberOfMachines <= 1u) {
        if (Asura_NetTransport_System::s_pxMachineInfo != NULL) {
            if (Asura_NetTransport_System::s_pxMachineInfo->IsValid()) {
                uIdleTime = Asura_NetTransport_System::s_pxMachineInfo->GetIdleTime();
            }
        }
    } else {
        uLowestIdleTime = 0xFFFFFFFF;
        u = 1u;
        for (; u < Asura_NetTransport_System::s_uMaxNumberOfMachines; u = u + 1) {
            pxMachineInfo = &Asura_NetTransport_System::s_pxMachineInfo[u];
            if (pxMachineInfo != NULL && pxMachineInfo->IsValid()) {
                uLowestIdleTime = Asura_Maths::Min<unsigned int>(uLowestIdleTime, pxMachineInfo->GetIdleTime());
            }
        }
        if (uLowestIdleTime < 0xFFFFFFFFu) {
            uIdleTime = uLowestIdleTime;
        }
    }
    return uIdleTime;
} // pdbx: the closing brace's line entry is line 1946







// match: 0x01070500
// stop: CRC relocation CRC differs on $LN jump-table labels; bytes identical
bool Asura_NetTransport_System::GetMsgIDDesc(unsigned int uMsgID, const char **pszDesc)
{
    // pdbx: partial lift (2 of 87 instructions unrecognised)
    static char acBuffer[32];
    Asura_PrintfToBfr(acBuffer, "[misc (%d)]", 32u, true, uMsgID);
    *pszDesc = acBuffer;
    switch (uMsgID) {
    case 1: *pszDesc = "ASURA_MSG_INITIALISE"; return true;
    case 61440: *pszDesc = "ASURA_NETTRANSPORT_MSG_ENUMHOSTS"; return true;
    case 61441: *pszDesc = "ASURA_NETTRANSPORT_MSG_HOSTREPLY"; return true;
    case 61442: *pszDesc = "ASURA_NETTRANSPORT_MSG_CONNECTION_REQUEST"; return true;
    case 61443: *pszDesc = "ASURA_NETTRANSPORT_MSG_CONNECTION_ACCEPT"; return true;
    case 61444: *pszDesc = "ASURA_NETTRANSPORT_MSG_CONNECTION_REJECT"; return true;
    case 61445: *pszDesc = "ASURA_NETTRANSPORT_MSG_CONNECTION_CLOSE"; return true;
    case 61446: *pszDesc = "ASURA_NETTRANSPORT_MSG_KEEPALIVE"; return true;
    case 61447: *pszDesc = "ASURA_NETTRANSPORT_MSG_PING"; return true;
    case 61448: *pszDesc = "ASURA_NETTRANSPORT_MSG_PONG"; return true;
    case 61449: *pszDesc = "ASURA_NETTRANSPORT_MSG_ACK"; return true;
    case 61450: *pszDesc = "ASURA_NETTRANSPORT_MSG_CHALLENGE_REQUEST"; return true;
    case 61451: *pszDesc = "ASURA_NETTRANSPORT_MSG_CHALLENGE_RESPONSE"; return true;
    case 61452: *pszDesc = "ASURA_NETTRANSPORT_MSG_NETSIM_SETTINGS"; return true;
    case 61455: *pszDesc = "ASURA_NETTRANSPORT_MSG_CLIENTLIST"; return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 1982

























// match: 0x01070730
Asura_Network_SessionInfo::Asura_Network_SessionInfo(Asura_NetAddress xAddress, unsigned short usHostPort, unsigned int uPing, unsigned int uServerSessionID, const void *pLobbyData, unsigned int uLobbyDataSize, const void *pPlatformData, unsigned int uPlatformDataSize, const void *pSessionData, unsigned int uSessionDataSize, const wchar_t *pszSessionName, unsigned char ucNumPlayers, unsigned char ucMaxPlayers) : m_xHostAddr(xAddress), m_usHostPort(usHostPort), m_usHostQosPort(0)
{
    m_fLastUpdateTime = Asura_Timers::GetLocalUnscaledTime();
    m_uPing = uPing;
    m_uServerSessionID = uServerSessionID;
    m_uPlatformDataSize = uPlatformDataSize;
    m_uSessionDataSize = uSessionDataSize;
    m_uLobbyDataSize = uLobbyDataSize;
    m_ucNumPlayers = ucNumPlayers;
    m_ucMaxPlayers = ucMaxPlayers;


    m_pPlatformData = Asura_Allocate(uPlatformDataSize, __FILE__, __LINE__, 0u);
    Asura_Mem::Copy(m_pPlatformData, pPlatformData, uPlatformDataSize);

    m_pSessionData = Asura_Allocate(uSessionDataSize, __FILE__, __LINE__, 0u);
    Asura_Mem::Copy(m_pSessionData, pSessionData, uSessionDataSize);

    m_pLobbyData = Asura_Allocate(uLobbyDataSize, __FILE__, __LINE__, 0u);
    Asura_Mem::Copy(m_pLobbyData, pLobbyData, uLobbyDataSize);
    Asura_PrintfToBfr(m_wszSessionName, L"%s", 32u, true, pszSessionName);
} // pdbx: the closing brace's line entry is line 2023

// match: 0x01070910
Asura_Network_SessionInfo::~Asura_Network_SessionInfo()
{
    Asura_Deallocate(m_pPlatformData, __FILE__, __LINE__);
    Asura_Deallocate(m_pSessionData, __FILE__, __LINE__);
    Asura_Deallocate(m_pLobbyData, __FILE__, __LINE__);
} // pdbx: the closing brace's line entry is line 2030







// match: 0x010709D0
void Asura_Network_SessionInfo::Refresh(unsigned int uPing, const void *pPlatformData, unsigned int uPlatformDataSize, const void *pSessionData, unsigned int uSessionDataSize, const wchar_t *pszSessionName, unsigned char ucNumPlayers, unsigned char ucMaxPlayers)
{
    ASURA_ASSERT(uPlatformDataSize == m_uPlatformDataSize, "Platform data size changed!");
    if (uPlatformDataSize != m_uPlatformDataSize) {
        return;
    }


    ASURA_ASSERT(uSessionDataSize == m_uSessionDataSize, "Session data size changed!");
    if (uSessionDataSize != m_uSessionDataSize) {
        return;
    }
    m_fLastUpdateTime = Asura_Timers::GetLocalUnscaledTime();
    m_uPing = uPing;
    Asura_Mem::Copy(m_pPlatformData, pPlatformData, uPlatformDataSize);
    Asura_Mem::Copy(m_pSessionData, pSessionData, uSessionDataSize);
    Asura_PrintfToBfr(m_wszSessionName, L"%s", 32u, true, pszSessionName);
    m_ucNumPlayers = ucNumPlayers;
    m_ucMaxPlayers = ucMaxPlayers;
} // pdbx: the closing brace's line entry is line 2063







// match: 0x01070B90
Asura_Network_MachineInfo *Asura_NetTransport_System::GetMachineInfo(Asura_NetConnection *pxConnection)
{
    Asura_Network_MachineInfo *pxData;
    pxData = pxConnection->GetMachineInfo();
    if (pxData != NULL) {


        ASURA_ASSERT(pxData->GetConnectionHandle() == pxConnection, "machine/connection mismatch");
    }
    return pxData;
} // pdbx: the closing brace's line entry is line 2077

// match: 0x01070C50
Asura_Network_MachineInfo *Asura_NetTransport_System::GetMachineInfoFromIndex(unsigned int uMachine)
{
    ASURA_ASSERT(uMachine < s_uMaxNumberOfMachines, "invalid machine handle");
    return &Asura_NetTransport_System::s_pxMachineInfo[uMachine];
} // pdbx: the closing brace's line entry is line 2084
// match: 0x01070D00
unsigned int Asura_NetTransport_System::GetMachineIndexFromInfo(const Asura_Network_MachineInfo *pxMachine)
{
    // pdbx: partial lift (2 of 33 instructions unrecognised)
    unsigned int uIndex;
    uIndex = static_cast<unsigned int>(pxMachine - Asura_NetTransport_System::s_pxMachineInfo);
    if (uIndex > Asura_NetTransport_System::s_uMaxNumberOfMachines) {
        ASURA_ASSERT(false, "Invalid machine.");
        return 0xFFFFFFFFu;
    }
    return uIndex;
} // pdbx: the closing brace's line entry is line 2097

// match: 0x01070DD0
void Asura_Network_MachineInfo::SetConnectionHandle(Asura_NetConnection *pxConnection)
{
    ASURA_ASSERT(!IsValid(), "overwriting valid connection");
    m_pxConnectionHandle = pxConnection;
    m_pxConnectionHandle->SetMachineInfo(this);
} // pdbx: the closing brace's line entry is line 2104
// match: 0x01070EF0
void Asura_Network_MachineInfo::ClearConnection()
{
    if (m_pxConnectionHandle != NULL) {
        m_pxConnectionHandle->SetMachineInfo(NULL);
        m_pxConnectionHandle = NULL;
    }
    m_uPing = 999u;
    m_uSentBytes = 0u;
    m_uRecvBytes = 0u;
    m_uNumRetries = 0u;
    m_uNumAcks = 0u;
} // pdbx: the closing brace's line entry is line 2118

// match: 0x01070FA0
unsigned int Asura_Network_MachineInfo::GetIdleTime() const
{
    if (!IsValid()) {
        return 0u;
    }
    return m_pxConnectionHandle->GetIdleTime();
} // pdbx: the closing brace's line entry is line 2128


// match: 0x01071010
void Asura_Network_MachineInfo::ResetPacketLossStats()
{
    m_uNumRetries = 0u;
    m_uNumAcks = 0u;
} // pdbx: the closing brace's line entry is line 2134

// pdbx: globals the PDB places in Asura_NetTransport_System.obj (their lines are not recorded):
//   0x0197F9F0  const float fTIME_BETWEEN_BANDWIDTH_CALCULATIONS;
//   0x01A2F2F8  unsigned int dbg_uPingInterval;
//   0x01A2F2FC  float dbg_fEnumHostsRefreshTime;
//   0x01A2F300  float dbg_fEnumHostsExpiryTime;
//   0x01A2F304  float dbg_fOutgoingBufferStateUsageThreshold;
//   0x01A2F308  bool Asura_NetTransport_System::s_bSocketCreatedByANTS;
//   0x01A2F30C  unsigned int Asura_NetTransport_System::s_uNetConnectionTimeOut;
//   0x01A2F310  unsigned int Asura_NetTransport_System::s_uMaxPlayersPerMachine;
//   0x01A2F314  char *g_pcBufferPtr;
//   0x01BCDB38  int g_aiBuffer[512];
//   0x01BCE338  Asura_NetAddress Asura_NetTransport_System::s_xAddressToConnectTo;
//   0x01BCE348  float Asura_NetTransport_System::s_fLastSessionRequestBroadcastTime;
//   0x01BCE34C  Asura_Network_SessionInfo **Asura_NetTransport_System::s_ppxSessionsStorage;
//   0x01BCE350  Asura_Network_LatencyData *Asura_NetTransport_System::s_pxLatencyDataScratch;
//   0x01BCE354  unsigned int Asura_NetTransport_System::s_uLastLatencySendMachine;
//   0x01BCE358  unsigned int Asura_NetTransport_System::s_uLastLatencySendTime;
//   0x01BCE35C  unsigned int Asura_NetTransport_System::s_uServerChallengeTime;
//   0x01BCE360  unsigned int Asura_NetTransport_System::s_auServerChallenge[2];
//   0x01BCE368  unsigned int Asura_NetTransport_System::s_uDirectReceiveBytes;
//   0x01BCE36C  unsigned int Asura_NetTransport_System::s_uDirectSendBytes;
//   0x01BCE370  unsigned int Asura_NetTransport_System::s_uPeakReceiveBPS;
//   0x01BCE374  unsigned int Asura_NetTransport_System::s_uPeakSendBPS;
//   0x01BCE378  unsigned int Asura_NetTransport_System::s_uReceiveBPS;
//   0x01BCE37C  unsigned int Asura_NetTransport_System::s_uSendBPS;
//   0x01BCE380  unsigned int Asura_NetTransport_System::s_uServerSessionID;
//   0x01BCE384  float Asura_NetTransport_System::s_fTimeOfLastBandwidthCalculation;
//   0x01BCE388  unsigned int Asura_NetTransport_System::s_uNumberOfActiveSessions;
//   0x01BCE38C  bool g_bDisplayStats;
//   0x01BCE38D  bool Asura_NetTransport_System::s_bDoConnectionTimeouts;
//   0x01BCE38E  bool Asura_NetTransport_System::s_bServerReportingOn;
//   0x01BCE38F  bool Asura_NetTransport_System::s_bPortSetExternally;
//   0x01BCE390  unsigned int Asura_NetTransport_System::s_uInitialiseCount;
//   0x01BCE394  Asura_NetSocket *Asura_NetTransport_System::s_pxSocket;
//   0x01BCE398  unsigned short Asura_NetTransport_System::s_usPort;
//   0x01BCE39C  unsigned short Asura_NetTransport_System::s_usServerPort;
//   0x01BCE3A0  int Asura_NetTransport_System::s_iNetAdapter;
//   0x01BCE3A4  unsigned int Asura_NetTransport_System::s_uPasswordHash;
//   0x01BCE3A8  unsigned char *Asura_NetTransport_System::s_pucSessionData;
//   0x01BCE3AC  unsigned int Asura_NetTransport_System::s_uSessionDataSize;
//   0x01BCE3B0  Asura_Network_MachineInfo *Asura_NetTransport_System::s_pxMachineInfo;
//   0x01BCE3B4  unsigned int Asura_NetTransport_System::s_uMaxNumberOfMachines;
//   0x01BCE3B8  Asura_NetTransport_System::ClientConnectionState Asura_NetTransport_System::s_eClientConnectionState;
//   0x01BCE3BC  int Asura_NetTransport_System::s_iPacketHeaderSize;

// pdbx: functions the PDB places in Asura_NetTransport_System.obj whose lines are in other files (or that have none):
//   0x0106A360  Asura_HashTree_Node::Asura_HashTree_Node  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:35
//   0x01069450  Asura_HashTree::Asura_HashTree  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:62
//   0x010696C0  Asura_HashTree::~Asura_HashTree  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:81
//   0x01069B70  Asura_HashTree::Reset  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:89
//   0x0106A030  Asura_HashTree::FindNodeIndexByHash  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:125
//   0x0106A540  Asura_HashTree::DeleteNodeByHash  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:187
//   0x01069780  Asura_HashTree::FreeAll  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:283
//   0x010697E0  Asura_HashTree::FreeAllRecursive  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:288
//   0x0106A5F0  Asura_HashTree::FindNodeByIndexRecursive  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:317
//   0x0106A6B0  Asura_HashTree::DeleteNodeByHashInternal  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:341
//   0x0106C5B0  Asura_DebugText::IncrementDefaultTextY  c:\sourcecode\asura_root\asura\independent\debugging\asura_debugtext.h:83
//   0x0106C3F0  Asura_InternetSimulation::GetSettings  c:\sourcecode\asura_root\asura\independent\network\asura_internetsimulation.h:62
//   0x0106F0A0  Asura_MessageHeader::operator=  c:\sourcecode\asura_root\asura\independent\network\asura_messageheader.h:66
//   0x01070EA0  Asura_NetConnection::SetMachineInfo  c:\sourcecode\asura_root\asura\independent\network\asura_netconnection.h:90
//   0x0106EBA0  Asura_NetConnection::GetCloseReason  c:\sourcecode\asura_root\asura\independent\network\asura_netconnection.h:96
//   0x0106C5F0  Asura_NetLinkManager::GetApproxUploadBandwidth  c:\sourcecode\asura_root\asura\independent\network\asura_netlinkmanager.h:189
//   0x0106C630  Asura_NetLinkManager::GetApproxDownloadBandwidth  c:\sourcecode\asura_root\asura\independent\network\asura_netlinkmanager.h:190
//   0x0106BCD0  Asura_NetSocket::Bind  c:\sourcecode\asura_root\asura\independent\network\asura_netsocket.h:52
//   0x0106C950  Asura_NetSocket::SetListening  c:\sourcecode\asura_root\asura\independent\network\asura_netsocket.h:68
//   0x0106BD60  Asura_NetSocket::IsConnected  c:\sourcecode\asura_root\asura\independent\network\asura_netsocket.h:69
//   0x0106BDA0  Asura_NetSocket::GetPort  c:\sourcecode\asura_root\asura\independent\network\asura_netsocket.h:74
//   0x010693F0  Asura_Network_Buffer_Entry::Asura_Network_Buffer_Entry  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:167
//   0x01069580  Asura_Network_Buffer_Entry::~Asura_Network_Buffer_Entry  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:171
//   0x010695D0  Asura_Network_Buffer_Entry::DeleteBuffer  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:175
//   0x01069A10  Asura_Network_Buffer_Entry::RemoveEntry  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:179
//   0x01069A70  Asura_Network_Buffer_Entry::IsValid  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:185
//   0x0106D7D0  Asura_NetTransport_System::IsInitialised  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:299
//   0x0106BC90  Asura_NetTransport_System::GetPort  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:374
//   0x0106BFA0  Asura_NetTransport_System::GetNetAdapterIP  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:386
//   0x0106B830  Asura_Network_MachineInfo::Asura_Network_MachineInfo  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:651
//   0x0106C360  Asura_Network_MachineInfo::GetTimeOfLastPing  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:667
//   0x0106C3A0  Asura_Network_MachineInfo::SetTimeOfLastPing  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:668
//   0x0106DE60  Asura_Network_MachineInfo::InitPing  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:670
//   0x0106F700  Asura_Network_MachineInfo::GetAndClearBytes  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:708
//   0x0106D810  Asura_Network_SessionInfo::GetLastUpdateTime  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:878
//   0x0106E660  Asura_Network::SetWaitingForConnection  c:\sourcecode\asura_root\asura\independent\network\asura_network.h:205
//   0x0106EB60  Asura_Network::GetReasonForDisconnection  c:\sourcecode\asura_root\asura\independent\network\asura_network.h:313
//   0x0106D750  Asura_Network_Session_System::IsInitialised  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:165
//   0x0106D790  Asura_Network_Session_System::SetNumberOfSessions  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:173
//   0x0106E820  Asura_NetPlayerID::FillWithLocalPlayer  c:\sourcecode\asura_root\asura\independent\network\asura_networkutilities.h:118
//   0x0106E7D0  Asura_Lobby_GameConnectData::Fill  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby_types.h:73
//   0x01071060  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x01071140  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x010710D0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x0106F860  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x01069650  Asura_HashTree::`scalar deleting destructor'  (no line entries)
