#pragma once



#include "Collections/Deprecated/Asura_LinkList.h"

class Asura_Entity_Server;
class Asura_Mempool;
class Asura_Message;
class Asura_MessageHeader;
class Asura_NetMsg;
class Asura_Network_ClientMachineStatus;
class Asura_Network_GuidRecycler;
class Asura_Network_MessageBuffer_Manager;
class Asura_Network_PlayerInfo;
class Asura_Tracking_Handle_List;

// guess: ASURA_NETWORK_DISCONNECT_REASON: read by 744 modules; narrowest common header (744 readers)
// pdbx: 0x103D, 4 bytes
enum ASURA_NETWORK_DISCONNECT_REASON {
    ASURA_NDR_NOTDISCONNECTED = 0,
    ASURA_NDR_UNKNOWN = 1,
    ASURA_NDR_SERVERQUIT = 2,
    ASURA_NDR_SERVERKICK = 3,
    ASURA_NDR_VOTED = 4,
    ASURA_NDR_CHECKSUM = 5,
    ASURA_NDR_CHEATING = 6,
    ASURA_NDR_CDKEY = 7,
    ASURA_NDR_SERVERFULL = 8,
    ASURA_NDR_PASSWORD = 9,
    ASURA_NDR_VERSION = 10,
    ASURA_NDR_TIMEOUT = 11,
    ASURA_NDR_NETWORKING_ERROR = 12,
    ASURA_NDR_SERVER_RESET = 13,
    ASURA_NDR_WRONG_CHALLENGE_RESPONSE = 14,
    ASURA_NDR_CLIENT_RESET = 15,
    ASURA_NDR_CONNECTION_DROPPED = 16,
    ASURA_NDR_PROFILE_LOGGED_OUT = 17,
    ASURA_NDR_FAILED_TO_LIST_SERVER = 18,
    ASURA_NDR_IDLE = 19,
    ASURA_NDR_RELIABLESOCKET_ERROR = 20,
    ASURA_NDR_NOTINLOBBY = 21,
    ASURA_NDR_MISSING_CONTENT = 22,
    ASURA_NDR_MATCHMAKING_SERVERQUIT = 23,
    ASURA_NDR_GAME_IN_PROGRESS = 24,
    ASURA_NDR_UNABLE_TO_FIND_SERVER = 25,
    ASURA_NDR_USER_BLOCKED = 26,
    ASURA_NDR_CLIENTQUIT = 27,
    ASURA_NDR_NUM_REASONS = 28,
    ASURA_NDR_START_PROJECT_REASONS = 100,
};

