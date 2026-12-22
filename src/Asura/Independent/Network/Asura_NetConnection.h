#pragma once

#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network_Session.h"
#include "Network/Asura_Platform_NetSocket.h"
#include "Network/Online/Asura_Lobby_Types.h"

class Asura_NetSocket;

// guess: Asura_Connection_State: read by 7 modules; narrowest common header (7 readers)
// pdbx: 0x179F6, 4 bytes
enum Asura_Connection_State {
    ASURA_CONNECTION_CONNECTING = 0,
    ASURA_CONNECTION_CONNECTED = 1,
    ASURA_CONNECTION_CLOSING = 2,
    ASURA_CONNECTION_CLOSED = 3,
};

// pdbx: 0x17A24, 2352 bytes
class Asura_NetConnection {
public:
    enum MsgLogType {
        ANTSCON_SENT = 0,
        ANTSCON_RECEIVED = 1,
        ANTSCON_RETRY = 2,
    };
    Asura_NetConnection();
    ~Asura_NetConnection();
    void Activate(Asura_NetSocket *pxSocket, Asura_NetAddress xAddress, unsigned short uRemotePort, int iTimeOut, bool bBlocking, bool bInitiate);
    void Deactivate();
    // match: 0x010397A0
    bool IsActive() const { return m_bActive; }
    void Reject(const char *pcMessage, int iLength);
    bool Accept();
    bool Ping();
    bool Reset();
    bool Update();
    bool HandleAck(const char *pcMessage, int iLength);
    bool HandleAccept(const char *pcMessage, int iLength);
    bool HandleReject(const char *pcMessage, int iLength);
    bool HandlePing(const char *pcMessage, int iLength);
    bool HandlePong(const char *pcMessage, int iLength);
    bool HandleClose(const char *pcMessage, int iLength);
    bool HandleMessage(const char *pcMessage, int iLength);
    bool HandleClientRequest(const char *pcMessage, int iLength);
    bool HandleChallengeResponse(const char *pcMessage, int iLength);
    bool HandleNetSimSettings(const char *pcMessage, int iLength);
    bool RegisterSequenceNumber(unsigned short usSequenceNumber);
    bool Send(const void *pvMessage, int iLength, bool bReliable);
    bool SendSimple(unsigned short usID, bool bReliable, const char *pcData, int iLength);
    bool SendAccept();
    bool SendAck();
    bool SendClosed(Asura_Close_Reason eCloseReason);
    bool SendKeepAlive();
    bool SendRetries();
    bool SetClosed(float fTime);
    bool Close(bool bForce, Asura_Close_Reason eReason);
    void CheckBufferIntegrity();
    // match: 0x01067100
    Asura_Network_MachineInfo *GetMachineInfo() const { return m_pxMachineInfo; }
    void SetMachineInfo(Asura_Network_MachineInfo *pxData) { m_pxMachineInfo = pxData; } // match: 0x01070EA0
    // match: 0x010673B0
    Asura_NetAddress GetAddress() const { return m_xAddress; }
    // match: 0x01067410
    unsigned short GetPort() const { return m_usPort; }
    // match: 0x0103CAD0
    Asura_Connection_State GetState() const { return m_eState; }
    // match: 0x01067B20
    bool GetInitiated() const { return m_bInitiated; }
    // match: 0x01067140
    Asura_Network_Result GetResult() const { return m_eConnectionResult; }
    Asura_Close_Reason GetCloseReason() const { return m_eCloseReason; } // match: 0x0106EBA0
    unsigned int GetIdleTime() const;
    bool HasTimedOut() const;
    char *GetClientRequestData() const;
    void ClearClientRequestData();
    const Asura_Network_Buffer &GetOutgoingBuffer() const { return m_xOutgoingBuffer; } // match: 0x01045120
    static unsigned int Platform_GetMessageDataSize(const unsigned int uMessageID);
    static void Platform_FillMessageData(const unsigned int uMessageID, void *pData);
    static void Platform_ProcessMessageData(const unsigned int uMessageID, const void *pData);
private:
    void LogMessage(unsigned short usMessageID, unsigned short usSN, Asura_NetConnection::MsgLogType eType);
    void __cdecl LogToFile(const char *szMessage, ...);
    unsigned short GetNextValidSequenceNumber();
    void Platform_CloseConnection();
    bool Platform_HandlesClientRequests();
    /* 0x0000 */ Asura_NetAddress m_xAddress;
    /* 0x0010 */ unsigned short m_usPort;
    /* 0x0014 */ Asura_NetSocket *m_pxSocket;
    /* 0x0018 */ Asura_Connection_State m_eState;
    /* 0x001C */ Asura_Network_Result m_eConnectionResult;
    /* 0x0020 */ Asura_Close_Reason m_eCloseReason;
    /* 0x0024 */ Asura_Network_MachineInfo *m_pxMachineInfo;
    /* 0x0028 */ Asura_Network_Buffer m_xOutgoingBuffer;
    /* 0x083C */ bool m_bInitiated;
    /* 0x083D */ bool m_bActive;
    /* 0x083E */ unsigned short m_usSequenceNumber;
    /* 0x0840 */ unsigned int m_uLastReceiveTime;
    /* 0x0844 */ unsigned int m_uLastKeepAliveSendTime;
    /* 0x0848 */ unsigned int m_uLastPongSendTime;
    /* 0x084C */ unsigned short m_ausNBOReceivedSNs[34];
    /* 0x0890 */ unsigned int m_uReceivedSNCount;
    /* 0x0894 */ unsigned int m_uLastAckSendTime;
    /* 0x0898 */ unsigned int m_uLastResendTime;
    /* 0x089C */ unsigned int m_uNumberOfExpectedSNs;
    /* 0x08A0 */ unsigned short m_ausExpectedSNs[64];
    /* 0x0920 */ unsigned short m_usHighestSNReceived;
    /* 0x0924 */ float m_fClosingTimer;
    /* 0x0928 */ char *m_pcClientRequestData;
    static unsigned int s_uNumSavedClientRequests;
};

