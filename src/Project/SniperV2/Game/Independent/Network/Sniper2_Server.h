#pragma once

#include "Collections/Deprecated/Asura_LinkList.h"
#include "Core/Sniper2_Settings.h"

class Asura_Chunk_Memory_Stream;
class Asura_Message;
class Sniper2_ServerEntity_PlayerInfo;
















class Sniper2_Server {
public:
    static void OnGameCoreInitialise();
    static void OnGameCoreShutdown();
    static void MessageHandler(const Asura_Message *);
    static void ClientCreateMessagesSent(unsigned int);
    static void BeginClientInitialisation();
    static void UpdateClientInitialisation();
    static void ClearInitialisationData();
    static bool AnyClientsWaiting();
    static void PlayerConnected(const unsigned int);
    static void SendStartMultiplayerMatchMessage(unsigned int);
    static void SendRestartMessage();
    static void SendRotateMapMessage();
    static bool s_bInfiltrator;
    static bool Sniper2_DeliverMessageToServerEntityCallback(const Asura_Message *);
private:
    static bool ProcessPlayerConnectedMessage(const Asura_Message *);
    static bool ProcessPlayerDisconnectedMessage(const Asura_Message *);
    static bool ProcessLoadoutConfirmationMessage(Asura_Chunk_Memory_Stream &);
    static bool ProcessPlayerPausedMessage(const Asura_Message *);
    static bool ProcessPlayerActorCreateMessage(const Asura_Message *);
    static int ChooseStartPointNoTeam(unsigned int, int);
    static int ChooseStartPointTeamBased(Sniper2_ServerEntity_PlayerInfo *, int);
    static int ChooseStartPointCoop(Sniper2_ServerEntity_PlayerInfo *, int);
    static int ChooseStartPointPlayerSlot(PlayerSlot);
    static void AddClientForInitialisation(const unsigned int);
    static void SetupClientForInitialisation(const unsigned int);
























    struct AwaitingInitialisationData {

        // match: 0x0168CDC0
        unsigned int GetGuid() { return m_uClientGuid; }
        /* 0x0000 */ unsigned int m_uClientGuid;
        enum ClientAwaitingInitialisationState {
            WAITING = 0,
            STARTED = 1,
            CREATING = 2,
            COMPLETED = 3,
        };
        /* 0x0004 */ ClientAwaitingInitialisationState m_eState;
    };
    Sniper2_Server();
    Sniper2_Server(const Sniper2_Server &);
    ~Sniper2_Server();
    Sniper2_Server &operator=(const Sniper2_Server &);
    static void CreatePlayerInfo(unsigned int);
    static void CreatePlayerActor(unsigned int);
    static Asura_LinkList<AwaitingInitialisationData *> s_xClientsInitialising;
    static float s_fAllClientsInitialisedDelay;
    static bool s_bClientsInitialised;
};

// guess: placement: of the headers its three users read (Sniper2_Player, Sniper2_Server, Sniper2_ServerEntity_Actor), the narrowest
class Sniper2_Message_CreatePlayerActor {
public:
    /* 0x0000 */ bool m_bRespawn;
};