// pdbx: 0x28D2, 1 bytes
class Asura_Network {
public:
    enum MSG_LOG_LEVEL {
        MSG_LOG_LEVEL_NONE = 0,
        MSG_LOG_LEVEL_HEADER_ONLY = 1,
        MSG_LOG_LEVEL_EXPAND_PACKED_MESSAGES = 2,
        MSG_LOG_LEVEL_EXPAND_NETMSG_CONTENTS = 3,
        MSG_LOG_LEVEL_NUM_LEVELS = 4,
    };
    struct CreatingClientData {
        /* 0x0000 */ unsigned int m_uClientGuid;
        /* 0x0004 */ Asura_LinkList<unsigned int> m_xEntitiesToCreate;
    };
    typedef void (__cdecl *ClientCreateMessagesSentFn)(unsigned int);
    static void Initialise(bool bExternalNetworkRequired, bool bIsServer, void (__cdecl *pfnServerMessageHandler)(const Asura_Message *), void (__cdecl *pfnClientMessageHandler)(const Asura_Message *), unsigned int uNumberOfLocalPlayers, unsigned int uMaxNumberOfPlayers, unsigned int uMaxNumberOfMachines, const char *szIPAddressToConnectTo);
    static void Shutdown();
    // match: 0x0104EF00
    static bool IsNetworkInitialised() { return s_pxMessagePool != NULL; }
    static void Update();
    static void EndOfFrameUpdate();
    // match: 0x0170D420
    // Asura_Network::IsSendingDataAtEndOfFrame
    static bool IsSendingDataAtEndOfFrame() { return s_bSendThisFrame; }
    static bool IsWaitingForClientGuid();
    static void StartGame();
    static void ForceClientUpdateAtEndOfFrame();
    static bool ShouldMessageBeSentToClient(const Asura_Message *pxMessage, unsigned int uClientID);
    static bool ShouldMessageBeHandledOnClient(const Asura_Message *pxMsg) { return Project_ShouldMessageBeHandledOnClient(pxMsg); }
    static Asura_Message *CreateMessage(unsigned short messageID, unsigned int dataSize, unsigned short usEntityClassification, const void *pData);
    static Asura_Message *DuplicateMessage(const Asura_Message *pxSrcMsg, bool bPointToExistingData);
    static void DestroyMessage(Asura_Message *message);
    static void Send(Asura_Message *pxMsg, bool bDestroyMsg, bool bSetSentTime);
    static void Forward(const Asura_Message *pxMessage, unsigned int uTo, unsigned int uFrom, bool bForceUseGuaranteed, bool bSetSentTime);
    static void SendToSpecificMachine(Asura_Message *pxMsg, unsigned int uClientGuid, bool bDestroyMsg);
    static void SetSendToSpecificMachineGuid(unsigned int uClientGuid) { s_uSendToSpecificMachineGuid = uClientGuid; }
    static void ResetSendToSpecificMachineGuid() { SetSendToSpecificMachineGuid(999u); }
    static unsigned int GetClientID();
    static unsigned int GetLastClientID();
    static unsigned int GetNewClientGuid(unsigned int uMachineNumber);
    static void AddPlayerToMachine(unsigned int uClientGuid, unsigned int uMachineNumber);
    static void ResetPlayerStatus();
    static int AddMachineToGame(const unsigned int uMaxNumberOfPlayers);
    static bool RemoveMachineFromGame(const int iHandle);
    // match: 0x00D43F00
    static bool IsExternalNetworkActive() { return s_bExternalNetworkActive; }
    static bool IsPlayingOnInternet() { return s_bIsPlayingOnInternet; }
    static bool IsClient() { return s_pfnProject_ClientMessageHandler != NULL; }
    static bool IsServer() { return s_pfnProject_ServerMessageHandler != NULL; }
    static bool IsDedicatedServer() { return s_bDedicatedServer; }
    static bool IsWaitingForConnection() { return s_bWaitingForConnection; }
    // match: 0x0104EF40
    static bool IsConnectionOkay() { return s_bConnectionOkay; }
    static void SetWaitingForConnection(bool b) { s_bWaitingForConnection = b; }
    // match: 0x01033070
    // Asura_Network::SetConnectionOkay
    static void SetConnectionOkay(bool b) { s_bConnectionOkay = b; }
    static unsigned int GetNumberOfMachines();
    static unsigned int GetMaxNumberOfMachines();
    // match: 0x01037530
    static unsigned int GetNumberOfPlayers() { return s_uNumberOfPlayers; }
    static unsigned int GetPlayerGuid(unsigned int uPlayerIndex);
    // match: 0x01037570
    static unsigned int GetMaxNumberOfPlayers() { return s_uMaxNumberOfPlayers; }
    static void SetMaxNumberOfPlayers(unsigned int);
    static unsigned int GetPeakNumberOfPlayers();
    static bool IsReadyForMessages();
    static void SetReadyForMessages(bool b) { s_bReadyForMessages = b; }
    static void AddMessageToQueue(Asura_Message *pxMessage);
    static void AddMessageToQueue(const Asura_MessageHeader *pxMsgHeader, const void *pData, bool bWasSendGuaranteed);
    static float GetLatency();
    static unsigned int GetLatencyForPlayer(unsigned int uPlayerGuid);
    static bool IsPlayerConnected(unsigned int uPlayerGUID, bool bIncludeBots);
    static int GetMachineForPlayer(unsigned int uPlayerGUID, bool bIncludeBots);
    static void GetNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive);
    static void GetPeakNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive);
    static float GetPacketLossPercent() { if (!IsNetworkInitialised()) { return 0.0f; } return Platform_GetPacketLossPercent(); }
    static void ResetNetworkBandwidthStats();
    // match: 0x010375B0
    static const wchar_t *GetServerName() { return s_awcHostName; }
    static wchar_t *GetServerNameBuffer(unsigned int &);
    static void SetServerName(const wchar_t *wszServerName);
    static const wchar_t *GetPlayerName(unsigned int uPlayerGUID);
    static unsigned int GetPlayerGUID(const wchar_t *wszPlayerName, bool bIncludeBots);
    static bool AddConsoleCmdsAndVars();
    static bool ConsoleCmd_ListPlayers(bool bHelp);
    static bool ConsoleCmd_RemovePlayer(const wchar_t *wszPlayerNameOrGUID, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_NetStats(bool bHelp);
    static bool ConsoleCmd_SetMsgLogLevel(unsigned int uLevel, bool bInterrogate, bool bHelp);
    static unsigned int Console_GetGUIDFromInput(const wchar_t *wszInput);
    static bool RemovePlayer(unsigned int uGUID, ASURA_NETWORK_DISCONNECT_REASON eReason);
    // match: 0x010330B0
    // Asura_Network::SetReasonForDisconnection
    static void SetReasonForDisconnection(ASURA_NETWORK_DISCONNECT_REASON eReason) { s_eReasonForDisconnection = eReason; }
    static ASURA_NETWORK_DISCONNECT_REASON GetReasonForDisconnection() { return s_eReasonForDisconnection; }
    static const char *GetStringFromNDR(ASURA_NETWORK_DISCONNECT_REASON eReason);
    static void FlushBufferedMessages();
    static void StartClient(const char *szIPAddressToConnectTo);
    static Asura_Network::MSG_LOG_LEVEL GetMsgLogLevel() { return s_eMsgLogLevel; }
    static bool GetMsgLogReceived() { return s_bLogMessagesReceived; }
    static bool GetMsgLogSent() { return s_bLogMessagesSent; }
    static void SetMsgLogLevel(Asura_Network::MSG_LOG_LEVEL eLevel, bool bSent, bool bReceived);
    static void GetMsgIDDesc(unsigned int uMsgID, const char **pszDesc);
    static const char *GetMsgIDDesc(unsigned int uMsgID);
    static void GetGuidDesc(unsigned int uGuid, const char **pszDesc);
    static const char *GetGuidDesc(unsigned int uGuid);
    static void GetEntityClassificationDesc(unsigned short usEntityClassification, const char **pszDesc);
    static const char *GetEntityClassificationDesc(unsigned short usEntityClassification);
    static unsigned int GetMSecsSinceLastMessageReceived();
    static void RegisterClientForCreateMessages(unsigned int uGuid);
    static void SetClientCreateMessagesSentFunction(void (__cdecl *pfnClientCreateMessagesSentFn)(unsigned int)) { s_pfnClientCreateMessagesSentFn = pfnClientCreateMessagesSentFn; }
    static void AddClientToIgnoreNetMsgUpdatesList(unsigned int uGuid);
    static void RemoveClientFromIgnoreNetMsgUpdatesList(unsigned int uGuid);
    static const Asura_NetMsg *RegisterNetMsg(unsigned short usMsgID, unsigned short usEntityClassification);
    static bool IsMessageDataInNetworkByteOrder(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RemoveClientFromInitialisationLists(unsigned int uGuid);
    static void SetProjectHasAccurateSendTimeFunction(bool (__cdecl *const)(const Asura_Message *));
private:
    static void Platform_EndOfFrame();
    static void PlatformUpdate();
    static void StartServer();
    static void StopServer();
    static void ServerMessageHandler(const Asura_Message *pxMessage);
    static void ClientMessageHandler(const Asura_Message *pxMessage);
    static void StopClient();
    static void UpdateClientCreateMessageList();
    static void BuildEntitiesToCreateList(Asura_LinkList<unsigned int> &xList);
    static void SendAllClientCreateMessages(unsigned int uGuid);
    static bool ShouldAddToCreateMessageList(const Asura_Entity_Server *pxEntity);
    static void AddToClientUpdatePackage(Asura_Message *pxMsg);
    static void BufferMessageToServer(const Asura_Message *pxMessage);
    static void BufferMessageToAllRemoteClients(const Asura_Message *pxMessage);
    static void BufferMessageToSingleClient(const Asura_Message *pxMessage, int iMachine);
    static void PlatformInitialise();
    static void PlatformShutdown();
    static bool PlatformStartServer();
    static void PlatformStopServer();
    static void PlatformStartClient(const char *szIPAddressToConnectTo);
    static void PlatformStopClient();
    static void Platform_RemoveMachineFromGame(int iMachine, float fDelay);
    static void Platform_SendMessageToServer(const Asura_Message *pxMessage);
    static void Platform_SendMessageToAllClients(const Asura_Message *pxMessage);
    static void Platform_SendMessageToClientMachine(const Asura_Message *pxMessage, int iMachine);
    static void Platform_StartGame();
    static void Platform_LockMessageQueue();
    static void Platform_UnlockMessageQueue();
    static float Platform_GetLatency();
    static unsigned int Platform_GetLatencyForPlayer(unsigned int uPlayerGuid);
    static bool Platform_GetOutgoingBufferState(unsigned int uPlayerGuid);
    static void Platform_GetNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive);
    static void Platform_GetPeakNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive);
    static float Platform_GetPacketLossPercent();
    static void Platform_ResetNetworkBandwidthStats();
    static void Platform_SetServerName(const wchar_t *wszServerName);
    static bool Platform_ClientMessageHandler(const Asura_Message *pxMessage);
    static bool Platform_ServerMessageHandler(const Asura_Message *pxMessage);
    static bool Project_ShouldMessageBeSentToClient(const Asura_Message *pxMessage, unsigned int uClientID);
    static bool Project_ShouldMessageBeHandledOnClient(const Asura_Message *pxMessage);
    static bool Project_IsBotConnected(unsigned int uBotGUID);
    static bool Project_RemoveBot(unsigned int uBotGUID);
    static unsigned int Project_GetPlayerGUID(const wchar_t *wszPlayerName, bool bIncludeBots);
    static const wchar_t *Project_GetPlayerName(unsigned int uPlayerGUID);
    static bool Project_ListClientPlayersInConsole();
    static bool Project_ListBotsInConsole();
    static void LogMsgInfo(const Asura_MessageHeader &xMsgHeader, const void *pData, bool bIndent, bool bReceived, int iMachine);
    static void Project_GetMsgIDDesc(unsigned int uMsgID, const char **pszDesc);
    static void Project_GetEntityClassificationDesc(unsigned short usEntityClassification, const char **pszDesc);
    static const Asura_NetMsg *Project_RegisterNetMsg(unsigned short usMsgID, unsigned short usEntityClassification);
    static bool Project_IsMessageDataInNetworkByteOrder(unsigned short usMsgID, unsigned short usEntityClassification);
    static Asura_Mempool *s_pxMessagePool;
    static float s_fTimeSinceLastClientUpdates;
    static bool s_bSendThisFrame;
    static bool s_bExternalNetworkActive;
    static bool s_bIsPlayingOnInternet;
    static bool s_bServer;
    static bool s_bDedicatedServer;
    static bool s_bWaitingForConnection;
    static bool s_bConnectionOkay;
    static bool s_bReadyForMessages;
    static bool s_bReceivedValidClientGuids;
    static unsigned int s_uMaxNumberOfPlayers;
    static unsigned int s_uMaxNumberOfMachines;
    static unsigned int s_uPeakNumberOfPlayers;
    static unsigned int s_uNumberOfPlayers;
    static Asura_Network_PlayerInfo *s_pxPlayerInfo;
    static unsigned int s_uNumberOfMachines;
    static ASURA_NETWORK_DISCONNECT_REASON s_eReasonForDisconnection;
    static wchar_t s_awcHostName[16];
    static Asura_Network_ClientMachineStatus *s_pxClientMachineStatus;
    static Asura_Tracking_Handle_List *s_pxClientMachineHandleList;
    static unsigned int s_uNextClientGuid;
    static Asura_Network_GuidRecycler *s_pxGuidRecycler;
    static unsigned int s_uInitialClientGuid;
    static unsigned int s_uNextGuidForNewClients;
    static unsigned int s_uSendToSpecificMachineGuid;
    static void (__cdecl *s_pfnProject_ServerMessageHandler)(const Asura_Message *);
    static void (__cdecl *s_pfnProject_ClientMessageHandler)(const Asura_Message *);
    static Asura_Network_MessageBuffer_Manager *s_pxMsgBuffManager;
    static Asura_Network::MSG_LOG_LEVEL s_eMsgLogLevel;
    static bool s_bLogMessagesSent;
    static bool s_bLogMessagesReceived;
    static unsigned int s_uTimeOfLastMessageReceived;
    static bool s_bMigrating;
    static Asura_LinkList<unsigned int> s_xClientsAwaitingCreateMessages;
    static void (__cdecl *s_pfnClientCreateMessagesSentFn)(unsigned int);
