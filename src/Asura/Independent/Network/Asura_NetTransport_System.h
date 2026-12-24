#pragma once

#include "Network/Asura_Network_Session.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Asura_Platform_NetSocket.h"

class Asura_HashTree;
class Asura_Message;
class Asura_NetConnection;
class Asura_NetSocket;
class Asura_Network_ConnectData;
struct Asura_Network_LatencyData;
class Asura_Network_MachineInfo;
class Asura_Network_SessionData;
class Asura_Network_SessionInfo;

// guess: Asura_Close_Reason: read by 174 modules; narrowest common header (189 readers)
// pdbx: 0x9AE3, 4 bytes
enum Asura_Close_Reason {
    ASURA_CLOSE_LOCAL = 0,
    ASURA_CLOSE_REMOTE = 1,
    ASURA_CLOSE_ERROR_COMMUNICATION = 2,
    ASURA_CLOSE_ERROR_SOCKETERROR = 3,
    ASURA_CLOSE_ERROR_OUTOFMEMORY = 4,
    ASURA_CLOSE_ERROR_BUFFERFULL = 5,
    ASURA_CLOSE_ERROR_HOSTUNREACHABLE = 6,
    ASURA_CLOSE_ERROR_MESSAGETOOLARGE = 7,
    ASURA_CLOSE_ERROR_WRONGVERSION = 8,
    ASURA_CLOSE_ERROR_CHECKSUM = 9,
};


































































































































// pdbx: 0x9B33, 16 bytes
class Asura_Network_Buffer_Entry {
    friend class Asura_Network_Buffer;
public:

    // match: 0x010693F0
    Asura_Network_Buffer_Entry() : m_uSendTime(0u), m_pcBuffer(NULL), m_uBufferSize(0u) {
    }

    // match: 0x01069580
    ~Asura_Network_Buffer_Entry() {
        DeleteBuffer();
    }
    // match: 0x010695D0
    void DeleteBuffer() {
        if (m_pcBuffer != NULL) { delete[] m_pcBuffer; }
    }
    // match: 0x01069A10
    void RemoveEntry() {
        m_uSendTime = m_uBufferSize = 0u;
        m_pcBuffer = NULL;
    }

    // match: 0x01069A70
    bool IsValid() const {

        ASURA_ASSERT(m_usSN == *(unsigned short*)m_pcBuffer, "Serial number does not match buffer; buffer possibly deleted?");

        return m_uBufferSize != 0u && m_pcBuffer != NULL && *(unsigned short*)m_pcBuffer != 0u;
    }

    unsigned int GetSendTime() const { return m_uSendTime; } // match: 0x0103C8B0
    unsigned int GetBufferSize() const { return m_uBufferSize; } // match: 0x0103C8F0
    const char *GetBuffer() const { return m_pcBuffer; } // match: 0x0103C930
private:
    /* 0x0000 */ unsigned int m_uSendTime;
    /* 0x0004 */ char *m_pcBuffer;
    /* 0x0008 */ unsigned int m_uBufferSize;
    /* 0x000C */ unsigned short m_usSN;
};





// pdbx: 0x9B47, 2068 bytes
class Asura_Network_Buffer {
public:
    Asura_Network_Buffer();
    ~Asura_Network_Buffer();
    void Reset();
    void RemoveMessage(unsigned short usSN);
    bool AddMessage(unsigned int uSendTime, char *pcMessage, unsigned int uMessageLength);
    const Asura_Network_Buffer_Entry *GetMessageA(unsigned int uIndex) const;












    unsigned int GetNumberOfEntries() const { return m_uNumberOfMessages; } // match: 0x0103C970


    // match: 0x01044E00
    float GetBufferUsage() const { return m_fCurrentBufferUsage; }
    float GetPeakBufferUsage(bool bReset) const;
    void CheckIntegrity() const;
    void PrintContentsToDebugger() const;
private:
    void CalculateBufferUsage();
    /* 0x0000 */ Asura_HashTree *m_pxIndexTree;
    /* 0x0004 */ Asura_Network_Buffer_Entry m_axMessageBuffer[128];
    /* 0x0804 */ unsigned int m_uNumberOfMessages;
    /* 0x0808 */ unsigned int m_uTotalMessageSize;
    /* 0x080C */ float m_fCurrentBufferUsage;
    /* 0x0810 */ mutable float m_fPeakBufferUsage;
};










