// guess: Asura_NTS_PacketHeader: read by 2 modules; narrowest common header (7 readers)
// pdbx: 0x1D587, 8 bytes
class Asura_NTS_PacketHeader {
public:
    /* 0x0000 */ unsigned short m_usNBOSequenceNumber;
    /* 0x0002 */ unsigned short m_usNBOCheckSum;
    /* 0x0004 */ unsigned short m_usNBOMsgID;
    /* 0x0006 */ unsigned short m_usNBOGameVer;
};

// guess: Asura_NTS_CloseMessage: read by 1 modules; narrowest common header (7 readers)
// pdbx: 0x1D5A8, 10 bytes
class Asura_NTS_CloseMessage {
public:
    /* 0x0000 */ Asura_NTS_PacketHeader m_xHeader;
    /* 0x0008 */ unsigned short m_usNBOReason;
};

// guess: Asura_Network_Challenge: read by 1 modules; narrowest common header (7 readers)
// pdbx: 0x1D5A4, 8 bytes
class Asura_Network_Challenge {
public:
    /* 0x0000 */ unsigned int m_uChallenge;
    /* 0x0004 */ unsigned int m_uAdditionalDataSize;
};

// guess: Asura_Network_ChallengeResponseMsg: read by 1 modules; narrowest common header (7 readers)
// pdbx: 0x1D5A2, 16 bytes
class Asura_Network_ChallengeResponseMsg {
public:
    /* 0x0000 */ unsigned short m_usNBOSequenceNumber;
    /* 0x0002 */ unsigned short m_usNBOChecksum;
    /* 0x0004 */ unsigned short m_usNBOMsgID;
    /* 0x0006 */ unsigned short m_usNBOGameVer;
    /* 0x0008 */ Asura_Network_Challenge m_xData;
};

// guess: Asura_Network_ConnectData: read by 3 modules; narrowest common header (7 readers)
// pdbx: 0x9CB1, 64 bytes
class Asura_Network_ConnectData {
public:
    /* 0x0000 */ unsigned short m_usNBOGameVersion;
    /* 0x0002 */ unsigned short m_usNBONumPlayers;
    /* 0x0004 */ unsigned int m_uNBOPasswordHash;
    /* 0x0008 */ unsigned int m_uNBOServerSessionID;
    /* 0x000C */ unsigned int m_uNBOChallengeResponse;
    /* 0x0010 */ Asura_Lobby_GameConnectData m_xNBOLobbyData;
    /* 0x0038 */ unsigned int m_uNBOExtraDataSize;
    /* 0x003C */ unsigned int m_uExtraPlatformDataSize;
};

// guess: Asura_Network_ConnectionRejectedData: read by 3 modules; narrowest common header (7 readers)
// pdbx: 0x1D589, 4 bytes
class Asura_Network_ConnectionRejectedData {
public:
    /* 0x0000 */ unsigned int m_uNBOReason;
};

// guess: Asura_NTS_ConnectionRejectedMessage: read by 1 modules; narrowest common header (7 readers)
// pdbx: 0x1D5A6, 12 bytes
class Asura_NTS_ConnectionRejectedMessage {
public:
    /* 0x0000 */ Asura_NTS_PacketHeader m_xHeader;
    /* 0x0008 */ Asura_Network_ConnectionRejectedData m_xData;
};

// guess: Asura_Network_LatencyData: read by 1 modules; narrowest common header (7 readers)
// pdbx: 0x9CB3, 8 bytes
struct Asura_Network_LatencyData {
    /* 0x0000 */ unsigned int uGuid;
    /* 0x0004 */ short sLatency;
};