public:
private:
    static Asura_LinkList<Asura_Network::CreatingClientData *> s_xClientsReceivingCreateMessages;
    static bool (__cdecl *s_pfnProjectHasAccurateSendTime)(const Asura_Message *);
    static Asura_LinkList<unsigned int> s_xClientsIgnoringNetMsgUpdates;
};

// guess: Asura_Network_ClientMachineStatus: out-of-line functions in Asura_Network.cpp (9)
// pdbx: 0x1D531, 24 bytes
class Asura_Network_ClientMachineStatus {
public:
    Asura_Network_ClientMachineStatus();
    void Initialise(unsigned int uMaxNumberOfPlayers);
    void Reset();
    ~Asura_Network_ClientMachineStatus();
    bool DoesMachineHavePlayer(unsigned int uGuid) const;
    void AddPlayer(unsigned int uGuid);
    void RemovePlayers() const;
    unsigned int GetNumberOfPlayers() const;
    unsigned int GetMaxNumberOfPlayers() const;
    unsigned int GetPlayerGuid(unsigned int uIdx) const;
private:
    /* 0x0000 */ unsigned int m_uMaxNumberOfPlayers;
    /* 0x0004 */ unsigned int m_uNumberOfPlayers;
    /* 0x0008 */ unsigned int m_auPlayerGuids[4];
};