// pdbx: 0x9BA0, 1 bytes
class Asura_NetTransport_System {
    friend class Asura_NetConnection;
public:
    enum ClientConnectionState {
        CCS_NotConnected = 0,
        CCS_WaitingForNatNeg = 1,
        CCS_ReadyToConnect = 2,
        CCS_WaitingForConnection = 3,
        CCS_Connected = 4,
        NumClientConnectionStates = 5,
    };

    static bool IsInitialised() { return s_uInitialiseCount != 0u; } // match: 0x0106D7D0
    static bool IsGameNetworkingInitialised() { return s_pxMachineInfo != NULL; } // match: 0x01041D20
    static void Initialise();
    static void InitialiseGameNetworking();
    static void ShutdownGameNetworking();
    static void Shutdown();
    static void Update();
    static void EndOfFrame();
    static void AddConsoleCmdsAndVars();
    static void UpdateSocket();
    static void StartSessionManager(bool bUseCustomSocket);
    static void StopSessionManager();
    static void UpdateLANSessions();
    static bool StartServerAndHostSession(bool bInternetGame);
    static void StopServer();
    static void SetServerLANReporting(bool bEnable);
    static void SendMessageToClient(unsigned int uMachine, const Asura_Message *pxMessage);
    static void SendMessageToAllClients(const Asura_Message *pxMessage);
    static void SetServerName(const wchar_t *wszServerName);
    static void SetSessionData(const Asura_Network_SessionData *, unsigned int);
    static unsigned int GetLatencyForMachine(unsigned int uMachine);
    static float GetPacketLossPercentForMachine(unsigned int uMachine);
    static void CloseConnection(unsigned int uMachine, float fTime);
    static void SetConnectionsTimeOutLimit(unsigned int uTimeInMS);
    static unsigned int GetConnectionsTimeOutLimit();
    static bool CanConnectionsTimeOut();
    static bool IsConnectionsTimeOutEnabled();
    static void SetConnectionsTimeOutEnabled(bool bOnOff);
    static unsigned int GetIdleTimeForMachine(unsigned int uMachine);
    static unsigned int GetIdleTime();
    static void StartClient(Asura_NetAddress xAddress);
    static void StopClient();
    static void ConnectToSession(unsigned int);
    static void SendMessageToServer(const Asura_Message *pxMessage);
    static unsigned int GetLatency();
    static float GetPacketLossPercent();
    static unsigned int GetNumberOfActiveSessions();
    static Asura_NetSocket *GetSocket();
    static void CloseSocket();
    static bool NeedToCloseSocketManually();






























    static bool HasSocket() { return s_pxSocket != 0; } // match: 0x013FEDD0
#ifdef SetPort
#undef SetPort
#endif
    static void SetPort(unsigned short usPort) { s_usPort = usPort; s_bPortSetExternally = usPort != 0; } // match: 0x010ADA80
    static unsigned short GetPort() { return s_usPort; } // match: 0x0106BC90

    static void SetServerPort(unsigned short uPort) { s_usServerPort = uPort; } // match: 0x013F92C0
    static unsigned short GetServerPort();
    static void SetNetAdapter(int);
    static int GetNetAdapter();






    static unsigned int GetNetAdapterIP(int iAdapter) { return Platform_GetNetAdaptorIP(iAdapter); } // match: 0x0106BFA0
    static const char *GetNetAdapterIPStr(int iAdapter);
    static const wchar_t *GetNetAdapterIPWStr(int iAdapter);



    // match: 0x01037020
    static const char *GetStringFromAddress(Asura_NetAddress xAddress, unsigned short usPort) {
        return Asura_NetworkUtilities::GetStringFromAddress(xAddress, usPort);
    }

    // match: 0x010C83A0
    static void GetAddressFromString(const char *szAddress, Asura_NetAddress *xAddress, unsigned short *pusPort) {
        Asura_NetworkUtilities::GetAddressFromString(szAddress, xAddress, pusPort);
    }
    static void SetPassword(const char *szPassword);

