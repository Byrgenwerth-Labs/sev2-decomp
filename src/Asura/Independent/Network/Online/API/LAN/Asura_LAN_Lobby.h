#pragma once

#include "Network/Online/Asura_Lobby.h"

struct Asura_NetAddress;
class Asura_NetPort;
class Asura_ReliableConnectionID;

// guess: ASURA_LAN_LOBBY_ENDGAMESTATE: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x1D223, 4 bytes
enum ASURA_LAN_LOBBY_ENDGAMESTATE {
    ASURA_LAN_LOBBY_ENDGAMESTATE_INVALID = 0,
    ASURA_LAN_LOBBY_ENDGAMESTATE_STATS_START = 1,
    ASURA_LAN_LOBBY_ENDGAMESTATE_STATS_UPDATE = 2,
};

// pdbx: 0x1824E, 4 bytes, vtable 0x01991928
class Asura_LAN_Lobby_System : public Asura_Lobby_System {
public:
    // match: 0x010C92B0
    static unsigned int GetStaticClassHash() { return 0xA842B699u; }
    // match: 0x010C93F0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x010C9390
    Asura_LAN_Lobby_System() {}
    // match: 0x010C94B0
    virtual ~Asura_LAN_Lobby_System() {}
protected:
    virtual void API_Initialise();
    virtual void API_Shutdown();
    virtual void API_Terminate();
    virtual void API_Update();
    virtual Asura_Lobby *API_AllocateLobby(unsigned int uMaxPlayers, unsigned int uPrivateSlots, const Asura_Lobby_Attributes &xAttributes, Asura_Lobby_HostScoreCalculator_Item **ppxHostCalculatorItems, bool bAllowJoinInProgress);
    virtual void API_CreateLobby(bool bHost);
    virtual bool API_UpdateLobbyCreation();
    virtual bool API_UpdateSessionRegistration();
    virtual bool API_UpdateStartingSession();
    virtual bool API_UpdateEndingSession();
    virtual bool API_UpdateTerminating();
    virtual void API_EndGame();
    virtual void API_BeginSearch(const ASURA_LOBBY_SEARCH eSearchType);
    virtual void API_CancelSearch();
    virtual bool API_SearchHasFinished();
    virtual bool API_UpdateGetPings();
    virtual void API_GetDefaultLocalPlayerName(wchar_t *wszBuffer, unsigned int uBufferLength);
    virtual bool API_IsPlayingOnline();
    virtual bool API_PrepareToJoinLobby(unsigned int uIndex, Asura_NetAddress &xAddress, Asura_NetPort &xPort, int &iDisconnectReason);
    virtual void API_DoPlayerListAction(unsigned int uIndex);
public:
    virtual void API_DoPlayerListAction(const Asura_Lobby_ListEntry &xListEntry) const;
protected:
    virtual bool API_InviteFriends();
    virtual bool API_UpdateInitialisingGameConnection();
    virtual bool API_GetMigrationAddress(Asura_NetAddress &xAddress, Asura_NetPort &xPort);
    virtual void API_ServerStartMigration(bool bNewServer);
    virtual bool API_ServerEndMigration();
    virtual bool API_ClientEndMigration();
    virtual void API_UpdateDebugOutput(unsigned int &uX, unsigned int &uY);
    virtual bool API_ClientMessageHandler(unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody);
    virtual bool API_ServerMessageHandler(const Asura_ReliableConnectionID &xID, unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody);
    virtual bool API_GetPrivateSlotPassword(unsigned int &uPassword);
    virtual void API_SetAllowJoinInProgress(const bool bAllowJoinInProgress);
    virtual unsigned __int64 API_GetCurrentLobbyId();
    virtual bool API_ReturnToLobby();
    virtual bool API_JoinLobbyFromCommandLine(const wchar_t *wszPartyDetails);
    virtual const char *API_GetMessageDebugText(unsigned int uMsgID);
public:
    virtual void API_FillConnectData(Asura_Lobby_ConnectData &xData);
    virtual unsigned __int64 API_GetLobbyID(const Asura_Lobby_ListEntry &xListEntry) const;
protected:
    void Platform_GetDefaultLocalPlayerName(wchar_t *wszBuffer, unsigned int uBufferLength);
};

// pdbx: 0x1825D, 200 bytes, vtable 0x01991520
class Asura_LAN_Lobby : public Asura_Lobby {
public:
    // match: 0x010C6190
    Asura_LAN_Lobby(unsigned int uMaxPlayers, unsigned int uPrivateSlots, const Asura_Lobby_Attributes &xAttributes, Asura_Lobby_HostScoreCalculator_Item **s_ppxHostCalculatorItems, bool bAllowJoinInProgress)
        : Asura_Lobby(uMaxPlayers, uPrivateSlots, xAttributes, s_ppxHostCalculatorItems, bAllowJoinInProgress)
    {
    }
    // match: 0x010C6280
    virtual ~Asura_LAN_Lobby() {}
    virtual Asura_Lobby_Player *API_AllocatePlayer();
    virtual bool API_AddPlayer(const Asura_Lobby_Player &xPlayer);
    virtual void API_RemovePlayer(const Asura_Lobby_Player &xPlayer, int iRSDisconnectionReason);
    virtual void API_FillLobbyData();
    virtual void API_UpdateAttributes();
};

// pdbx: 0x24E13, 184 bytes, vtable 0x019918B8
class Asura_LAN_Lobby_Player : public Asura_Lobby_Player {
public:
    // match: 0x010C87A0
    Asura_LAN_Lobby_Player(Asura_LAN_Lobby &xLobby)
        : Asura_Lobby_Player(xLobby)
    {
        m_xData.Clear();
    }
    // match: 0x010C8BC0
    virtual ~Asura_LAN_Lobby_Player() {}
    virtual void API_Initialise();
    virtual void API_DoPlayerListAction(const Asura_Platform_Lobby_PlayerData &xPlatformData) const;
    virtual ASURA_LOBBY_NATTYPE API_GetNATType() const;
};

// pdbx: 0x18280, 32 bytes, vtable 0x019919FC
class Asura_LAN_GameCompletionHistory : public Asura_GameCompletionHistory {
public:
    // match: 0x010C9940
    static unsigned int GetStaticClassHash() { return 0xA842B699u; }
    // match: 0x010C9A80
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x010C9A20
    Asura_LAN_GameCompletionHistory() {}
    // match: 0x010C9B40
    virtual ~Asura_LAN_GameCompletionHistory() {}
protected:
    virtual void API_GetData_Start();
    virtual bool API_GetData_Update();
    virtual void API_WriteData_Start();
    virtual bool API_WriteData_Update();
};