// guess: Asura_Network_GuidRecycler_Entry: read by 744 modules; narrowest common header (744 readers)
// pdbx: 0x1D524, 8 bytes
class Asura_Network_GuidRecycler_Entry {
public:
    /* 0x0000 */ unsigned int m_uGuid;
    /* 0x0004 */ unsigned int m_uTime;
};

// guess: Asura_Network_GuidRecycler: out-of-line functions in Asura_Network.cpp (4)
// pdbx: 0x1D522, 260 bytes
class Asura_Network_GuidRecycler {
public:
    Asura_Network_GuidRecycler();
    bool Contains(unsigned int uGuid);
    void Add(unsigned int uGuid);
    unsigned int Get();
private:
    /* 0x0000 */ Asura_Network_GuidRecycler_Entry m_axEntries[32];
    /* 0x0100 */ unsigned int m_uNumEntries;
};

// guess: Asura_Network_MessageBuffer: out-of-line functions in Asura_Network.cpp (5)
// pdbx: 0x1D55D, 20 bytes
class Asura_Network_MessageBuffer {
public:
    enum DestinationType {
        Dest_Server = 0,
        Dest_Client1 = 1,
    };
    Asura_Network_MessageBuffer(int iDestinationMachine, bool bGuaranteed);
    ~Asura_Network_MessageBuffer();
    void AddMessage(const Asura_Message *pxMsg);
    void Flush();
private:
    void SendMessageToMyDestination(const Asura_Message *pxMessage);
    /* 0x0000 */ char *const m_pcBuffer;
    /* 0x0004 */ unsigned int m_uPosition;
    /* 0x0008 */ unsigned int m_uMsgCount;
    /* 0x000C */ int m_iDestination;
    /* 0x0010 */ bool m_bGuaranteed;
};

// guess: Asura_Network_MessageBuffer_Manager: out-of-line functions in Asura_Network.cpp (4)
// pdbx: 0x1D556, 12 bytes
class Asura_Network_MessageBuffer_Manager {
public:
    enum {
        MSG_NOT_GUARANTEED = 0,
        MSG_GUARANTEED = 1,
        MSG_NUM_BUFFERS_PER_MACHINE = 2,
    };
    Asura_Network_MessageBuffer_Manager(int iNumMachines);
    ~Asura_Network_MessageBuffer_Manager();
    void AddMessage(const Asura_Message *pxMessage, int iDestinationMachine);
    void FlushAll();
private:
    /* 0x0000 */ Asura_Network_MessageBuffer **m_paxBufferArray[2];
    /* 0x0008 */ int m_iNumMachines;
};

// match: 0x0103AB00
inline unsigned int Asura_Network::GetNumberOfMachines() { return s_uNumberOfMachines; }
// match: 0x0103AB40
inline unsigned int Asura_Network::GetMaxNumberOfMachines() { return s_uMaxNumberOfMachines; }
// match: 0x0103B640
inline bool Asura_Network::IsReadyForMessages() { return s_bReadyForMessages; }