    static unsigned int GetPasswordHash() { return s_uPasswordHash; } // match: 0x0103AC10
    static unsigned int GetMaxPlayersPerMachine() { return s_uMaxPlayersPerMachine; } // match: 0x0103AC50
    static void SetMaxPlayersPerMachine(unsigned int);
    static const void *GetSessionData();
    static unsigned int GetSessionDataSize();
    static unsigned short Project_GetVersionID();
    static void GetNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive);
    static void GetPeakNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive);
    static void ResetNetworkBandwidthStats();
    static float GetTimeOfLastBandwidthCalculation() { return s_fTimeOfLastBandwidthCalculation; } // match: 0x01048050
    static float GetTimeBetweenBandwidthCalculations() { return s_fTimeBetweenBandwidthCalculations; } // match: 0x0103D1A0
    static void SetTimeBetweenBandwidthCalculations(float fInterval);
    static unsigned int GetMaxNumberOfMachines() { return s_uMaxNumberOfMachines; } // match: 0x01041D60
    static unsigned int GetServerSessionID() { return s_uServerSessionID; } // match: 0x010370A0
    static void SetServerSessionID(unsigned int uServerSessionID) { s_uServerSessionID = uServerSessionID; } // match: 0x010C5F50
    static void StartGame();
    static bool SendMessageToAddress(const void *pMessage, int iLength, Asura_NetAddress xAddress, bool bEncrypted);
    static bool SendMessageToAddressAndPort(const void *pMessage, int iLength, Asura_NetAddress xAddress, unsigned short usPort, bool bEncrypted);
    static Asura_Network_MachineInfo *GetMachineInfoFromIndex(unsigned int uMachine);
    static unsigned int GetMachineIndexFromInfo(const Asura_Network_MachineInfo *pxMachine);
    static bool ShouldAddMessageToQueue(unsigned int uMsgID);
    static bool GetOutgoingBufferState(unsigned int uPlayerGuid);
    static void BroadcastTestNetMsg(const void *pData, unsigned int uDataSize);
    static void ProcessTestNetMsg(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, unsigned int uDataLength);
    static unsigned short ComputeChecksum(const void *pData, int iLength);





















    static int GetPacketHeaderSize() { return s_iPacketHeaderSize; } // match: 0x0103C160
    static unsigned int GetSendBPS();
    static unsigned int GetReceiveBPS();
    static unsigned int GetPeakSendBPS();
    static unsigned int GetPeakReceiveBPS();
protected:
    static Asura_Network_MachineInfo *GetMachineInfo(Asura_NetConnection *pxConnection);
    static void SocketError(Asura_NetSocket *pxSocket);
    static unsigned int GetSizeOfConnectData();
    static void FillOutConnectData(char *pcUserConnectData);
public:
    static void ProcessMachineConnection(Asura_NetConnection *pxConnection, const Asura_Network_ConnectData *pxConnectData, unsigned int uPing, const void *pExtraConnectData);
private:
    static void ProcessEnumHostsRequest(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, unsigned int uDataLength);
    static void Project_RefreshSessionData();
    static unsigned int Project_GetExtraConnectDataSize();
    static void Project_FillOutExtraConnectData(void *pData);
    static bool Project_CheckExtraConnectData(const void *pData, unsigned int &uDisconnectReason);
    static void Project_ProcessConnection(Asura_NetAddress xAddress, unsigned short usPort, unsigned int uGuid, const void *pConnectData);
    static void Project_ProcessDisconnection(unsigned int uGuid);
    static void Server_ClientDisconnected(Asura_NetConnection *pxConnection);
    static void ProcessEnumHostsResponse(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, int iDataSize);
    static void SendEnumHostsBroadcast();
    static void ConnectToHost(Asura_NetAddress xAddress, unsigned short uPort);
    static void Client_ClientConnected(Asura_NetConnection *pxConnection, Asura_Network_Result eResult, const char *pucMessage, int iMessageLen);
    static void Client_ClientDisconnected(Asura_NetConnection *pxConnection);
    static void PingCallback(Asura_NetConnection *pxConnection, int iLatency);
    static bool HandleMessage(Asura_NetAddress xAddress, unsigned short usPort, const char *pcMessage, int iLength);
    static unsigned int Project_GetApplicationGuid();
    static unsigned int Project_GetNumPlayers(const void *);
    static unsigned int Project_GetMaxNumPlayers(const void *);
    static unsigned int SetTempGlobalBufferFromAsuraMessage(const Asura_Message *pxMessage);
    static void SendAsuraMessage(Asura_NetConnection *pxConnection, const Asura_Message *pxMessage);
    static bool Project_ShouldAddMessageToQueue(unsigned int uMsgID);
    static void UpdateBandwidthStats();







































    static void AddDirectSendBytes(unsigned int uBytes) { s_uDirectSendBytes += s_iPacketHeaderSize + uBytes; } // match: 0x01036CB0
    static void AddDirectReceivedBytes(unsigned int uBytes) { s_uDirectReceiveBytes += s_iPacketHeaderSize + uBytes; } // match: 0x01067050
    static bool GetMsgIDDesc(unsigned int uMsgID, const char **pszDesc);
    static void HandleClientLatencies(const char *pcMessage, int iLength);
    static void SendLatenciesToClients();
    static bool ConsoleCmd_BandwidthLog(bool bEnable, bool bInterrogate, bool bHelp);
    static void Platform_Initialise();
    static void Platform_Update();
    static void Platform_Shutdown();
    static void Platform_StartServer(bool bInternetGame);
    static void Platform_StopServer();
    static bool Platform_SendEnumHostsBroadcast();
    static void Platform_SendEnumHostsResponse(Asura_NetAddress xAddress, unsigned short usPort);
    static void Platform_ProcessEnumHostsRequest(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, unsigned int uDataLength);
    static void Platform_ProcessEnumHostsResponse(Asura_NetAddress xAddress, unsigned short usPort, const char *pcData, int iDataSize);
    static void Platform_Client_ClientConnected(Asura_NetConnection *pxConnection);
    static void Platform_Client_ClientDisconnected(Asura_NetConnection *pxConnection);
    static bool Platform_HandleMessage(Asura_NetAddress xAddress, unsigned short usPort, const char *pcMessage, int iLength);
    static void Platform_StartGame();
    static unsigned int Platform_GetNetAdaptorIP(int iAdapter);
    static void PlatformProject_StartInternetSession();
    static void PlatformProject_StopInternetSession();
    static void PlatformProject_UpdateInternetSession();
    static unsigned int s_uInitialiseCount;
    static bool s_bSocketCreatedByANTS;
    friend class Asura_LanGameFinder;
    friend class Asura_NetSocket;
    static Asura_NetSocket *s_pxSocket;
    static unsigned short s_usPort;
    static int s_iNetAdapter;
    static unsigned short s_usServerPort;
    static unsigned int s_uPasswordHash;
    static unsigned int s_uServerSessionID;
    static unsigned int s_auServerChallenge[2];
    static unsigned int s_uServerChallengeTime;
    static Asura_Network_MachineInfo *s_pxMachineInfo;
    static unsigned int s_uMaxNumberOfMachines;
    static unsigned char *s_pucSessionData;
    static unsigned int s_uSessionDataSize;
    static float s_fTimeOfLastBandwidthCalculation;
    static float s_fTimeBetweenBandwidthCalculations;
    static unsigned int s_uSendBPS;
    static unsigned int s_uReceiveBPS;
    static unsigned int s_uPeakSendBPS;
    static unsigned int s_uPeakReceiveBPS;
    static unsigned int s_uDirectSendBytes;
    static unsigned int s_uDirectReceiveBytes;
    static unsigned int s_uNetConnectionTimeOut;
    static bool s_bDoConnectionTimeouts;
    static bool s_bServerReportingOn;
    static unsigned int s_uMaxPlayersPerMachine;
    static unsigned int s_uLastLatencySendTime;
    static unsigned int s_uLastLatencySendMachine;
    static Asura_Network_LatencyData *s_pxLatencyDataScratch;
    static Asura_NetTransport_System::ClientConnectionState s_eClientConnectionState;
    static unsigned int s_uNumberOfActiveSessions;
    static Asura_Network_SessionInfo **s_ppxSessionsStorage;
    static float s_fLastSessionRequestBroadcastTime;
    static Asura_NetAddress s_xAddressToConnectTo;
    static bool s_bPortSetExternally;
    static int s_iPacketHeaderSize;
};






























































// pdbx: 0x9BAF, 68 bytes
class Asura_Network_MachineInfo {
public:

    Asura_Network_MachineInfo() : m_pxConnectionHandle(NULL), m_uPing(999u), m_uPingTableEntry(0u), m_uTimeOfLastPing(0u) { m_fClearTimestamp = 0.0f; m_uSentBytes = 0u; m_uRecvBytes = 0u; m_uSentBPS = 0u; m_uRecvBPS = 0u; m_uPeakSentBPS = 0u; m_uPeakRecvBPS = 0u; m_uNumRetries = 0u; m_uNumAcks = 0u; } // match: 0x0106B830
    void SetConnectionHandle(Asura_NetConnection *pxConnection);

    Asura_NetConnection *GetConnectionHandle() { return m_pxConnectionHandle; } // match: 0x01044E40
    void ClearConnection();


    bool IsValid() const { return m_pxConnectionHandle != NULL; } // match: 0x01044E80



    // match: 0x01044ED0
    unsigned int GetPing() const {
        ASURA_ASSERT(IsValid(), "ping of invalid connection requested");
        return m_uPing;
    }
    unsigned int GetTimeOfLastPing() const { return m_uTimeOfLastPing; } // match: 0x0106C360
    void SetTimeOfLastPing(unsigned int uTime) { m_uTimeOfLastPing = uTime; } // match: 0x0106C3A0
    // match: 0x0106DE60
    void InitPing(unsigned int uPing) {
        m_uPing = uPing;
        for (unsigned int u = 0; u < 4; ++u)
        {
            m_auPingTable[u] = uPing;
        }
    }
    // match: 0x0103A050
    void SetPing(unsigned int uPing) {
        m_auPingTable[m_uPingTableEntry++] = uPing;
        m_uPingTableEntry &= 3;
        unsigned int uPingSum = 0;
        for (unsigned int u = 0; u < 4; ++u)
        {
            uPingSum += m_auPingTable[u];
        }
        m_uPing = uPingSum >> 2;
    }
    unsigned int GetIdleTime() const;




    // match: 0x0103C100
    void AddSentBytes(unsigned int uNumBytes) { m_uSentBytes += uNumBytes + Asura_NetTransport_System::GetPacketHeaderSize(); }
    void AddReceivedBytes(unsigned int uNumBytes) { m_uRecvBytes += Asura_NetTransport_System::GetPacketHeaderSize() + uNumBytes; } // match: 0x010670A0
    // match: 0x01044F80
    void GetNetworkBandwidthUsage(unsigned int &uSentBPS, unsigned int &uRecvBPS) const {
        uSentBPS = m_uSentBPS;
        uRecvBPS = m_uRecvBPS;
    }
    // match: 0x01044FE0
    void GetPeakNetworkBandwidthUsage(unsigned int &uSentBPS, unsigned int &uRecvBPS) const {
        uSentBPS = m_uPeakSentBPS;
        uRecvBPS = m_uPeakRecvBPS;
    }
    // match: 0x0106F700
    void GetAndClearBytes(float fCurrentTime, unsigned int &uSent, unsigned int &uRecv) {
        float fTimeSinceLastClear = fCurrentTime - m_fClearTimestamp;
        m_uSentBPS = Asura_Maths::FloatToInt(m_uSentBytes / fTimeSinceLastClear);
        m_uRecvBPS = Asura_Maths::FloatToInt(m_uRecvBytes / fTimeSinceLastClear);
        if (m_uSentBPS > m_uPeakSentBPS) {

            m_uPeakSentBPS = m_uSentBPS;
        }
        if (m_uRecvBPS > m_uPeakRecvBPS) {

            m_uPeakRecvBPS = m_uRecvBPS;
        }
        uSent = m_uSentBytes;
        uRecv = m_uRecvBytes;
        m_uSentBytes = 0u;
        m_uRecvBytes = 0u;
        m_fClearTimestamp = fCurrentTime;
    }

    // match: 0x0103C9B0
    void IncrementNumRetries() { ++m_uNumRetries; }
    void AddAcks(unsigned int uNumAcks) { m_uNumAcks += uNumAcks; } // match: 0x01039C10
    // match: 0x01045040
    float GetPacketLossPercent() const {
        if (m_uNumAcks != 0)
        {
            return (m_uNumRetries * 100.0f) / (m_uNumAcks + m_uNumRetries);

        }
        else
        {
            return m_uNumRetries != 0 ? 100.0f : 0.0f;
        }
    }

    void ResetPacketLossStats();
private:
    /* 0x0000 */ Asura_NetConnection *m_pxConnectionHandle;
    /* 0x0004 */ unsigned int m_uPing;
    /* 0x0008 */ unsigned int m_auPingTable[4];
    /* 0x0018 */ unsigned int m_uPingTableEntry;
    /* 0x001C */ unsigned int m_uTimeOfLastPing;
    /* 0x0020 */ float m_fClearTimestamp;
    /* 0x0024 */ unsigned int m_uSentBytes;
    /* 0x0028 */ unsigned int m_uRecvBytes;
    /* 0x002C */ unsigned int m_uSentBPS;
    /* 0x0030 */ unsigned int m_uRecvBPS;
    /* 0x0034 */ unsigned int m_uPeakSentBPS;
    /* 0x0038 */ unsigned int m_uPeakRecvBPS;
    /* 0x003C */ unsigned int m_uNumRetries;
    /* 0x0040 */ unsigned int m_uNumAcks;
};


















































































// pdbx: 0x9A6A, 128 bytes
class Asura_Network_SessionInfo {
public:
    Asura_Network_SessionInfo(Asura_NetAddress xAddress, unsigned short usHostPort, unsigned int uPing, unsigned int uServerSessionID, const void *pLobbyData, unsigned int uLobbyDataSize, const void *pPlatformData, unsigned int uPlatformDataSize, const void *pSessionData, unsigned int uSessionDataSize, const wchar_t *pszSessionName, unsigned char ucNumPlayers, unsigned char ucMaxPlayers);
private:
    Asura_Network_SessionInfo(const Asura_Network_SessionInfo &);
public:
    ~Asura_Network_SessionInfo();


    void SetHostQosPort(unsigned short usQosPort) { m_usHostQosPort = usQosPort; } // match: 0x01037D90
    bool Platform_IsSameHost(Asura_Network_SessionInfo *pxSession);
    void Refresh(unsigned int uPing, const void *pPlatformData, unsigned int uPlatformDataSize, const void *pSessionData, unsigned int uSessionDataSize, const wchar_t *pszSessionName, unsigned char ucNumPlayers, unsigned char ucMaxPlayers);









    Asura_NetAddress GetHostAddr() const { return m_xHostAddr; } // match: 0x0107E590
    unsigned short GetHostPort() const { return m_usHostPort; } // match: 0x0107E5F0
    unsigned short GetHostQosPort() const { return m_usHostQosPort; } // match: 0x0107E630
    unsigned int GetNumPlayers() const { return m_ucNumPlayers; } // match: 0x0107E670
    unsigned int GetMaxPlayers() const { return m_ucMaxPlayers; } // match: 0x0107E6B0

    const wchar_t *GetSessionName() const { return m_wszSessionName; } // match: 0x0107E6F0
    const void *GetSessionData() const { return m_pSessionData; } // match: 0x0107E730
    unsigned int GetSessionDataSize() const { return m_uSessionDataSize; } // match: 0x0107E770
    const void *GetPlatformData() const { return m_pPlatformData; } // match: 0x0107E7B0
    unsigned int GetPlatformDataSize() const { return m_uPlatformDataSize; } // match: 0x0107E7F0
    const void *GetLobbyData() const { return m_pLobbyData; } // match: 0x0107E830
    unsigned int GetLobbyDataSize() const { return m_uLobbyDataSize; } // match: 0x0107E870
    unsigned int GetPing() const { return m_uPing; } // match: 0x0107E8B0
    unsigned int GetServerSessionID() const { return m_uServerSessionID; } // match: 0x0107E8F0
    float GetLastUpdateTime() const { return m_fLastUpdateTime; } // match: 0x0106D810
    void GetAddress(Asura_NetAddress *, unsigned short *) const;
private:
    Asura_Network_SessionInfo &operator=(Asura_Network_SessionInfo &);
    /* 0x0000 */ Asura_NetAddress m_xHostAddr;
    /* 0x0010 */ unsigned short m_usHostPort;
    /* 0x0012 */ unsigned short m_usHostQosPort;
    /* 0x0014 */ float m_fLastUpdateTime;
    /* 0x0018 */ unsigned int m_uPing;
    /* 0x001C */ unsigned int m_uServerSessionID;
    /* 0x0020 */ void *m_pPlatformData;
    /* 0x0024 */ unsigned int m_uPlatformDataSize;
    /* 0x0028 */ void *m_pSessionData;
    /* 0x002C */ unsigned int m_uSessionDataSize;
    /* 0x0030 */ void *m_pLobbyData;
    /* 0x0034 */ unsigned int m_uLobbyDataSize;
    /* 0x0038 */ unsigned char m_ucNumPlayers;
    /* 0x0039 */ unsigned char m_ucMaxPlayers;
    /* 0x003A */ wchar_t m_wszSessionName[32];
};
