#include "Network/Asura_Network.h"
#include "Core/Asura_Classified_List.h"
#include "Core/Asura_Core.h"
#include "Core/Asura_Handle.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_Logfile.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_EntityClass_Registry.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_MessageHeader.h"
#include "Network/Asura_NetDebug.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Online/Asura_Lobby.h"
#include "SpecialFX/Asura_CollisionFX_System.h"
#include "SpecialFX/Asura_CollisionFX_Messages.h"
#define ASURA_GUID_CLIENT_START 1000
#define ASURA_GUID_CLIENT_END 99999
#define ASURA_INVALID_HANDLE -1
#define ASURA_NETWORK_MESSAGE_BUFFER_SIZE 1168
static const unsigned int uASURA_MAX_PLAYERS_PER_MACHINE = 4;
// data: 0x01981300
static const float fASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES = 0.1f;
// data: 0x01A2F3B4
static unsigned int ASURA_NETWORK_MAX_NO_OF_MESSAGES = 1000;
// data: 0x01A2F3B8
static unsigned int dbg_uMaxSimultaneousClientsReceivingCreateMessages = 4;
// data: 0x01A2F3E0
static Asura_Network::MSG_LOG_LEVEL g_eForceNetworkMsgLogLevel = Asura_Network::MSG_LOG_LEVEL_NUM_LEVELS;
// data: 0x01A2F3E4
static const char *NETWORK_MSG_LOGFILE_SENT = "logfiles\\network_msgs.log";
// data: 0x01A2F3E8
static const char *NETWORK_MSG_LOGFILE_RECEIVED = "logfiles\\network_msgs_received.log";
// data: 0x01BCE6EC
const Asura_Guid_Wrapper xASURA_GUID_WRAPPER_UNSET(ASURA_GUID_UNREGISTERED);





















































// match: 0x010711B0
// stop: 0-byte-diff relocation CRC on VC9 internal switch/$LN/ucIgnore label
const char *GetStringFromNDR_Internal(ASURA_NETWORK_DISCONNECT_REASON eReason)
{
    switch (eReason) {
    case ASURA_NDR_NOTDISCONNECTED: return "ASURA_NDR_NOTDISCONNECTED";
    case ASURA_NDR_UNKNOWN: return "ASURA_NDR_UNKNOWN";
    case ASURA_NDR_SERVERQUIT: return "ASURA_NDR_SERVERQUIT";
    case ASURA_NDR_SERVERKICK: return "ASURA_NDR_SERVERKICK";
    case ASURA_NDR_VOTED: return "ASURA_NDR_VOTED";
    case ASURA_NDR_CHECKSUM: return "ASURA_NDR_CHECKSUM";
    case ASURA_NDR_CHEATING: return "ASURA_NDR_CHEATING";
    case ASURA_NDR_CDKEY: return "ASURA_NDR_CDKEY";
    case ASURA_NDR_SERVERFULL: return "ASURA_NDR_SERVERFULL";
    case ASURA_NDR_PASSWORD: return "ASURA_NDR_PASSWORD";
    case ASURA_NDR_VERSION: return "ASURA_NDR_VERSION";
    case ASURA_NDR_TIMEOUT: return "ASURA_NDR_TIMEOUT";
    case ASURA_NDR_NETWORKING_ERROR: return "ASURA_NDR_NETWORKING_ERROR";
    case ASURA_NDR_SERVER_RESET: return "ASURA_NDR_SERVER_RESET";
    case ASURA_NDR_WRONG_CHALLENGE_RESPONSE: return "ASURA_NDR_WRONG_CHALLENGE_RESPONSE";
    case ASURA_NDR_CLIENT_RESET: return "ASURA_NDR_CLIENT_RESET";
    case ASURA_NDR_CONNECTION_DROPPED: return "ASURA_NDR_CONNECTION_DROPPED";
    case ASURA_NDR_PROFILE_LOGGED_OUT: return "ASURA_NDR_PROFILE_LOGGED_OUT";
    case ASURA_NDR_FAILED_TO_LIST_SERVER: return "ASURA_NDR_FAILED_TO_LIST_SERVER";
    case ASURA_NDR_IDLE: return "ASURA_NDR_IDLE";
    case ASURA_NDR_RELIABLESOCKET_ERROR: return "ASURA_NDR_RELIABLESOCKET_ERROR";
    case ASURA_NDR_NOTINLOBBY: return "ASURA_NDR_NOTINLOBBY";
    case ASURA_NDR_MISSING_CONTENT: return "ASURA_NDR_MISSING_CONTENT";
    case ASURA_NDR_MATCHMAKING_SERVERQUIT: return "ASURA_NDR_MATCHMAKING_SERVERQUIT";
    case ASURA_NDR_GAME_IN_PROGRESS: return "ASURA_NDR_GAME_IN_PROGRESS";
    case ASURA_NDR_UNABLE_TO_FIND_SERVER: return "ASURA_NDR_UNABLE_TO_FIND_SERVER";
    case ASURA_NDR_USER_BLOCKED: return "ASURA_NDR_USER_BLOCKED";
    case ASURA_NDR_CLIENTQUIT: return "ASURA_NDR_CLIENTQUIT";
    case ASURA_NDR_NUM_REASONS: return "ASURA_NDR_NUM_REASONS";
    case ASURA_NDR_START_PROJECT_REASONS: return "ASURA_NDR_START_PROJECT_REASONS";
    default: break;
    }







    ASURA_ASSERT(false, "Missing NDR Description");
    return NULL;
}



























class Asura_Network_GuidRecycler {
public:
    // match: 0x01071F30
    Asura_Network_GuidRecycler()
    {
        m_uNumEntries = 0u;
    }

    // match: 0x01073110
    bool Contains(unsigned int uGuid)
    {
        for (unsigned int u = 0u; u < m_uNumEntries; ++u) {
            if (m_axEntries[u].m_uGuid == uGuid) {
                return true;
            }
        }
        return false;
    }



    // match: 0x01073190
    // stop: 0-byte-diff relocation CRC on VC9 internal ucIgnore scope number
    void Add(unsigned int uGuid)
    {
        if (uGuid > 1031u) {
            return;
        }




        ASURA_ASSERT(!Contains(uGuid), "duplicate guid in recycler");
        if (m_uNumEntries < 32u) {
            unsigned int uEntry = m_uNumEntries++;
            m_axEntries[uEntry].m_uGuid = uGuid;
            m_axEntries[uEntry].m_uTime = Asura_Timers::GetMSecsSinceStart();
            return;
        }



        ASURA_ASSERT(false, "not enough storage to recycle guid");
    }


    // match: 0x010761A0
    unsigned int Get()
    {
        if (m_uNumEntries != 0u) {
            unsigned int uCurTime = Asura_Timers::GetMSecsSinceStart();


            ASURA_ASSERT(uCurTime >= m_axEntries[0].m_uTime, "time went backwards?");
            unsigned int uElapsedTime = uCurTime - m_axEntries[0].m_uTime;
            if (uElapsedTime >= 30000u) {
                unsigned int uReturnValue = m_axEntries[0].m_uGuid;
                --m_uNumEntries;
                for (unsigned int u = 0u; u < m_uNumEntries; ++u) {
                    m_axEntries[u] = m_axEntries[u + 1];
                }
                return uReturnValue;
            }
        }
        return ASURA_GUID_UNREGISTERED;
    }

private:
    Asura_Network_GuidRecycler_Entry m_axEntries[32];
    unsigned int m_uNumEntries;
};

class Asura_Network_ClientMachineStatus {
public:









    // match: 0x01071F80
    Asura_Network_ClientMachineStatus()
    {
        m_uNumberOfPlayers = 0u;
        m_uMaxNumberOfPlayers = 0u;
    }

    // match: 0x01076440
    void Initialise(unsigned int uMaxNumberOfPlayers)
    {
        ASURA_ASSERT(uMaxNumberOfPlayers <= uASURA_MAX_PLAYERS_PER_MACHINE, "max players too big");
        m_uMaxNumberOfPlayers = uMaxNumberOfPlayers;
    }

    // match: 0x010764F0
    void Reset()
    {
        m_uNumberOfPlayers = 0u;
        m_uMaxNumberOfPlayers = 0u;
    }
    // match: 0x01072190
    ~Asura_Network_ClientMachineStatus()
    {
    }
    // match: 0x01074C70
    bool DoesMachineHavePlayer(unsigned int uGuid) const
    {
        for (unsigned int i = 0u; i < m_uNumberOfPlayers; ++i) {
            if (m_auPlayerGuids[i] == uGuid) {
                return true;
            }
        }
        return false;
    }



    // match: 0x01071FD0
    void AddPlayer(unsigned int uGuid)
    {
        ASURA_ASSERT(m_uNumberOfPlayers<m_uMaxNumberOfPlayers, "too many players");
        if (m_uNumberOfPlayers < m_uMaxNumberOfPlayers) {
            m_auPlayerGuids[m_uNumberOfPlayers++] = uGuid;
            return;
        }
        Asura_CommandConsole::Printf(L" ERROR: cannot add player %d to machine: too many players (%d) ", uGuid, m_uNumberOfPlayers);
    }






    // match: 0x01076870
    void RemovePlayers() const
    {
        Asura_Message *pxMsg = Asura_Network::CreateMessage(159, 8u, 0, NULL);
        if (pxMsg != NULL) {
            pxMsg->To = 0u;
            pxMsg->From = 0u;
            for (unsigned int u = 0u; u < m_uNumberOfPlayers; ++u) {
                Asura_MsgData_PlayerDisconnected *pxData = static_cast<Asura_MsgData_PlayerDisconnected *>(pxMsg->GetData());
                if (pxData != NULL) {
                    pxData->PlayerGuid = m_auPlayerGuids[u];
                    pxData->m_eReason = ASURA_NDR_UNKNOWN;
                }
                Asura_Network::Send(pxMsg, false, true);
            }
            Asura_Network::DestroyMessage(pxMsg);
        }
    }




    // match: 0x01074CF0
    unsigned int GetNumberOfPlayers() const
    {
        return m_uNumberOfPlayers;
    }
    // match: 0x01074D30
    unsigned int GetPlayerGuid(unsigned int uIdx) const
    {
        return m_auPlayerGuids[uIdx];
    }

private:
    unsigned int m_uMaxNumberOfPlayers;
    unsigned int m_uNumberOfPlayers;
    unsigned int m_auPlayerGuids[4];
};

// data: 0x01A2F3BC
wchar_t Asura_Network::s_awcHostName[16] = L"host";
// data: 0x01A2F3DC
bool Asura_Network::s_bLogMessagesSent = true;
// data: 0x01BCE5DA
bool Asura_Network::s_bReceivedValidClientGuids = false;
// data: 0x01BCE5DB
bool Asura_Network::s_bServer = false;
// data: 0x01BCE5F2
bool Asura_Network::s_bReadyForMessages = false;
// data: 0x01BCE5F3
bool Asura_Network::s_bConnectionOkay = false;
// data: 0x01BCE614
unsigned int Asura_Network::s_uNextGuidForNewClients = 0;
// data: 0x01BCE618
unsigned int Asura_Network::s_uInitialClientGuid = 0;
// data: 0x01BCE61C
unsigned int Asura_Network::s_uNextClientGuid = 0;
// data: 0x01BCE620
Asura_Tracking_Handle_List *Asura_Network::s_pxClientMachineHandleList = NULL;
// data: 0x01BCE624
Asura_Network_ClientMachineStatus *Asura_Network::s_pxClientMachineStatus = NULL;
// data: 0x01BCE628
Asura_Network_PlayerInfo *Asura_Network::s_pxPlayerInfo = NULL;
// data: 0x01BCE62C
float Asura_Network::s_fTimeSinceLastClientUpdates = 0.0f;
// data: 0x01BCE630
unsigned int Asura_Network::s_uPeakNumberOfPlayers = 0;
// data: 0x01BCE634
unsigned int Asura_Network::s_uMaxNumberOfPlayers = 0;
// data: 0x01BCE638
unsigned int Asura_Network::s_uNumberOfPlayers = 0;
// data: 0x01BCE63C
unsigned int Asura_Network::s_uMaxNumberOfMachines = 0;
// data: 0x01BCE640
unsigned int Asura_Network::s_uNumberOfMachines = 0;
// data: 0x01BCE644
bool Asura_Network::s_bWaitingForConnection = false;
// data: 0x01BCE645
bool Asura_Network::s_bDedicatedServer = false;
// data: 0x01BCE646
bool Asura_Network::s_bExternalNetworkActive = false;
// data: 0x01BCE647
bool Asura_Network::s_bSendThisFrame = false;
// data: 0x01BCE648
void (__cdecl *Asura_Network::s_pfnProject_ServerMessageHandler)(const Asura_Message *) = NULL;
// data: 0x01BCE64C
void (__cdecl *Asura_Network::s_pfnProject_ClientMessageHandler)(const Asura_Message *) = NULL;
// data: 0x01BCE650
unsigned int Asura_Network::s_uSendToSpecificMachineGuid = 0;
// data: 0x01BCE654
bool (__cdecl *Asura_Network::s_pfnProjectHasAccurateSendTime)(const Asura_Message *) = NULL;
// data: 0x01BCE659
static bool dbg_bPrintMessagesAddedToQueue = false;
// data: 0x01BCE65A
static bool dbg_bPrintAllBufferedMessages = false;
// data: 0x01BCE65B
static bool dbg_bTestNetMsgSystemFromClient = false;
// data: 0x01BCE65C
static Asura_Message_Node *g_pxMessageQueue = NULL;
// data: 0x01BCE660
static Asura_Message_Node *g_pxMessageQueueLast = NULL;
// data: 0x01BCE664
static void *g_pMessageData = NULL;
// data: 0x01BCE668
static void *g_pMessageDataBuffer = NULL;
// data: 0x01BCE66C
bool Asura_Network::s_bIsPlayingOnInternet = false;
// data: 0x01BCE66D
bool Asura_Network::s_bLogMessagesReceived = false;
// data: 0x01BCE66E
bool Asura_Network::s_bMigrating = false;
// data: 0x01BCE670
Asura_Mempool *Asura_Network::s_pxMessagePool = NULL;
// data: 0x01BCE674
ASURA_NETWORK_DISCONNECT_REASON Asura_Network::s_eReasonForDisconnection = ASURA_NDR_NOTDISCONNECTED;
// data: 0x01BCE678
Asura_Network_MessageBuffer_Manager *Asura_Network::s_pxMsgBuffManager = NULL;
// data: 0x01BCE67C
Asura_Network_GuidRecycler *Asura_Network::s_pxGuidRecycler = NULL;
// data: 0x01BCE680
Asura_Network::MSG_LOG_LEVEL Asura_Network::s_eMsgLogLevel = Asura_Network::MSG_LOG_LEVEL_NONE;
// data: 0x01BCE684
unsigned int Asura_Network::s_uTimeOfLastMessageReceived = 0;
// data: 0x01BCE688
void (__cdecl *Asura_Network::s_pfnClientCreateMessagesSentFn)(unsigned int) = NULL;
// data: 0x01BCE6F0
Asura_LinkList<unsigned int> Asura_Network::s_xClientsAwaitingCreateMessages;
// data: 0x01BCE6FC
Asura_LinkList<Asura_Network::CreatingClientData *> Asura_Network::s_xClientsReceivingCreateMessages;
// data: 0x01BCE708
Asura_LinkList<unsigned int> Asura_Network::s_xClientsIgnoringNetMsgUpdates;























































// match: 0x01075360
static void *AllocateMessageData(unsigned int uSize)
{
    if (g_pMessageData == NULL && uSize <= 1024u) {

        ASURA_ASSERT(g_pMessageDataBuffer, "Message data buffer has not been allocated");
        g_pMessageData = g_pMessageDataBuffer;
        return g_pMessageData;
    }
    return Asura_Allocate(uSize, __FILE__, __LINE__, 0u);
}
// match: 0x01075530
static void FreeMessageData(void *pData)
{
    if (g_pMessageData == pData) {

        ASURA_ASSERT(g_pMessageDataBuffer == pData, "");
        g_pMessageData = NULL;
        return;
    }

    Asura_Deallocate(pData, __FILE__, __LINE__);
}









// match: 0x01071500
// stop: 0-byte-diff relocation CRC on VC9 internal ucIgnore scope number
void Asura_Network::Initialise(bool bExternalNetworkRequired, bool bIsServer, void (__cdecl *pfnServerMessageHandler)(const Asura_Message *), void (__cdecl *pfnClientMessageHandler)(const Asura_Message *), unsigned int uNumberOfLocalPlayers, unsigned int uMaxNumberOfPlayers, unsigned int uMaxNumberOfMachines, const char *szIPAddressToConnectTo)
{



    ASURA_ASSERT(!Asura_Network::IsNetworkInitialised(), "network already initialised");
    ASURA_ASSERT(uNumberOfLocalPlayers <= uMaxNumberOfPlayers, "too many players");
    uMaxNumberOfPlayers = Asura_Maths::Max<unsigned int>(uNumberOfLocalPlayers, uMaxNumberOfPlayers);
    ASURA_ASSERT(uMaxNumberOfMachines, "can't have no machines in Asura_Network::Initialise");
    uMaxNumberOfMachines = Asura_Maths::Max<unsigned int>(1u, uMaxNumberOfMachines);
    s_bSendThisFrame = false;
    s_fTimeSinceLastClientUpdates = 0.0f;
    s_bReadyForMessages = false;
    s_bReceivedValidClientGuids = false;
    g_pxMessageQueue = NULL;
    g_pxMessageQueueLast = NULL;
    s_uNumberOfMachines = 0u;
    s_eReasonForDisconnection = ASURA_NDR_NOTDISCONNECTED;
    s_bMigrating = false;
    s_uNumberOfPlayers = uNumberOfLocalPlayers;
    if (bIsServer) {
        if (Asura_Lobby_System::IsMigratingGame()) {



















            ASURA_ASSERT(uNumberOfLocalPlayers == 1, "Game migration only supported for player hosted games with one person per machine");
            unsigned int uHighestGuid = Asura_Lobby_System::FindHighestPlayerGuid();
            unsigned int uHostGuid = Asura_Lobby_System::FindLocalPlayerGuid();


            ASURA_ASSERT(uHighestGuid >= ASURA_GUID_CLIENT_START && uHighestGuid < ASURA_GUID_CLIENT_END, "");
            s_bMigrating = true;
            s_uNextClientGuid = uHostGuid;
            s_uInitialClientGuid = uHostGuid;
            s_uNextGuidForNewClients = uHighestGuid + 1;
        } else {
            s_uNextClientGuid = ASURA_GUID_CLIENT_START;
            s_uInitialClientGuid = s_uNextClientGuid;
            s_uNextGuidForNewClients = Asura_Maths::Max<unsigned int>(uNumberOfLocalPlayers, 1u) + ASURA_GUID_CLIENT_START;
        }
    } else {
        s_uNextClientGuid = ASURA_GUID_UNREGISTERED;
        s_uInitialClientGuid = ASURA_GUID_UNREGISTERED;
        s_uNextGuidForNewClients = ASURA_GUID_UNREGISTERED;
    }
    s_uSendToSpecificMachineGuid = ASURA_GUID_UNREGISTERED;
    s_bExternalNetworkActive = bExternalNetworkRequired;
    s_bServer = bIsServer;
    s_bDedicatedServer = (uNumberOfLocalPlayers == 0u);
    if (s_bDedicatedServer) {
        __Asura_OutputToDebugger("Asura_Network INFO: dedicated %s client entities\n", pfnClientMessageHandler != NULL ? "has" : "does not have");
    }
    if (!s_bExternalNetworkActive) {
        s_uMaxNumberOfMachines = 1u;
        s_bIsPlayingOnInternet = false;
    } else {
        s_uMaxNumberOfMachines = uMaxNumberOfMachines;
        if (s_bDedicatedServer) {
            ++s_uMaxNumberOfMachines;
        }
        s_bIsPlayingOnInternet = Asura_Lobby_System::IsPlayingOnline();
    }
    s_uPeakNumberOfPlayers = 0u;
    s_uMaxNumberOfPlayers = uMaxNumberOfPlayers;




























    s_pxPlayerInfo = new Asura_Network_PlayerInfo[uMaxNumberOfPlayers];

    s_pxMessagePool = new Asura_Mempool(32u, ASURA_NETWORK_MAX_NO_OF_MESSAGES, NULL);

    s_pxClientMachineStatus = new Asura_Network_ClientMachineStatus[s_uMaxNumberOfMachines];
    s_pxClientMachineHandleList = new Asura_Tracking_Handle_List(s_uMaxNumberOfMachines);


    g_pMessageDataBuffer = Asura_AllocateAlign(1024u, ASURA_ALIGN_16_BYTE, __FILE__, __LINE__, 0u);
    AddMachineToGame(uNumberOfLocalPlayers);
    if (bIsServer) {
        for (unsigned int uPlayer = 0u; uPlayer < uNumberOfLocalPlayers; ++uPlayer) {
            const unsigned int uGuid = s_uNextClientGuid + uPlayer;








            ASURA_ASSERT(uGuid >= ASURA_GUID_CLIENT_START && uGuid < ASURA_GUID_CLIENT_END, "");
            s_pxClientMachineStatus[0].AddPlayer(uGuid);
            s_pxPlayerInfo[uPlayer].m_uGuid = uGuid;
        }
    }
    s_pfnProject_ServerMessageHandler = pfnServerMessageHandler;



    ASURA_ASSERT((s_pfnProject_ServerMessageHandler != NULL) == s_bServer, "");
    s_pfnProject_ClientMessageHandler = pfnClientMessageHandler;
    if (s_bExternalNetworkActive) {
        Asura_NetMsg_System::Initialise();
        if (s_bServer) {










            s_pxMsgBuffManager = new Asura_Network_MessageBuffer_Manager(s_uMaxNumberOfMachines);
        } else {


            s_pxMsgBuffManager = new Asura_Network_MessageBuffer_Manager(1);
        }
        PlatformInitialise();
        if (s_bServer) {
            StartServer();




            s_pxGuidRecycler = new Asura_Network_GuidRecycler;
        } else {
            s_bWaitingForConnection = false;
            StartClient(szIPAddressToConnectTo);
        }
    }
    if (s_bServer) {
        s_bWaitingForConnection = false;
        s_bConnectionOkay = true;
    }
    __Asura_OutputToDebugger("Network initialised. External network = %d, Internet = %d, Server = %d.\n", s_bExternalNetworkActive, s_bIsPlayingOnInternet, s_bServer);
}











// match: 0x010721D0
void Asura_Network::ResetPlayerStatus()
{
    s_uNextClientGuid = s_uInitialClientGuid;
}


// match: 0x01072210
// stop: 0-byte-diff relocation CRC on VC9 internal ucIgnore scope number
void Asura_Network::Shutdown()
{
    s_bReadyForMessages = false;
    s_bSendThisFrame = false;
    s_fTimeSinceLastClientUpdates = 0.0f;
    if (s_bExternalNetworkActive) {
        FlushBufferedMessages();
        Asura_NetMsg_System::Shutdown();
        if (s_bServer) {
            StopServer();
        } else {
            StopClient();
        }
        PlatformShutdown();
    } else {
        Asura_NetMsg::UnregisterAll();
    }
    while (g_pxMessageQueue != NULL) {
        Asura_Message_Node *next = g_pxMessageQueue->Next;
        DestroyMessage(g_pxMessageQueue->Message);
        delete g_pxMessageQueue;
        g_pxMessageQueue = next;
    }
    g_pxMessageQueueLast = NULL;









































    ASURA_ASSERTF(!s_pxMessagePool || s_pxMessagePool->GetNumAllocated() == 0, "Leaked %d network messages. Possible memory leak.", s_pxMessagePool->GetNumAllocated());
    if (s_pxMessagePool != NULL && s_pxMessagePool->GetNumAllocated()) {
        Asura_Mempool_ConstIterator xIt(*s_pxMessagePool);
        while (!xIt.Done()) {
            const Asura_Message *pxMessage = static_cast<const Asura_Message *>(static_cast<const void *>(xIt.GetCurrent()));
            const char *szID = GetMsgIDDesc(pxMessage->GetMsgID());



            ASURA_ASSERTF(0, "Leaked message from %u to %u, ID %s", pxMessage->GetFromGuid(), pxMessage->GetToGuid(), szID);
            xIt.Next();
        }
    }
    delete s_pxMessagePool;
    s_pxMessagePool = NULL;
    delete[] s_pxPlayerInfo;
    s_pxPlayerInfo = NULL;
    delete[] s_pxClientMachineStatus;
    s_pxClientMachineStatus = NULL;
    delete s_pxClientMachineHandleList;
    s_pxClientMachineHandleList = NULL;
    if (s_bExternalNetworkActive) {
        delete s_pxMsgBuffManager;
        s_pxMsgBuffManager = NULL;
    }
    delete s_pxGuidRecycler;
    s_pxGuidRecycler = NULL;











    Asura_DeallocateAlign(g_pMessageDataBuffer, __FILE__, __LINE__);
    s_pfnProject_ClientMessageHandler = NULL;
    s_pfnProject_ServerMessageHandler = NULL;
    s_xClientsAwaitingCreateMessages.Clear();
    s_xClientsIgnoringNetMsgUpdates.Clear();
    Asura_ListElt<CreatingClientData *> *pxElement = s_xClientsReceivingCreateMessages.Front();
    while (pxElement != NULL) {
        Asura_ListElt<CreatingClientData *> *pxCurrentElement = pxElement;
        pxElement = pxElement->Next();
        CreatingClientData *pxData = pxCurrentElement->Data();
        s_xClientsReceivingCreateMessages.Remove(pxCurrentElement);
        delete pxData;
    }
    s_pfnClientCreateMessagesSentFn = NULL;
    s_bExternalNetworkActive = false;
    s_bIsPlayingOnInternet = false;
    s_bMigrating = false;
    __Asura_OutputToDebugger("Network shut down.\n");
}


















// match: 0x01072CF0
bool Asura_Network::IsWaitingForClientGuid()
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    if (!s_bServer) {
        return !s_bReceivedValidClientGuids;
    } else {
        return false;
    }
}



// match: 0x01072DC0
void Asura_Network::StartGame()
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    ForceClientUpdateAtEndOfFrame();



    ASURA_ASSERT(!IsWaitingForClientGuid(), "client guids not recieved; will block");
    if (!s_bServer) {
        while (!s_bReceivedValidClientGuids) {
            Update();
            Asura_Timers::HandlePrimaryTimer();
        }
    }
    s_bReadyForMessages = true;
    Platform_StartGame();
    if (!s_bExternalNetworkActive && IsServer()) {
        Asura_LinkList_It<unsigned int> xIt(s_xClientsAwaitingCreateMessages, NULL);
        while (!xIt.Done()) {
            Asura_ListElt<unsigned int> *pxElement = s_xClientsAwaitingCreateMessages.Front();
            if (GetMachineForPlayer(pxElement->Data(), false) == 0) {
                SendAllClientCreateMessages(pxElement->Data());
                if (s_pfnClientCreateMessagesSentFn != NULL) {
                    s_pfnClientCreateMessagesSentFn(pxElement->Data());
                }
                xIt.DeleteCurrent();
            } else {
                xIt.Next();
            }
        }
    }
    if (s_bMigrating && IsServer() && s_pxGuidRecycler != NULL) {
        for (unsigned int uGuid = 1001u; uGuid < s_uNextGuidForNewClients; ++uGuid) {
            bool bGuidInUse = false;
            for (unsigned int uPlayer = 0u; uPlayer < GetNumberOfPlayers(); ++uPlayer) {
                if (GetPlayerGuid(uPlayer) == uGuid) {
                    bGuidInUse = true;
                    break;
                }
            }
            if (!bGuidInUse && !s_pxGuidRecycler->Contains(uGuid)) {
                s_pxGuidRecycler->Add(uGuid);
            }
        }
    }
    s_bMigrating = false;
}






















































// match: 0x01073310
void Asura_Network::ForceClientUpdateAtEndOfFrame()
{
    s_fTimeSinceLastClientUpdates = fASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES;
    s_bSendThisFrame = true;
}
// match: 0x01073360
bool Asura_Network::ShouldMessageBeSentToClient(const Asura_Message *pxMessage, unsigned int uClientID)
{
    if (pxMessage != NULL && pxMessage->GetMsgID() == 155) {
        const Asura_ListElt<unsigned int> *pxElement = s_xClientsIgnoringNetMsgUpdates.Front();
        while (pxElement != NULL) {
            if (pxElement->Data() == uClientID) {
                return false;
            }
            pxElement = pxElement->Next();
        }
    }
    return Project_ShouldMessageBeSentToClient(pxMessage, uClientID);
}









// match: 0x01073410
void Asura_Network::Update()
{
    if (!IsNetworkInitialised()) {
        return;
    }
    Asura_CPUProfile_Renderer::SetName(40, "Network Messages");
    Asura_CPUProfile_Renderer::StartProfile(40);
    s_fTimeSinceLastClientUpdates += Asura_Timers::GetFrameTime();
    const float fEpsilon = 0.01f;
    if (s_fTimeSinceLastClientUpdates >= fASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES - fEpsilon) {
        s_bSendThisFrame = true;
    }
    if (s_bExternalNetworkActive) {
        PlatformUpdate();
        if (IsServer()) {
            UpdateClientCreateMessageList();
        }
        Platform_LockMessageQueue();
        unsigned int uNumberOfMessages = 0u;
        if (g_pxMessageQueue != NULL && !IsServer()) {
            float fEarliest = LargeFloat;
            Asura_Message_Node *pxMsgNode = g_pxMessageQueue;
            while (pxMsgNode != NULL) {
                const Asura_Message *pxMessage = pxMsgNode->Message;
                if ((s_pfnProjectHasAccurateSendTime == NULL || s_pfnProjectHasAccurateSendTime(pxMessage)) && (!pxMessage->IsUsingGuaranteedDelivery() || !Asura_Timers::HasServerAbsoluteTimeBeenSynchronised())) {
                    if (pxMessage->GetSentTime() < fEarliest) {
                        fEarliest = pxMessage->GetSentTime();
                    }
                }
                pxMsgNode = pxMsgNode->Next;
            }
            if (fEarliest != LargeFloat) {
                Asura_Timers::UpdateServerAbsoluteTime(fEarliest, GetLatency(), false);
            }
        }
        while (g_pxMessageQueue != NULL) {
            Asura_Message_Node *pxNext = g_pxMessageQueue->Next;
            Send(g_pxMessageQueue->Message, true, false);
            delete g_pxMessageQueue;
            g_pxMessageQueue = pxNext;
            ++uNumberOfMessages;
        }
        g_pxMessageQueueLast = NULL;
        Platform_UnlockMessageQueue();
        if (uNumberOfMessages != 0u) {
            s_uTimeOfLastMessageReceived = Asura_Timers::GetMSecsSinceStart();
        }
    }
    s_uPeakNumberOfPlayers = Asura_Maths::Max<unsigned int>(s_uNumberOfPlayers, s_uPeakNumberOfPlayers);
    Asura_CPUProfile_Renderer::StopProfile(40);
}










































































// match: 0x010736E0
void Asura_Network::EndOfFrameUpdate()
{
    if (!IsNetworkInitialised()) {
        return;
    }
    Asura_CPUProfile_Renderer::SetName(40, "Network Messages");
    Asura_CPUProfile_Renderer::StartProfile(40);
    if (s_bSendThisFrame) {
        s_fTimeSinceLastClientUpdates = 0.0f;
        if (s_bServer) {
            if (s_bExternalNetworkActive) {
                Asura_NetMsg_System::BeginUpdate();
            }
            Asura_Entity_System::GetClientUpdates(true);
        }
        if (s_bExternalNetworkActive && s_bServer) {
            Asura_NetMsg_System::SendUpdate();
            Asura_CollisionFX_System::SendClientUpdateMessage();
        }
        FlushBufferedMessages();
        s_bSendThisFrame = false;
    } else if (s_bServer) {
        if (s_bExternalNetworkActive) {
            Asura_NetMsg_System::BeginUpdate();
        }
        Asura_Entity_System::GetClientUpdates(false);
    }
    Platform_EndOfFrame();
    Asura_CPUProfile_Renderer::StopProfile(40);
}





























// match: 0x01073820
void Asura_Network::StartServer()
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    if (s_bExternalNetworkActive) {
        bool bOK = PlatformStartServer();




        ASURA_ASSERT(bOK, "failed to start server. Need to add error handling.");
    }
}

// match: 0x01073940
void Asura_Network::StopServer()
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    if (s_bExternalNetworkActive) {
        PlatformStopServer();
    }
}


// match: 0x01073A00
void Asura_Network::StartClient(const char *szIPAddressToConnectTo)
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    if (s_bExternalNetworkActive) {

        ASURA_ASSERT(szIPAddressToConnectTo, "must specific server address");
        s_bWaitingForConnection = true;
        s_bConnectionOkay = false;
        PlatformStartClient(szIPAddressToConnectTo);
    }
}





// match: 0x01073B30
void Asura_Network::StopClient()
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    if (s_bExternalNetworkActive) {
        PlatformStopClient();
    }
}



// match: 0x01073BF0
void Asura_Network::BufferMessageToServer(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(!IsServer(), "server shouldn't send messages to itself over external network");
    if (!pxMessage->IsUsingGuaranteedDelivery() && Asura_NetMsg_System::AddAsuraMessage(pxMessage)) {
        return;
    }
    s_pxMsgBuffManager->AddMessage(pxMessage, 0);
}












// match: 0x01073CE0
void Asura_Network::BufferMessageToAllRemoteClients(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(IsServer(), "only server should send messages to clients");
    Asura_Tracking_Handle_List_Iterator xIterator = s_pxClientMachineHandleList->GetIterator();
    xIterator.Begin();
    while (!xIterator.End()) {
        int iMachine = xIterator.GetCurrentHandle();
        if (iMachine != 0) {
            s_pxMsgBuffManager->AddMessage(pxMessage, iMachine);
        }
        xIterator.Next();
    }
}






















// match: 0x01073E30
// stop: 0-byte-diff relocation CRC on VC9 internal ucIgnore scope number
void Asura_Network::BufferMessageToSingleClient(const Asura_Message *pxMessage, int iMachine)
{
    if (iMachine == 0) {
        BufferMessageToServer(pxMessage);
        return;
    }



    ASURA_ASSERT(IsServer(), "only server should send messages to clients");
    s_pxMsgBuffManager->AddMessage(pxMessage, iMachine);
}



// match: 0x01073F10
// stop: 0-byte-diff relocation CRC on VC9 internal switch/ucIgnore label
void Asura_Network::Send(Asura_Message *pxMsg, bool bDestroyMsg, bool bSetSentTime)
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    ASURA_ASSERT(s_bServer||s_bExternalNetworkActive, "No server OR external network!?");
    ASURA_ASSERT(pxMsg, "NULL message ptr");
    if (s_uSendToSpecificMachineGuid != ASURA_GUID_UNREGISTERED) {
        SendToSpecificMachine(pxMsg, s_uSendToSpecificMachineGuid, bDestroyMsg);
        return;
    }
    if (bSetSentTime) {
        pxMsg->SentTime = Asura_Timers::GetServerAbsoluteTime();
    }
    switch (pxMsg->To) {
    case 0:
        if (s_bServer) {
            ServerMessageHandler(pxMsg);
        } else if (s_bExternalNetworkActive) {
            BufferMessageToServer(pxMsg);
        }
        break;
    case 1:
        ClientMessageHandler(pxMsg);
        break;
    case 5:
        Asura_Entity_System::DeliverMessageToAllPlayers(pxMsg);
        if (s_bServer) {
            if (s_bExternalNetworkActive) {
                AddToClientUpdatePackage(pxMsg);
            } else {
                const Asura_NetMsg *pxNetMsg = Asura_NetMsg::FindNetMsgObject(pxMsg->GetMsgID(), pxMsg->GetEntityClassification());
                if (pxNetMsg == NULL) {
                    Asura_Entity_System::RegisterUpdateMessage(pxMsg->GetMsgID(), pxMsg->GetEntityClassification());
                }
            }
        }
        break;
    case 6:
        Asura_Entity_System::DeliverMessageToOtherPlayers(pxMsg);
        if (s_bServer) {
            if (s_bExternalNetworkActive) {
                AddToClientUpdatePackage(pxMsg);
            } else {
                const Asura_NetMsg *pxNetMsg = Asura_NetMsg::FindNetMsgObject(pxMsg->GetMsgID(), pxMsg->GetEntityClassification());
                if (pxNetMsg == NULL) {
                    Asura_Entity_System::RegisterUpdateMessage(pxMsg->GetMsgID(), pxMsg->GetEntityClassification());
                }
            }
        }
        break;
    case 2:
        if (IsClient()) {
            Asura_Entity_System::DeliverMessageToClientEntity(pxMsg);
        }
        if (s_bServer) {
            if (s_bExternalNetworkActive) {
                AddToClientUpdatePackage(pxMsg);
            } else {
                const Asura_NetMsg *pxNetMsg = Asura_NetMsg::FindNetMsgObject(pxMsg->GetMsgID(), pxMsg->GetEntityClassification());
                if (pxNetMsg == NULL) {
                    Asura_Entity_System::RegisterUpdateMessage(pxMsg->GetMsgID(), pxMsg->GetEntityClassification());
                }
            }
        }
        break;
    case 7:























































































































        ASURA_ASSERT(IsServer(), "this isn't a server!");
        pxMsg->To = 0u;
        ServerMessageHandler(pxMsg);
        // fallthrough
    case 8:
    {

        ASURA_ASSERT(IsServer(), "this isn't a server!");
        pxMsg->To = 1u;
        Asura_Tracking_Handle_List_Iterator xIterator = s_pxClientMachineHandleList->GetIterator();
        xIterator.Begin();
        while (!xIterator.End()) {
            int uIndex = xIterator.GetCurrentHandle();
            if (uIndex != 0) {
                BufferMessageToSingleClient(pxMsg, uIndex);
            }
            xIterator.Next();
        }
        if (IsClient()) {
            Send(pxMsg, true, false);
            return;
        }
        break;
    }
    case 9:
















        ASURA_ASSERT(IsServer(), "this isn't a server!");
        pxMsg->To = 1u;
        if (s_bExternalNetworkActive) {
            BufferMessageToAllRemoteClients(pxMsg);
        }
        break;
    case 10:
    {







        ASURA_ASSERT(IsServer(), "this isn't a server!");
        pxMsg->To = 1u;
        Asura_Tracking_Handle_List_Iterator xIterator = s_pxClientMachineHandleList->GetIterator();
        xIterator.Begin();
        while (!xIterator.End()) {
            int iIndex = xIterator.GetCurrentHandle();
            if (iIndex != 0 && !s_pxClientMachineStatus[iIndex].DoesMachineHavePlayer(pxMsg->From)) {
                BufferMessageToSingleClient(pxMsg, iIndex);
            }
            xIterator.Next();
        }
        if (IsClient() && !s_pxClientMachineStatus[0].DoesMachineHavePlayer(pxMsg->From)) {
            Send(pxMsg, true, false);
            return;
        }
        break;
    }
    case 11:
    {


















        ASURA_ASSERT(IsServer(), "this isn't a server!");
        pxMsg->To = 1u;
        bool bFoundMachine = false;
        Asura_Tracking_Handle_List_Iterator xIterator = s_pxClientMachineHandleList->GetIterator();
        xIterator.Begin();
        while (!xIterator.End()) {
            int iIndex = xIterator.GetCurrentHandle();
            if (s_pxClientMachineStatus[iIndex].DoesMachineHavePlayer(pxMsg->From)) {
                bFoundMachine = true;
                if (iIndex == 0) {
                    Send(pxMsg, true, false);
                    return;
                } else {
                    BufferMessageToSingleClient(pxMsg, iIndex);
                }
                break;
            }
            xIterator.Next();
        }
        if (!bFoundMachine) {
















            ASURA_ASSERTF(bFoundMachine, "no machine found to send message to client machine with Guid %d", pxMsg->From);
            static unsigned int ls_uLastConsoleMsgTime = 0;
            unsigned int uCurTime = Asura_Timers::GetMSecsSinceStart();
            if (uCurTime > ls_uLastConsoleMsgTime + 300000) {
                ls_uLastConsoleMsgTime = uCurTime;
                Asura_CommandConsole::Printf(L"client machine with Guid %d does not exist. Known machines (%d) have players:-", pxMsg->From, GetNumberOfMachines());
                Asura_Tracking_Handle_List_Iterator xIt = s_pxClientMachineHandleList->GetIterator();
                xIt.Begin();
                while (!xIt.End()) {
                    int iIndex = xIt.GetCurrentHandle();
                    if (s_pxClientMachineStatus[iIndex].GetNumberOfPlayers()) {
                        Asura_CommandConsole::Printf(L"%d: %d", iIndex, s_pxClientMachineStatus[iIndex].GetPlayerGuid(0u));
                    }
                    xIt.Next();
                }
                Asura_CommandConsole::Printf(L"This message will not be displayed again for at least 5 minutes");
            }
        }
        break;
    }
    case 3:
    {
        if (!s_bServer) {
            BufferMessageToServer(pxMsg);
            break;
        }














        ASURA_ASSERT(IsServer(), "Sanity Check - this isn't a server!");
        Asura_Tracking_Handle_List_Iterator xIterator = s_pxClientMachineHandleList->GetIterator();
        xIterator.Begin();
        while (!xIterator.End()) {
            int iIndex = xIterator.GetCurrentHandle();
            if (s_pxClientMachineStatus[iIndex].DoesMachineHavePlayer(pxMsg->From)) {
                if (iIndex == 0) {
                    pxMsg->To = pxMsg->From;
                    Asura_Entity_System::DeliverMessageToPlayerEntity(pxMsg);
                } else {
                    pxMsg->To = 4u;
                    BufferMessageToSingleClient(pxMsg, iIndex);
                }
                break;
            }
            xIterator.Next();
        }
        break;
    }
    case 4:
        pxMsg->To = pxMsg->From;
        Asura_Entity_System::DeliverMessageToPlayerEntity(pxMsg);
        break;
    default:
        if (s_bServer) {
            if (dbg_bTestNetMsgSystemFromClient) {
                if (!Asura_NetMsg_System::AddAsuraMessage(pxMsg)) {
                    Asura_Entity_System::DeliverMessageToServerEntity(pxMsg);
                }
            } else {
                Asura_Entity_System::DeliverMessageToServerEntity(pxMsg);
            }
        } else {
            BufferMessageToServer(pxMsg);
        }
        break;
    }
    if (bDestroyMsg) {
        DestroyMessage(pxMsg);
    }
}













































































































// match: 0x01074D80
Asura_Message *Asura_Network::DuplicateMessage(const Asura_Message *pxSrcMsg, bool bPointToExistingData)
{
    const void *pvSrcData = pxSrcMsg->GetData();
    const unsigned int uDataSize = pxSrcMsg->GetDataSize();
    Asura_Message *pxNewMsg = CreateMessage(pxSrcMsg->GetMsgID(), uDataSize, pxSrcMsg->GetEntityClassification(), bPointToExistingData ? pvSrcData : NULL);
    if (pxNewMsg == NULL) {
        return NULL;
    }
    pxNewMsg->To = pxSrcMsg->To;
    pxNewMsg->From = pxSrcMsg->From;
    pxNewMsg->SentTime = pxSrcMsg->SentTime;
    pxNewMsg->m_bGuaranteed = pxSrcMsg->m_bGuaranteed;
    if (uDataSize != 0u && !bPointToExistingData) {
        Asura_Mem::Copy(pxNewMsg->GetData(), pxSrcMsg->GetData(), uDataSize);
    }
    return pxNewMsg;
}













// match: 0x01074ED0
void Asura_Network::Forward(const Asura_Message *pxMessage, unsigned int uTo, unsigned int uFrom, bool bForceUseGuaranteed, bool bSetSentTime)
{
    ASURA_ASSERT(pxMessage, "ERROR - message pointer is invalid");
    if (pxMessage == NULL) {
        return;
    }
    Asura_Message *pxNewMessage = DuplicateMessage(pxMessage, false);
    if (pxNewMessage == NULL) {
        return;
    }
    pxNewMessage->To = uTo;
    pxNewMessage->SetAsForwarded();
    if (uFrom != ASURA_GUID_UNREGISTERED) {
        pxNewMessage->From = uFrom;
    }
    if (bForceUseGuaranteed) {
        pxNewMessage->m_bGuaranteed = bForceUseGuaranteed;
    }
    Send(pxNewMessage, true, bSetSentTime);
}







// match: 0x01075050
void Asura_Network::SendToSpecificMachine(Asura_Message *pxMsg, unsigned int uClientGuid, bool bDestroyMsg)
{
    ASURA_ASSERT(IsServer(), "not server");
    if (uClientGuid == ASURA_GUID_UNREGISTERED) {
        Send(pxMsg, true, true);
        return;
    }
    int iMachine = GetMachineForPlayer(uClientGuid, false);
    if (iMachine != -1) {
        pxMsg->SentTime = Asura_Timers::GetServerAbsoluteTime();
        if (iMachine == 0) {
            Asura_Entity_System::DeliverMessageToClientEntity(pxMsg);
        } else {
            BufferMessageToSingleClient(pxMsg, iMachine);
        }
    }
    if (bDestroyMsg) {
        DestroyMessage(pxMsg);
    }
}






























// match: 0x01075190
Asura_Message *Asura_Network::CreateMessage(unsigned short messageID, unsigned int dataSize, unsigned short usEntityClassification, const void *pData)
{
    if (s_pxMessagePool == NULL) {
        return NULL;
    }
    Asura_Message *m = static_cast<Asura_Message *>(s_pxMessagePool->Allocate());





    ASURA_ASSERT(m, "failed to allocate network message");
    if (m != NULL) {
        m->To = ASURA_GUID_UNREGISTERED;
        m->From = ASURA_GUID_UNREGISTERED;
        m->m_usMsgID = messageID;
        m->m_usEntityClassification = usEntityClassification;
        m->m_uDataSize = dataSize;
        m->m_uFlags &= ~4u;
        if (dataSize != 0u) {
            if (pData != NULL) {
                m->m_pData = const_cast<void *>(pData);
            } else {
                m->m_pData = AllocateMessageData(dataSize);
                if (m->m_pData != NULL) {
                    m->m_uFlags |= 4u;
                } else {
                    DestroyMessage(m);
                    return NULL;
                }
            }
        } else {
            m->m_pData = NULL;
        }
        m->m_uFlags &= ~1u;
        m->m_uFlags &= ~2u;
        m->SentTime = Asura_Timers::GetServerAbsoluteTime();
    }
    return m;
}




























// match: 0x01075450
void Asura_Network::DestroyMessage(Asura_Message *message)
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    if (message->m_bAllocatedOwnData) {
        FreeMessageData(message->m_pData);
    }
    s_pxMessagePool->Deallocate(message);
}



// match: 0x01075610
// stop: 0-byte-diff relocation CRC on VC9 internal ucIgnore scope number
void Asura_Network::AddMessageToQueue(Asura_Message *pxMessage)
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    if (dbg_bPrintMessagesAddedToQueue) {
        __Asura_OutputToDebugger("AddMessage ID = %d, From Guid %d, To Guid %d, Data Size = %d. Data = 0x%08x. %d allocated\n", pxMessage->m_usMsgID, pxMessage->From, pxMessage->To, pxMessage->m_uDataSize, pxMessage->m_uDataSize != 0u ? pxMessage->GetData() : NULL, s_pxMessagePool->GetNumAllocated());
    }
    if (pxMessage->GetMsgID() == 154) {







        ASURA_ASSERT(pxMessage->GetDataSize(), "no data in packed message!");
        const char *pcDataPtr = static_cast<const char *>(pxMessage->GetData());
        const char *const pcEndOfData = pcDataPtr + pxMessage->GetDataSize();
        while (pcDataPtr < pcEndOfData) {
            unsigned int uSizeOfPackedData = 0u;
            Asura_MessageHeader xMsgHeader;
            pcDataPtr = static_cast<const char *>(Asura_MessagePacking::UnpackBufferToMessageHeader(pcDataPtr, pxMessage->IsUsingGuaranteedDelivery(), xMsgHeader, uSizeOfPackedData));
            Asura_Message *pxUnpackedMessage = CreateMessage(xMsgHeader.m_usMsgID, xMsgHeader.GetDataSize(), xMsgHeader.m_usEntityClassification, NULL);
            if (pxUnpackedMessage != NULL) {
                if (pxMessage->IsUsingGuaranteedDelivery()) {
                    pxUnpackedMessage->UseGuaranteedDelivery();
                }
                pxUnpackedMessage->From = xMsgHeader.m_uFromGuid;
                pxUnpackedMessage->To = xMsgHeader.m_uToGuid;
                pxUnpackedMessage->SentTime = xMsgHeader.m_fSentTime;
                if (xMsgHeader.GetDataSize()) {
                    if (uSizeOfPackedData != 0u) {
                        Asura_NetMsg_System::UnpackMessageData(*pxUnpackedMessage, uSizeOfPackedData, pcDataPtr);
                    } else {
                        Asura_Mem::Copy(pxUnpackedMessage->GetData(), pcDataPtr, xMsgHeader.GetDataSize());
                    }
                }
                AddMessageToQueue(pxUnpackedMessage);
            }
            pcDataPtr += (uSizeOfPackedData != 0u) ? uSizeOfPackedData : xMsgHeader.GetDataSize();
        }
        DestroyMessage(pxMessage);
        return;
    }















    Asura_Message_Node *node = new Asura_Message_Node;
    if (g_pxMessageQueueLast != NULL) {







        ASURA_ASSERT(g_pxMessageQueue, "last should be 0 iff head is 0");
        g_pxMessageQueueLast->Next = node;
    } else {


        ASURA_ASSERT(!g_pxMessageQueue, "last should be 0 iff head is 0");
        g_pxMessageQueue = node;
    }
    g_pxMessageQueueLast = node;
    node->Next = NULL;
    node->Message = pxMessage;
}





// match: 0x01075AF0
void Asura_Network::AddMessageToQueue(const Asura_MessageHeader *pxMsgHeader, const void *pData, bool bWasSendGuaranteed)
{
    if (GetMsgLogLevel() && s_bLogMessagesReceived) {
        bool bIndent = false;
        bool bReceived = true;
        int iMachine = -1;
        LogMsgInfo(*pxMsgHeader, pData, bIndent, bReceived, iMachine);
    }
    Platform_LockMessageQueue();
    Asura_Message *m = CreateMessage(pxMsgHeader->m_usMsgID, pxMsgHeader->GetDataSize(), pxMsgHeader->m_usEntityClassification, NULL);
    if (m != NULL) {
        if (bWasSendGuaranteed) {
            m->UseGuaranteedDelivery();
        }
        m->From = pxMsgHeader->m_uFromGuid;
        m->To = pxMsgHeader->m_uToGuid;
        m->SentTime = pxMsgHeader->m_fSentTime;
        if (pxMsgHeader->GetDataSize()) {
            Asura_Mem::Copy(m->GetData(), pData, pxMsgHeader->GetDataSize());
        }
        AddMessageToQueue(m);
    }
    Platform_UnlockMessageQueue();
}



















// match: 0x01075C50
unsigned int Asura_Network::GetClientID()
{
    ASURA_ASSERT(IsClient(), "no client");
    ASURA_ASSERT(!IsWaitingForClientGuid(), "client guid not yet received");
    ASURA_ASSERT(s_uInitialClientGuid != ASURA_GUID_UNREGISTERED, "invalid client guid");
    return s_uInitialClientGuid;
}





// match: 0x01075DC0
unsigned int Asura_Network::GetLastClientID()
{
    if (IsDedicatedServer()) {
        return ASURA_GUID_UNREGISTERED;
    }


    ASURA_ASSERT(!IsNetworkInitialised(), "Use GetClientID to retrive ClientID while network is still active");
    ASURA_ASSERT(s_uInitialClientGuid != ASURA_GUID_UNREGISTERED, "invalid client guid");
    return s_uInitialClientGuid;
}

// match: 0x01075F30
unsigned int Asura_Network::GetNewClientGuid(unsigned int uMachineNumber)
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    ASURA_ASSERT(s_uNumberOfPlayers <= s_uMaxNumberOfPlayers, "too many players! should have been stopped by now!");
    unsigned int uGuid = ASURA_GUID_UNREGISTERED;
    if (uMachineNumber == 0u) {
        if (IsServer()) {






            ASURA_ASSERT(s_uNextGuidForNewClients > s_uNextClientGuid, "GUID clash with server/remote players");
        }
        uGuid = s_uNextClientGuid;
        ++s_uNextClientGuid;
    } else if (IsServer()) {
        if (s_uNextGuidForNewClients > 1031u && s_pxGuidRecycler != NULL) {
            uGuid = s_pxGuidRecycler->Get();
        }
        if (uGuid == ASURA_GUID_UNREGISTERED) {
            uGuid = s_uNextGuidForNewClients;
            ++s_uNextGuidForNewClients;
        }
    }












    ASURA_ASSERT(uGuid != ASURA_GUID_UNREGISTERED, "Can't add players to other machines if we're not a server");
    return uGuid;
}

// match: 0x01076300
int Asura_Network::AddMachineToGame(const unsigned int uMaxNumberOfPlayers)
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    int iHandle;
    s_pxClientMachineHandleList->GetNewHandle(iHandle);
    if (iHandle == -1) {
        return iHandle;
    }
    s_pxClientMachineStatus[iHandle].Reset();
    s_pxClientMachineStatus[iHandle].Initialise(uMaxNumberOfPlayers);
    ++s_uNumberOfMachines;
    return iHandle;
}







// match: 0x01076540
// stop: 0-byte-diff relocation CRC on VC9 internal ucIgnore scope number
bool Asura_Network::RemoveMachineFromGame(const int iHandle)
{
    ASURA_ASSERT(Asura_Network::IsNetworkInitialised(), "network not initialised");
    ASURA_ASSERT(IsServer(), "Shouldn't be called on a client machine");
    if (!IsServer()) {
        return false;
    }
    for (unsigned int uPlayerToRemove = 0u; uPlayerToRemove < s_pxClientMachineStatus[iHandle].GetNumberOfPlayers(); ++uPlayerToRemove) {
        unsigned int uGuid = s_pxClientMachineStatus[iHandle].GetPlayerGuid(uPlayerToRemove);
        unsigned int uPlayer = 0u;
        for (; uPlayer < s_uNumberOfPlayers; ++uPlayer) {
            if (s_pxPlayerInfo[uPlayer].m_uGuid == uGuid) {
                s_pxPlayerInfo[uPlayer] = s_pxPlayerInfo[s_uNumberOfPlayers - 1];
                break;
            }
        }
        RemoveClientFromInitialisationLists(uGuid);







        ASURA_ASSERT(uPlayer != s_uNumberOfPlayers, "failed to find player to remove");
        --s_uNumberOfPlayers;
    }
    if (s_pxGuidRecycler != NULL) {
        for (unsigned int u = 0u; u < s_pxClientMachineStatus[iHandle].GetNumberOfPlayers(); ++u) {
            s_pxGuidRecycler->Add(s_pxClientMachineStatus[iHandle].GetPlayerGuid(u));
        }
    }
    s_pxClientMachineStatus[iHandle].RemovePlayers();
    s_pxClientMachineStatus[iHandle].Reset();
    s_pxClientMachineHandleList->ReleaseHandle(iHandle);
    --s_uNumberOfMachines;
    return true;
}









// match: 0x01076970
void Asura_Network::AddPlayerToMachine(unsigned int uClientGuid, unsigned int uMachineNumber)
{
    ASURA_ASSERT(IsServer(), "Shouldn't be called on a client machine");
    if (!IsServer())
        return;
    ASURA_ASSERT(uMachineNumber < s_uMaxNumberOfMachines, "Machine number too high");
    if (uMachineNumber >= s_uMaxNumberOfMachines)
        return;
    ASURA_ASSERT(s_uNumberOfPlayers < s_uMaxNumberOfPlayers, "Too many players");
    if (s_uNumberOfPlayers >= s_uMaxNumberOfPlayers)
        return;
    ASURA_ASSERT(IsNetworkInitialised(), "Network not initialised");
    s_pxClientMachineStatus[uMachineNumber].AddPlayer(uClientGuid);
    if (uClientGuid != ASURA_GUID_UNREGISTERED) {
        s_pxPlayerInfo[s_uNumberOfPlayers].m_uGuid = uClientGuid;
        ++s_uNumberOfPlayers;
    }
}




// match: 0x01076BD0
unsigned int Asura_Network::GetPlayerGuid(unsigned int uPlayerIndex)
{
    ASURA_ASSERT(IsServer(), "Shouldn't be called on a client machine");
    if (IsServer() && s_pxPlayerInfo != NULL && uPlayerIndex < GetNumberOfPlayers()) {
        return s_pxPlayerInfo[uPlayerIndex].m_uGuid;
    }
    return ASURA_GUID_UNREGISTERED;
}


// match: 0x01076CC0
float Asura_Network::GetLatency()
{
    if (!IsNetworkInitialised()) {
        return 0.0f;
    }
    return Platform_GetLatency();
}


// match: 0x01076D20
unsigned int Asura_Network::GetLatencyForPlayer(unsigned int uPlayerGuid)
{
    if (!IsNetworkInitialised() || !IsExternalNetworkActive() || !IsServer()) {
        return 0u;
    }
    return Platform_GetLatencyForPlayer(uPlayerGuid);
}


// match: 0x01076DA0
void Asura_Network::GetNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive)
{
    if (!IsNetworkInitialised()) {
        uSend = 0u;
        uReceive = 0u;
        return;
    }
    Platform_GetNetworkBandwidthUsage(uSend, uReceive);
}



// match: 0x01076E20
void Asura_Network::GetPeakNetworkBandwidthUsage(unsigned int &uSend, unsigned int &uReceive)
{
    if (!IsNetworkInitialised()) {
        uSend = 0u;
        uReceive = 0u;
        return;
    }
    Platform_GetPeakNetworkBandwidthUsage(uSend, uReceive);
}



// match: 0x01076EA0
bool Asura_Network::IsPlayerConnected(unsigned int uPlayerGUID, bool bIncludeBots)
{
    return GetMachineForPlayer(uPlayerGUID, bIncludeBots) != -1;
}
// match: 0x01076F00
int Asura_Network::GetMachineForPlayer(unsigned int uPlayerGUID, bool bIncludeBots)
{
    int iMachineHandle = -1;
    if (IsNetworkInitialised() && IsServer()) {
        Asura_Tracking_Handle_List_Iterator xIt = s_pxClientMachineHandleList->GetIterator();
        xIt.Begin();
        for (; !xIt.End(); xIt.Next()) {
            const int iHandle = xIt.GetCurrentHandle();
            if (s_pxClientMachineStatus[iHandle].DoesMachineHavePlayer(uPlayerGUID)) {
                iMachineHandle = iHandle;
                break;
            }
        }
        if (iMachineHandle == -1 && bIncludeBots && Project_IsBotConnected(uPlayerGUID)) {
            iMachineHandle = 0;
        }
        if (IsDedicatedServer() && uPlayerGUID == GetClientID()) {
            iMachineHandle = 0;
        }
    }
    return iMachineHandle;
}












// match: 0x01077080
void Asura_Network::AddToClientUpdatePackage(Asura_Message *pxMsg)
{
    if (pxMsg->IsUsingGuaranteedDelivery() || !Asura_NetMsg_System::AddAsuraMessage(pxMsg)) {
        BufferMessageToAllRemoteClients(pxMsg);
    }
}









// match: 0x01077100
void Asura_Network::FlushBufferedMessages()
{
    if (s_bExternalNetworkActive) {


        ASURA_ASSERT(s_pxMsgBuffManager, "no network buffer manager");
        s_pxMsgBuffManager->FlushAll();
    }
}




// match: 0x010771C0
void Asura_Network::SetServerName(const wchar_t *wszServerName)
{
    Asura_PrintfToBfr(s_awcHostName, L"%s", 16u, true, wszServerName);
    Platform_SetServerName(s_awcHostName);
}



// match: 0x01077230
unsigned int Asura_Network::GetPlayerGUID(const wchar_t *wszPlayerName, bool bIncludeBots)
{
    return IsNetworkInitialised() ? Project_GetPlayerGUID(wszPlayerName, bIncludeBots) : ASURA_GUID_UNREGISTERED;
}
// match: 0x010772B0
const wchar_t *Asura_Network::GetPlayerName(unsigned int uPlayerGUID)
{
    return IsNetworkInitialised() ? Project_GetPlayerName(uPlayerGUID) : NULL;
}

// match: 0x01077330
bool Asura_Network::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"Network.Stats.ShowSummmaryInConsole", ConsoleCmd_NetStats);
    Asura_CommandConsole::AddCmd(L"Network.Stats.SetMsgLogLevel", ConsoleCmd_SetMsgLogLevel);
    Asura_CommandConsole::AddVar(L"Network.Stats.SetMsgLogSent", &s_bLogMessagesSent);
    Asura_CommandConsole::AddVar(L"Network.Stats.SetMsgLogReceived", &s_bLogMessagesReceived);
    return true;
}






// match: 0x010773D0
bool Asura_Network::ConsoleCmd_ListPlayers(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Displays a list of connected players and their IDs.");
    } else {
        bool bAny = false;
        if (IsDedicatedServer()) {
            Asura_Tracking_Handle_List_Iterator xIt = s_pxClientMachineHandleList->GetIterator();
            xIt.Begin();
            for (; !xIt.End(); xIt.Next()) {
                const Asura_Network_ClientMachineStatus &xMachineStatus = s_pxClientMachineStatus[xIt.GetCurrentHandle()];
                for (unsigned int uPlayer = 0u; uPlayer < xMachineStatus.GetNumberOfPlayers(); ++uPlayer) {
                    const unsigned int uGUID = xMachineStatus.GetPlayerGuid(uPlayer);
                    Asura_CommandConsole::Printf(L"  %6u %s", uGUID, GetPlayerName(uGUID));
                    bAny = true;
                }
            }
            bAny |= Project_ListBotsInConsole();
        } else {
            bAny |= Project_ListClientPlayersInConsole();
        }
        if (!bAny) {
            Asura_CommandConsole::Printf(L"No players connected.");
        }
    }
    return true;
}











// match: 0x01077590
bool Asura_Network::ConsoleCmd_RemovePlayer(const wchar_t *wszPlayerNameOrGUID, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {
        Asura_CommandConsole::Printf(L"Removes the specified player from the game. You may use either the");
        Asura_CommandConsole::Printf(L"player's name or their ID. IDs are listed by the ListPlayers command.");
        Asura_CommandConsole::Printf(L"IDs are checked before names. Prefix the ID with a # symbol to skip");
        Asura_CommandConsole::Printf(L"checking names.");
        return true;
    } else {
        if (IsServer()) {
            unsigned int uKickGUID = Console_GetGUIDFromInput(wszPlayerNameOrGUID);
            if (uKickGUID != ASURA_GUID_UNREGISTERED) {
                if (GetMachineForPlayer(uKickGUID, false) == 0) {
                    Asura_CommandConsole::Printf(L"Can't kick players playing on server machine.");
                } else {
                    Asura_CommandConsole::Printf(L"Removing %s (#%u)...", GetPlayerName(uKickGUID), uKickGUID);
                    return RemovePlayer(uKickGUID, ASURA_NDR_SERVERKICK);
                }
            }
        } else {
            Asura_CommandConsole::Printf(L"Only the host can remove players.");
        }
        return false;
    }
}











// match: 0x010776E0
bool Asura_Network::ConsoleCmd_NetStats(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Writes a summary of current network statistics to the console");
    } else {
        float fLatency = GetLatency();
        float fLoss = GetPacketLossPercent();
        unsigned int uRecv;
        unsigned int uSend;
        unsigned int uRecvPeak;
        unsigned int uSendPeak;
        GetNetworkBandwidthUsage(uSend, uRecv);
        GetPeakNetworkBandwidthUsage(uSendPeak, uRecvPeak);
        Asura_CommandConsole::Printf(L"-----------------------------------------------");
        Asura_CommandConsole::Printf(L"- NETSTATS                                    -");
        Asura_CommandConsole::Printf(L"-----------------------------------------------");
        Asura_CommandConsole::Printf(L"- Players       : %u", GetNumberOfPlayers());
        Asura_CommandConsole::Printf(L"- Latency       : %d ms.", static_cast<int>(fLatency * 1000.0f));
        Asura_CommandConsole::Printf(L"- Loss          : %.1f %%.", Asura_Maths::FtoD(fLoss));
        Asura_CommandConsole::Printf(L"- Sending       : %d (max %d) bytes/sec.", uSend, uSendPeak);
        Asura_CommandConsole::Printf(L"- Receiving     : %d (max %d) bytes/sec.", uRecv, uRecvPeak);
        Asura_CommandConsole::Printf(L"-");
    }
    return true;
}




// match: 0x01077980
bool Asura_Network::ConsoleCmd_SetMsgLogLevel(unsigned int uLevel, bool bInterrogate, bool bHelp)
{
    if (bInterrogate) {
        Asura_CommandConsole::Printf("Current message log level is %d", GetMsgLogLevel());
        Asura_CommandConsole::PrintRaw(L"Valid message log levels are:\n");
        Asura_CommandConsole::PrintRaw(L"  0: MSG_LOG_LEVEL_NONE\n");
        Asura_CommandConsole::PrintRaw(L"  1: MSG_LOG_LEVEL_HEADER_ONLY\n");
        Asura_CommandConsole::PrintRaw(L"  2: MSG_LOG_LEVEL_EXPAND_PACKED_MESSAGES\n");
        Asura_CommandConsole::PrintRaw(L"  3: MSG_LOG_LEVEL_EXPAND_NETMSG_CONTENTS\n");
    } else if (bHelp) {
        Asura_CommandConsole::Printf("Sets the level of logging for (game) messages sent externally via Asura_Network");
        ConsoleCmd_SetMsgLogLevel(0u, true, false);
    } else if (uLevel < MSG_LOG_LEVEL_NUM_LEVELS) {
        SetMsgLogLevel(static_cast<MSG_LOG_LEVEL>(uLevel), GetMsgLogSent(), GetMsgLogReceived());
        return true;
    }
    return false;
}






// match: 0x01077AA0
unsigned int Asura_Network::Console_GetGUIDFromInput(const wchar_t *wszInput)
{
    bool bForceGUID = (*wszInput == L'#');
    unsigned int uGUIDFromGUID = ASURA_GUID_UNREGISTERED;
    unsigned int uGUIDFromName = ASURA_GUID_UNREGISTERED;
    unsigned int uFinalGUID = ASURA_GUID_UNREGISTERED;
    int iValue;
    if (Asura_StringUtil::GetIntValue(bForceGUID ? (wszInput + 1) : wszInput, &iValue, false) && iValue >= 0) {
        if (GetPlayerName(iValue) != NULL) {
            uGUIDFromGUID = iValue;
        }
    }
    if (!bForceGUID) {
        uGUIDFromName = GetPlayerGUID(wszInput, true);
    }
    if (uGUIDFromGUID == ASURA_GUID_UNREGISTERED && uGUIDFromName == ASURA_GUID_UNREGISTERED) {
        Asura_CommandConsole::Printf(L"Invalid player name/ID.");
    } else if (uGUIDFromGUID != ASURA_GUID_UNREGISTERED && uGUIDFromName != ASURA_GUID_UNREGISTERED && uGUIDFromGUID != uGUIDFromName) {
        Asura_CommandConsole::Printf(L"There's both a name and an ID for '%s'. Use either ", wszInput);
        Asura_CommandConsole::Printf(L"'RemovePlayer #%i' or 'RemovePlayer #%i' to resolve.", uGUIDFromGUID, uGUIDFromName);
    } else {
        uFinalGUID = (uGUIDFromGUID == ASURA_GUID_UNREGISTERED) ? uGUIDFromName : uGUIDFromGUID;
    }
    return uFinalGUID;
}


























// match: 0x01077C90
bool Asura_Network::RemovePlayer(unsigned int uGUID, ASURA_NETWORK_DISCONNECT_REASON eReason)
{
    ASURA_ASSERT(IsServer(), "can only remove players from the server");
    if (GetMachineForPlayer(uGUID, false) == 0) {



        ASURA_ASSERT(false, "can't kick human from server with this call");
        return false;
    }
    if (IsPlayerConnected(uGUID, false)) {
        Asura_Message *pxMsg = CreateMessage(159, 8u, 0, NULL);
        if (pxMsg != NULL) {
            Asura_MsgData_PlayerDisconnected *pxData = static_cast<Asura_MsgData_PlayerDisconnected *>(pxMsg->GetData());
            if (pxData != NULL) {
                pxData->PlayerGuid = uGUID;
                pxData->m_eReason = eReason;
            }
            pxMsg->To = 11u;
            pxMsg->From = uGUID;
            pxMsg->UseGuaranteedDelivery();
            Send(pxMsg, false, true);
            pxMsg->To = 0u;
            pxMsg->From = 0u;
            Send(pxMsg, true, true);
        }
        int iMachine = GetMachineForPlayer(uGUID, false);











        ASURA_ASSERT(iMachine != ASURA_INVALID_HANDLE, "invalid handle for connected player's machine");
        if (iMachine != ASURA_INVALID_HANDLE) {
            Platform_RemoveMachineFromGame(iMachine, 5.0f);
        }
        RemoveClientFromInitialisationLists(uGUID);
        return true;
    } else if (IsPlayerConnected(uGUID, true)) {
        return Project_RemoveBot(uGUID);
    }
    return false;
}







// match: 0x01077F60
const char *Asura_Network::GetStringFromNDR(ASURA_NETWORK_DISCONNECT_REASON eReason)
{
    return GetStringFromNDR_Internal(eReason);
}













// match: 0x01077FB0
void Asura_Network::SetMsgLogLevel(Asura_Network::MSG_LOG_LEVEL eLevel, bool bSent, bool bReceived)
{
    static bool bEverBeenOnSent = false;
    static bool bEverBeenOnReceived = false;

    ASURA_ASSERT(MSG_LOG_LEVEL_NUM_LEVELS != eLevel, "");
    s_eMsgLogLevel = eLevel;
    s_bLogMessagesSent = bSent;
    s_bLogMessagesReceived = bReceived;
    if (!bEverBeenOnSent && s_eMsgLogLevel != MSG_LOG_LEVEL_NONE && bSent) {
        __Asura_Logfile_Retail_Clear(NETWORK_MSG_LOGFILE_SENT);
        bEverBeenOnSent = true;
    }
    if (!bEverBeenOnReceived && s_eMsgLogLevel != MSG_LOG_LEVEL_NONE && bReceived) {
        __Asura_Logfile_Retail_Clear(NETWORK_MSG_LOGFILE_RECEIVED);
        bEverBeenOnReceived = true;
    }
}



// match: 0x010780F0
void Asura_Network::GetMsgIDDesc(unsigned int uMsgID, const char **pszDesc)
{
    static char acBuffer[32];
    Asura_PrintfToBfr(acBuffer, "[misc (%d)]", 32u, true, uMsgID);
    *pszDesc = acBuffer;
    switch (uMsgID) {
    case ASURA_MSG_INVALID: *pszDesc = "ASURA_MSG_INVALID"; return;
    case ASURA_MSG_INITIALISE: *pszDesc = "ASURA_MSG_INITIALISE"; return;
    case ASURA_MSG_DESTRUCT: *pszDesc = "ASURA_MSG_DESTRUCT"; return;
    case ASURA_MSG_ACTIVATE: *pszDesc = "ASURA_MSG_ACTIVATE"; return;
    case ASURA_MSG_DEACTIVATE: *pszDesc = "ASURA_MSG_DEACTIVATE"; return;
    case ASURA_MSG_TRIGGER: *pszDesc = "ASURA_MSG_TRIGGER"; return;
    case ASURA_MSG_SPLITTER_ACTIVATEOUTPUT: *pszDesc = "ASURA_MSG_SPLITTER_ACTIVATEOUTPUT"; return;
    case ASURA_MSG_SPLITTER_DEACTIVATEOUTPUT: *pszDesc = "ASURA_MSG_SPLITTER_DEACTIVATEOUTPUT"; return;
    case ASURA_MSG_SPLITTER_TRIGGEROUTPUT: *pszDesc = "ASURA_MSG_SPLITTER_TRIGGEROUTPUT"; return;
    case ASURA_MSG_CHANGE_ANIMATION: *pszDesc = "ASURA_MSG_CHANGE_ANIMATION"; return;
    case ASURA_MSG_GLASS_SMASH: *pszDesc = "ASURA_MSG_GLASS_SMASH"; return;
    case ASURA_MSG_UNTRIGGER: *pszDesc = "ASURA_MSG_UNTRIGGER"; return;
    case ASURA_MSG_LOCK: *pszDesc = "ASURA_MSG_LOCK"; return;
    case ASURA_MSG_UNLOCK: *pszDesc = "ASURA_MSG_UNLOCK"; return;
    case ASURA_MSG_LIFTCALL: *pszDesc = "ASURA_MSG_LIFTCALL"; return;
    case ASURA_MSG_RESET: *pszDesc = "ASURA_MSG_RESET"; return;
    case ASURA_MSG_SWITCHON: *pszDesc = "ASURA_MSG_SWITCHON"; return;
    case ASURA_MSG_SWITCHOFF: *pszDesc = "ASURA_MSG_SWITCHOFF"; return;
    case ASURA_MSG_TEMPLATE_TRIGGERINPUT: *pszDesc = "ASURA_MSG_TEMPLATE_TRIGGERINPUT"; return;
    case ASURA_MSG_TEMPLATE_TRIGGEROUTPUT: *pszDesc = "ASURA_MSG_TEMPLATE_TRIGGEROUTPUT"; return;
    case ASURA_MSG_ACTIVATECUTSCENEWITHTIME: *pszDesc = "ASURA_MSG_ACTIVATECUTSCENEWITHTIME"; return;
    case ASURA_MSG_SET_INPUT_ON: *pszDesc = "ASURA_MSG_SET_INPUT_ON"; return;
    case ASURA_MSG_SET_INPUT_OFF: *pszDesc = "ASURA_MSG_SET_INPUT_OFF"; return;
    case ASURA_MSG_CUTSCENE_ENABLEEVENT: *pszDesc = "ASURA_MSG_CUTSCENE_ENABLEEVENT"; return;
    case ASURA_MSG_CUTSCENE_DISABLEEVENT: *pszDesc = "ASURA_MSG_CUTSCENE_DISABLEEVENT"; return;
    case ASURA_MSG_TIMELINETRIGGER_ENABLEMESSAGE: *pszDesc = "ASURA_MSG_TIMELINETRIGGER_ENABLEMESSAGE"; return;
    case ASURA_MSG_TIMELINETRIGGER_DISABLEMESSAGE: *pszDesc = "ASURA_MSG_TIMELINETRIGGER_DISABLEMESSAGE"; return;
    case ASURA_MSG_TEXTUREANIMATION: *pszDesc = "ASURA_MSG_TEXTUREANIMATION"; return;
    case ASURA_MSG_HIDE: *pszDesc = "ASURA_MSG_HIDE"; return;
    case ASURA_MSG_UNHIDE: *pszDesc = "ASURA_MSG_UNHIDE"; return;
    case ASURA_MSG_COLLISIONSON: *pszDesc = "ASURA_MSG_COLLISIONSON"; return;
    case ASURA_MSG_COLLISIONSOFF: *pszDesc = "ASURA_MSG_COLLISIONSOFF"; return;
    case ASURA_MSG_METAMUSIC_ACTIVATEZONE: *pszDesc = "ASURA_MSG_METAMUSIC_ACTIVATEZONE"; return;
    case ASURA_MSG_METAMUSIC_DEACTIVATEZONE: *pszDesc = "ASURA_MSG_METAMUSIC_DEACTIVATEZONE"; return;
    case ASURA_MSG_SET_FSFX: *pszDesc = "ASURA_MSG_SET_FSFX"; return;
    case ASURA_MSG_AUDIO_REVERB: *pszDesc = "ASURA_MSG_AUDIO_REVERB"; return;
    case ASURA_MSG_AUDIO_EVENT: *pszDesc = "ASURA_MSG_AUDIO_EVENT"; return;
    case ASURA_MSG_AUDIO_MIXINGGROUP: *pszDesc = "ASURA_MSG_AUDIO_MIXINGGROUP"; return;
    case ASURA_MSG_AUDIO_AMBIENCE: *pszDesc = "ASURA_MSG_AUDIO_AMBIENCE"; return;
    case ASURA_MSG_SET_DESTRUCTIBLE: *pszDesc = "ASURA_MSG_SET_DESTRUCTIBLE"; return;
    case ASURA_MSG_SET_FSFX_NEW: *pszDesc = "ASURA_MSG_SET_FSFX_NEW"; return;
    case ASURA_MSG_SOUND_MIXER_PRESET: *pszDesc = "ASURA_MSG_SOUND_MIXER_PRESET"; return;
    case ASURA_MSG_AXON_CREATE_GOAL: *pszDesc = "ASURA_MSG_AXON_CREATE_GOAL"; return;
    case ASURA_MSG_AXON_SET_PAUSED: *pszDesc = "ASURA_MSG_AXON_SET_PAUSED"; return;
    case ASURA_MSG_SETTIMER: *pszDesc = "ASURA_MSG_SETTIMER"; return;
    case ASURA_MSG_TIMETRIGGER_SETTRIGGERTIME: *pszDesc = "ASURA_MSG_TIMETRIGGER_SETTRIGGERTIME"; return;
    case ASURA_MSG_TIMETRIGGER_ADDTOTRIGGERTIME: *pszDesc = "ASURA_MSG_TIMETRIGGER_ADDTOTRIGGERTIME"; return;
    case ASURA_MSG_TIMELINETRIGGER_SETTRIGGERTIME: *pszDesc = "ASURA_MSG_TIMELINETRIGGER_SETTRIGGERTIME"; return;
    case ASURA_MSG_PAUSETIMER: *pszDesc = "ASURA_MSG_PAUSETIMER"; return;
    case ASURA_MSG_UNPAUSETIMER: *pszDesc = "ASURA_MSG_UNPAUSETIMER"; return;
    case ASURA_MSG_COUNTEDTRIGGER_SETCOUNTER: *pszDesc = "ASURA_MSG_COUNTEDTRIGGER_SETCOUNTER"; return;
    case ASURA_MSG_COUNTEDTRIGGER_ENABLEMESSAGE: *pszDesc = "ASURA_MSG_COUNTEDTRIGGER_ENABLEMESSAGE"; return;
    case ASURA_MSG_COUNTEDTRIGGER_DISABLEMESSAGE: *pszDesc = "ASURA_MSG_COUNTEDTRIGGER_DISABLEMESSAGE"; return;
    case ASURA_MSG_COUNTEDTRIGGER_SETTRIGGERCOUNT: *pszDesc = "ASURA_MSG_COUNTEDTRIGGER_SETTRIGGERCOUNT"; return;
    case ASURA_MSG_PROXY_ACTIVATE: *pszDesc = "ASURA_MSG_PROXY_ACTIVATE"; return;
    case ASURA_MSG_PROXY_DEACTIVATE: *pszDesc = "ASURA_MSG_PROXY_DEACTIVATE"; return;
    case ASURA_MSG_PROXY_ADDTARGET: *pszDesc = "ASURA_MSG_PROXY_ADDTARGET"; return;
    case ASURA_MSG_PROXY_REMOVETARGET: *pszDesc = "ASURA_MSG_PROXY_REMOVETARGET"; return;
    case ASURA_MSG_PROXY_SETTARGET: *pszDesc = "ASURA_MSG_PROXY_SETTARGET"; return;
    case ASURA_MSG_AXON_GAMESCENE_LEAVE_GAMESCENE_AI: *pszDesc = "ASURA_MSG_AXON_GAMESCENE_LEAVE_GAMESCENE_AI"; return;
    case ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE: *pszDesc = "ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE"; return;
    case ASURA_MSG_AXON_GAMESCENE_NEVER_STOP_AT_NODE: *pszDesc = "ASURA_MSG_AXON_GAMESCENE_NEVER_STOP_AT_NODE"; return;
    case ASURA_MSG_AXON_GAMESCENE_LEAVE_NODE_IF_THERE: *pszDesc = "ASURA_MSG_AXON_GAMESCENE_LEAVE_NODE_IF_THERE"; return;
    case ASURA_MSG_AXON_GS2_ANIM_SEQUENCE_DATA: *pszDesc = "ASURA_MSG_AXON_GS2_ANIM_SEQUENCE_DATA"; return;
    case ASURA_MSG_AXON_GAMESCENE_TELEPORT_TO_NODE: *pszDesc = "ASURA_MSG_AXON_GAMESCENE_TELEPORT_TO_NODE"; return;
    case ASURA_MSG_UNUSED_1: *pszDesc = "ASURA_MSG_UNUSED_1"; return;
    case ASURA_MSG_UNUSED_2: *pszDesc = "ASURA_MSG_UNUSED_2"; return;
    case ASURA_MSG_UNUSED_3: *pszDesc = "ASURA_MSG_UNUSED_3"; return;
    case ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE: *pszDesc = "ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE"; return;
    case ASURA_MSG_AXON_GS2_SET_NODE_PARAMS: *pszDesc = "ASURA_MSG_AXON_GS2_SET_NODE_PARAMS"; return;
    case ASURA_MSG_LIFT_START: *pszDesc = "ASURA_MSG_LIFT_START"; return;
    case ASURA_MSG_LIFT_STOP: *pszDesc = "ASURA_MSG_LIFT_STOP"; return;
    case ASURA_MSG_LIFT_REVERSE: *pszDesc = "ASURA_MSG_LIFT_REVERSE"; return;
    case ASURA_MSG_LIFT_SETFLAGS: *pszDesc = "ASURA_MSG_LIFT_SETFLAGS"; return;
    case ASURA_MSG_LIFT_NODE_SETFLAGS: *pszDesc = "ASURA_MSG_LIFT_NODE_SETFLAGS"; return;
    case ASURA_MSG_DIALOGUE_FROMINSTANCE: *pszDesc = "ASURA_MSG_DIALOGUE_FROMINSTANCE"; return;
    case ASURA_MSG_DIALOGUE_PLAYLINE: *pszDesc = "ASURA_MSG_DIALOGUE_PLAYLINE"; return;
    case ASURA_MSG_DIALOGUE_PLAYLINEONENTITY: *pszDesc = "ASURA_MSG_DIALOGUE_PLAYLINEONENTITY"; return;
    case ASURA_MSG_UNUSED_0: *pszDesc = "ASURA_MSG_UNUSED_0"; return;
    case ASURA_MSG_GUIMENU_ACTIVATE: *pszDesc = "ASURA_MSG_GUIMENU_ACTIVATE"; return;
    case ASURA_MSG_AXON_GAMESCENE_LEAVE_NODE: *pszDesc = "ASURA_MSG_AXON_GAMESCENE_LEAVE_NODE"; return;
    case ASURA_MSG_AXON_GAMESCENE_ATTRACT_TO_NODE: *pszDesc = "ASURA_MSG_AXON_GAMESCENE_ATTRACT_TO_NODE"; return;
    case ASURA_MSG_DIALOGUE_CANCELSUBTITLE: *pszDesc = "ASURA_MSG_DIALOGUE_CANCELSUBTITLE"; return;
    case ASURA_MSG_AXON_GAMESCENE_ALWAYS_STOP_AT_NODE: *pszDesc = "ASURA_MSG_AXON_GAMESCENE_ALWAYS_STOP_AT_NODE"; return;
    case ASURA_MSG_LIFT_GOTO_NODE: *pszDesc = "ASURA_MSG_LIFT_GOTO_NODE"; return;
    case ASURA_MSGID_TELEPORT_ENTITY: *pszDesc = "ASURA_MSGID_TELEPORT_ENTITY"; return;
    case ASURA_MSG_CUTSCENE_SETCAMERA: *pszDesc = "ASURA_MSG_CUTSCENE_SETCAMERA"; return;
    case ASURA_MSG_DYNAMICLIGHT_FADE: *pszDesc = "ASURA_MSG_DYNAMICLIGHT_FADE"; return;
    case ASURA_MSG_COUNTEDTRIGGER_ADDCOUNTER: *pszDesc = "ASURA_MSG_COUNTEDTRIGGER_ADDCOUNTER"; return;
    case ASURA_MSG_TIMETRIGGER_ADDTIME: *pszDesc = "ASURA_MSG_TIMETRIGGER_ADDTIME"; return;
    case ASURA_MSG_CHANGE_CONSOLEVAR: *pszDesc = "ASURA_MSG_CHANGE_CONSOLEVAR"; return;
    case ASURA_MSG_AXON_GAMESCENE_ACTOR_ATTRACT_TO_NODE: *pszDesc = "ASURA_MSG_AXON_GAMESCENE_ACTOR_ATTRACT_TO_NODE"; return;
    case ASURA_MSG_SOUND_MIXER_PRESET_QUEUE: *pszDesc = "ASURA_MSG_SOUND_MIXER_PRESET_QUEUE"; return;
    case ASURA_MSG_SOUND_MIXER_PRESET_UNQUEUE: *pszDesc = "ASURA_MSG_SOUND_MIXER_PRESET_UNQUEUE"; return;
    case ASURA_MSG_SOUND_SET_REVERB: *pszDesc = "ASURA_MSG_SOUND_SET_REVERB"; return;
    case ASURA_MSG_AXON_GAMESCENE_SET_ATTRACTOR_FLAGS: *pszDesc = "ASURA_MSG_AXON_GAMESCENE_SET_ATTRACTOR_FLAGS"; return;
    case ASURA_MSG_PLAY_PFX_ON_ENTITY: *pszDesc = "ASURA_MSG_PLAY_PFX_ON_ENTITY"; return;
    case ASURA_MSG_OBJECTIVE_READY: *pszDesc = "ASURA_MSG_OBJECTIVE_READY"; return;
    case ASURA_MSG_OBJECTIVE_COMPLETE: *pszDesc = "ASURA_MSG_OBJECTIVE_COMPLETE"; return;
    case ASURA_MSG_OBJECTIVE_FAIL: *pszDesc = "ASURA_MSG_OBJECTIVE_FAIL"; return;
    case ASURA_MSG_OBJECTIVE_SKIP: *pszDesc = "ASURA_MSG_OBJECTIVE_SKIP"; return;
    case ASURA_MSG_OBJECTIVE_INCREMENT: *pszDesc = "ASURA_MSG_OBJECTIVE_INCREMENT"; return;
    case ASURA_MSG_OBJECTIVE_BEGIN_TIMER: *pszDesc = "ASURA_MSG_OBJECTIVE_BEGIN_TIMER"; return;
    case ASURA_MSG_AXON_GS2_TAKE_LINK: *pszDesc = "ASURA_MSG_AXON_GS2_TAKE_LINK"; return;
    case ASURA_MSG_AXON_GS2_LEAVE_NODE: *pszDesc = "ASURA_MSG_AXON_GS2_LEAVE_NODE"; return;
    case ASURA_MSG_AXON_GS2_EXIT_GAMESCENE: *pszDesc = "ASURA_MSG_AXON_GS2_EXIT_GAMESCENE"; return;
    case ASURA_MSG_AXON_GS2_SET_LINK_WEIGHT: *pszDesc = "ASURA_MSG_AXON_GS2_SET_LINK_WEIGHT"; return;
    case ASURA_MSG_AXON_GS2_ANIM_CHANGE: *pszDesc = "ASURA_MSG_AXON_GS2_ANIM_CHANGE"; return;
    case ASURA_MSG_AXON_GS2_ATTRACTOR_PULSE: *pszDesc = "ASURA_MSG_AXON_GS2_ATTRACTOR_PULSE"; return;
    case ASURA_MSG_AXON_GS2_ATTRACTOR_CANCEL: *pszDesc = "ASURA_MSG_AXON_GS2_ATTRACTOR_CANCEL"; return;
    case ASURA_MSG_AXON_GS2_USE_NODE: *pszDesc = "ASURA_MSG_AXON_GS2_USE_NODE"; return;
    case ASURA_MSG_TRIGGER_REWARD_EVENT: *pszDesc = "ASURA_MSG_TRIGGER_REWARD_EVENT"; return;
    case ASURA_MSG_FREEZE: *pszDesc = "ASURA_MSG_FREEZE"; return;
    case ASURA_MSG_UNFREEZE: *pszDesc = "ASURA_MSG_UNFREEZE"; return;
    case ASURA_MSG_TEMPLATEPROXY_ADDTARGET: *pszDesc = "ASURA_MSG_TEMPLATEPROXY_ADDTARGET"; return;
    case ASURA_MSG_TEMPLATEPROXY_REMOVETARGET: *pszDesc = "ASURA_MSG_TEMPLATEPROXY_REMOVETARGET"; return;
    case ASURA_MSG_TEMPLATEPROXY_SETTARGET: *pszDesc = "ASURA_MSG_TEMPLATEPROXY_SETTARGET"; return;
    case ASURA_MSG_OBJECTIVE_ADJUST_TIMER: *pszDesc = "ASURA_MSG_OBJECTIVE_ADJUST_TIMER"; return;
    case ASURA_MSG_OBJECTIVE_SET_TIMER_SPEED: *pszDesc = "ASURA_MSG_OBJECTIVE_SET_TIMER_SPEED"; return;
    case ASURA_MSG_OBJECTIVE_ADJUST_TIMELIMIT: *pszDesc = "ASURA_MSG_OBJECTIVE_ADJUST_TIMELIMIT"; return;
    case ASURA_MSG_OBJECTIVE_ATTACH_MARKER_TO_ENTITY: *pszDesc = "ASURA_MSG_OBJECTIVE_ATTACH_MARKER_TO_ENTITY"; return;
    case ASURA_MSG_EXPRESSION: *pszDesc = "ASURA_MSG_EXPRESSION"; return;
    case ASURA_MSG_END_OF_STATIC_MESSAGES: *pszDesc = "ASURA_MSG_END_OF_STATIC_MESSAGES"; return;
    case ASURA_MSG_CLIENTUPDATE: *pszDesc = "ASURA_MSG_CLIENTUPDATE"; return;
    case ASURA_MSG_CLIENTCREATE: *pszDesc = "ASURA_MSG_CLIENTCREATE"; return;
    case ASURA_MSG_PACKEDMESSAGES: *pszDesc = "ASURA_MSG_PACKEDMESSAGES"; return;
    case ASURA_MSG_NETMSGUPDATE: *pszDesc = "ASURA_MSG_NETMSGUPDATE"; return;
    case ASURA_MSG_CLIENT_REQUESTCREATEMSG: *pszDesc = "ASURA_MSG_CLIENT_REQUESTCREATEMSG"; return;
    case ASURA_MSG_VALIDCLIENTGUID: *pszDesc = "ASURA_MSG_VALIDCLIENTGUID"; return;
    case ASURA_MSG_PLAYERCONNECTED: *pszDesc = "ASURA_MSG_PLAYERCONNECTED"; return;
    case ASURA_MSG_PLAYERDISCONNECTED: *pszDesc = "ASURA_MSG_PLAYERDISCONNECTED"; return;
    case ASURA_MSG_CUTSCENECONTROLLER_REQ_PROFILE_CUTSCENE: *pszDesc = "ASURA_MSG_CUTSCENECONTROLLER_REQ_PROFILE_CUTSCENE"; return;
    case ASURA_MSG_CUTSCENECONTROLLER_PROFILE_CUTSCENE: *pszDesc = "ASURA_MSG_CUTSCENECONTROLLER_PROFILE_CUTSCENE"; return;
    case ASURA_MSG_CUTSCENECONTROLLER_ACTIVATE: *pszDesc = "ASURA_MSG_CUTSCENECONTROLLER_ACTIVATE"; return;
    case ASURA_MSG_CUTSCENECONTROLLER_CLIENTUPDATE: *pszDesc = "ASURA_MSG_CUTSCENECONTROLLER_CLIENTUPDATE"; return;
    case ASURA_MSG_CUTSCENECONTROLLER_UPDATEEVENTSTATE: *pszDesc = "ASURA_MSG_CUTSCENECONTROLLER_UPDATEEVENTSTATE"; return;
    case ASURA_MSG_HIDEFORCUTSCENE: *pszDesc = "ASURA_MSG_HIDEFORCUTSCENE"; return;
    case ASURA_MSG_GLASS_APPLYDECAL: *pszDesc = "ASURA_MSG_GLASS_APPLYDECAL"; return;
    case ASURA_MSG_GLASS_SMASHWITHPOSITION: *pszDesc = "ASURA_MSG_GLASS_SMASHWITHPOSITION"; return;
    case ASURA_MSG_GLASS_CLIENTUPDATE: *pszDesc = "ASURA_MSG_GLASS_CLIENTUPDATE"; return;
    case ASURA_MSG_EXPLOSION_CREATE: *pszDesc = "ASURA_MSG_EXPLOSION_CREATE"; return;
    case ASURA_MSG_PLAYER_MULTIPLECOMMANDS: *pszDesc = "ASURA_MSG_PLAYER_MULTIPLECOMMANDS"; return;
    case ASURA_MSG_PLAYER_POSITIONVALIDATED: *pszDesc = "ASURA_MSG_PLAYER_POSITIONVALIDATED"; return;
    case ASURA_MSG_PLAYER_POSITIONCORRECTED: *pszDesc = "ASURA_MSG_PLAYER_POSITIONCORRECTED"; return;
    case ASURA_MSG_LOOKATTRIGGER_CLIENTCOUNTCHANGE: *pszDesc = "ASURA_MSG_LOOKATTRIGGER_CLIENTCOUNTCHANGE"; return;
    case ASURA_MSG_VOICEDATA: *pszDesc = "ASURA_MSG_VOICEDATA"; return;
    case ASURA_MSG_NOTIFYFINISHED: *pszDesc = "ASURA_MSG_NOTIFYFINISHED"; return;
    case ASURA_MSG_ENVTEXTUREANIMATION: *pszDesc = "ASURA_MSG_ENVTEXTUREANIMATION"; return;
    case ASURA_MSG_SKIP_CUTSCENES: *pszDesc = "ASURA_MSG_SKIP_CUTSCENES"; return;
    case ASURA_MSG_PLAY_DIALOGUE_EVENT: *pszDesc = "ASURA_MSG_PLAY_DIALOGUE_EVENT"; return;
    case ASURA_MSG_LINK_TO_PARENT: *pszDesc = "ASURA_MSG_LINK_TO_PARENT"; return;
    case ASURA_MSG_LINK_TO_PARENT_WITH_PHYSICS: *pszDesc = "ASURA_MSG_LINK_TO_PARENT_WITH_PHYSICS"; return;
    case ASURA_MSG_LINK_TO_PARENT_BONE_RELATIVE: *pszDesc = "ASURA_MSG_LINK_TO_PARENT_BONE_RELATIVE"; return;
    case ASURA_MSG_LINK_TO_PARENT_STICKY: *pszDesc = "ASURA_MSG_LINK_TO_PARENT_STICKY"; return;
    case ASURA_MSG_UNLINK_FROM_PARENT: *pszDesc = "ASURA_MSG_UNLINK_FROM_PARENT"; return;
    case ASURA_MSGID_TELEPORT: *pszDesc = "ASURA_MSGID_TELEPORT"; return;
    case ASURA_MSGID_BEGIN_PLAYER_TELEPORT: *pszDesc = "ASURA_MSGID_BEGIN_PLAYER_TELEPORT"; return;
    case ASURA_MSG_MOVE_START: *pszDesc = "ASURA_MSG_MOVE_START"; return;
    case ASURA_MSG_MOVE_ABORT: *pszDesc = "ASURA_MSG_MOVE_ABORT"; return;
    case ASURA_MSG_MOVE_FINISHED: *pszDesc = "ASURA_MSG_MOVE_FINISHED"; return;
    case ASURA_MSG_MOVECHAINCOMPLETE: *pszDesc = "ASURA_MSG_MOVECHAINCOMPLETE"; return;
    case ASURA_MSG_ATTRACTOR_FLAGS: *pszDesc = "ASURA_MSG_ATTRACTOR_FLAGS"; return;
    case ASURA_MSG_PLAYSOUNDEVENT: *pszDesc = "ASURA_MSG_PLAYSOUNDEVENT"; return;
    case ASURA_MSG_STREAMINGBACKGROUNDSOUND_FLAGS: *pszDesc = "ASURA_MSG_STREAMINGBACKGROUNDSOUND_FLAGS"; return;
    case ASURA_MSG_RESTORE_HEALTH: *pszDesc = "ASURA_MSG_RESTORE_HEALTH"; return;
    case ASURA_MSG_CONTAINER_CHANGE_STATE: *pszDesc = "ASURA_MSG_CONTAINER_CHANGE_STATE"; return;
    case ASURA_MSG_CONTAINER_CHANGE_STATE_EXTENDED: *pszDesc = "ASURA_MSG_CONTAINER_CHANGE_STATE_EXTENDED"; return;
    case ASURA_MSG_CONTAINER_CHANGE_STATE_MULTIPLE_INPUTS: *pszDesc = "ASURA_MSG_CONTAINER_CHANGE_STATE_MULTIPLE_INPUTS"; return;
    case ASURA_MSG_CONTAINER_CHANGE_HEALTH: *pszDesc = "ASURA_MSG_CONTAINER_CHANGE_HEALTH"; return;
    case ASURA_MSG_CONTAINER_FORCE_INSTANCE_OFF: *pszDesc = "ASURA_MSG_CONTAINER_FORCE_INSTANCE_OFF"; return;
    case ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED1: *pszDesc = "ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED1"; return;
    case ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED: *pszDesc = "ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED"; return;
    case ASURA_MSG_CONTAINER_OVERRIDE_STATE: *pszDesc = "ASURA_MSG_CONTAINER_OVERRIDE_STATE"; return;
    case ASURA_MSG_CONTAINER_ENABLE_EXTERNAL_CONTROL: *pszDesc = "ASURA_MSG_CONTAINER_ENABLE_EXTERNAL_CONTROL"; return;
    case ASURA_MSG_CONTAINER_DISABLE_EXTERNAL_CONTROL: *pszDesc = "ASURA_MSG_CONTAINER_DISABLE_EXTERNAL_CONTROL"; return;
    case ASURA_MSG_APPLY_RADIAL_FORCE_EXTENDED: *pszDesc = "ASURA_MSG_APPLY_RADIAL_FORCE_EXTENDED"; return;
    case ASURA_MSG_DYNAMIC_MUSIC_TRIGGER: *pszDesc = "ASURA_MSG_DYNAMIC_MUSIC_TRIGGER"; return;
    case ASURA_MSG_DIALOGUE_CONTROLLER_TOGGLE_LINE: *pszDesc = "ASURA_MSG_DIALOGUE_CONTROLLER_TOGGLE_LINE"; return;
    case ASURA_MSG_DIALOGUE_CONTROLLER_INTERRUPT: *pszDesc = "ASURA_MSG_DIALOGUE_CONTROLLER_INTERRUPT"; return;
    case ASURA_MSG_DIALOGUE_CONTROLLER_TRIGGER_LINE: *pszDesc = "ASURA_MSG_DIALOGUE_CONTROLLER_TRIGGER_LINE"; return;
    case ASURA_MSG_APPLY_LINEAR_FORCE: *pszDesc = "ASURA_MSG_APPLY_LINEAR_FORCE"; return;
    case ASURA_MSG_APPLY_RADIAL_FORCE: *pszDesc = "ASURA_MSG_APPLY_RADIAL_FORCE"; return;
    case ASURA_MSG_DIALOGUE_PLAYLINE_CONTROLLER: *pszDesc = "ASURA_MSG_DIALOGUE_PLAYLINE_CONTROLLER"; return;
    case ASURA_MSG_DIALOGUE_STOPLINE_CONTROLLER: *pszDesc = "ASURA_MSG_DIALOGUE_STOPLINE_CONTROLLER"; return;
    case ASURA_MSG_FMV_CONTROLLER_PLAY: *pszDesc = "ASURA_MSG_FMV_CONTROLLER_PLAY"; return;
    case ASURA_MSG_FMV_CONTROLLER_STOP: *pszDesc = "ASURA_MSG_FMV_CONTROLLER_STOP"; return;
    case ASURA_MSG_COLLISIONFX_CLIENTUPDATE: *pszDesc = "ASURA_MSG_COLLISIONFX_CLIENTUPDATE"; return;
    case ASURA_MSG_COLLISIONFX_CLIENTCREATEDECAL: *pszDesc = "ASURA_MSG_COLLISIONFX_CLIENTCREATEDECAL"; return;
    case ASURA_MSG_START_SHAKE_EVENT: *pszDesc = "ASURA_MSG_START_SHAKE_EVENT"; return;
    case ASURA_MSG_STOP_SHAKE_EVENT: *pszDesc = "ASURA_MSG_STOP_SHAKE_EVENT"; return;
    case ASURA_MSG_SET_ATTRACTOR_LINKS: *pszDesc = "ASURA_MSG_SET_ATTRACTOR_LINKS"; return;
    case ASURA_MSG_LINK_TO_PARENT_BONE_RELATIVE_EXTENDED: *pszDesc = "ASURA_MSG_LINK_TO_PARENT_BONE_RELATIVE_EXTENDED"; return;
    case ASURA_MSG_SPAWN: *pszDesc = "ASURA_MSG_SPAWN"; return;
    case ASURA_MSG_AXON_SET_BEHAVIOUR_TREE: *pszDesc = "ASURA_MSG_AXON_SET_BEHAVIOUR_TREE"; return;
    case ASURA_MSG_FMV_CONTROLLER_PLAY_COMPLETE: *pszDesc = "ASURA_MSG_FMV_CONTROLLER_PLAY_COMPLETE"; return;
    case ASURA_MSG_ATTACHMENT_CREATE: *pszDesc = "ASURA_MSG_ATTACHMENT_CREATE"; return;
    case ASURA_MSG_ATTACHMENT_DESTROY: *pszDesc = "ASURA_MSG_ATTACHMENT_DESTROY"; return;
    case ASURA_MSG_ATTACHMENT_DETACH: *pszDesc = "ASURA_MSG_ATTACHMENT_DETACH"; return;
    case ASURA_MSG_ATTACHMENT_HIDE: *pszDesc = "ASURA_MSG_ATTACHMENT_HIDE"; return;
    case ASURA_MSG_ATTACHMENT_UNHIDE: *pszDesc = "ASURA_MSG_ATTACHMENT_UNHIDE"; return;
    case ASURA_MSG_ATTACHMENT_CONTAINER_CHANGESTATE: *pszDesc = "ASURA_MSG_ATTACHMENT_CONTAINER_CHANGESTATE"; return;
    case ASURA_MSG_SPAWNER_DESTROY_SPAWNED: *pszDesc = "ASURA_MSG_SPAWNER_DESTROY_SPAWNED"; return;
    case ASURA_MSG_SPAWNER_SET_MAX_IN_PLAY: *pszDesc = "ASURA_MSG_SPAWNER_SET_MAX_IN_PLAY"; return;
    case ASURA_MSG_SPAWNER_SET_MAX_TO_SPAWN: *pszDesc = "ASURA_MSG_SPAWNER_SET_MAX_TO_SPAWN"; return;
    case ASURA_MSG_SPAWNER_RESET_SPAWN_COUNTER: *pszDesc = "ASURA_MSG_SPAWNER_RESET_SPAWN_COUNTER"; return;
    case ASURA_MSG_TRIGGER_EVENT: *pszDesc = "ASURA_MSG_TRIGGER_EVENT"; return;
    case ASURA_MSG_DIALOGUE_GRAPH_PLAY_LINE: *pszDesc = "ASURA_MSG_DIALOGUE_GRAPH_PLAY_LINE"; return;
    case ASURA_MSG_DIALOGUE_GRAPH_STOP_LINE: *pszDesc = "ASURA_MSG_DIALOGUE_GRAPH_STOP_LINE"; return;
    case ASURA_MSG_FLOWGRAPH_PAUSE: *pszDesc = "ASURA_MSG_FLOWGRAPH_PAUSE"; return;
    case ASURA_MSG_TIMELINETRIGGER_ADDTIME: *pszDesc = "ASURA_MSG_TIMELINETRIGGER_ADDTIME"; return;
    case ASURA_MSG_TIMELINETRIGGER_ADDTOTRIGGERTIME: *pszDesc = "ASURA_MSG_TIMELINETRIGGER_ADDTOTRIGGERTIME"; return;
    case ASURA_MSG_DYNAMIC_MUSIC_AUTOMATION: *pszDesc = "ASURA_MSG_DYNAMIC_MUSIC_AUTOMATION"; return;
    case ASURA_MSG_PLAY_FULLSCREEN_FMV: *pszDesc = "ASURA_MSG_PLAY_FULLSCREEN_FMV"; return;
    case ASURA_MSG_ATTACH_BONERELATIVE_PFX: *pszDesc = "ASURA_MSG_ATTACH_BONERELATIVE_PFX"; return;
    case ASURA_MSG_TRIGGER_ACTION: *pszDesc = "ASURA_MSG_TRIGGER_ACTION"; return;
    default: break;
    }
    Project_GetMsgIDDesc(uMsgID, pszDesc);
}


























// match: 0x01079460
// stop: 0-byte-diff relocation CRC on VC9 internal switch $LN label
void Asura_Network::GetGuidDesc(unsigned int uGuid, const char **pszDesc)
{
    switch (uGuid) {
    case 0: *pszDesc = "ASURA_GUID_SERVER"; return;
    case 1: *pszDesc = "ASURA_GUID_CLIENT"; return;
    case 5: *pszDesc = "ASURA_GUID_ALL_PLAYERS"; return;
    case 6: *pszDesc = "ASURA_GUID_OTHER_PLAYERS"; return;
    case 2: *pszDesc = "ASURA_GUID_MY_CLIENT_ENTITIES"; return;
    case 8: *pszDesc = "ASURA_GUID_ALL_CLIENTMACHINES"; return;
    case 9: *pszDesc = "ASURA_GUID_ALL_OTHER_CLIENTMACHINES"; return;
    case 10: *pszDesc = "ASURA_GUID_OTHER_PLAYERS_CLIENTMACHINES"; return;
    case 11: *pszDesc = "ASURA_GUID_PLAYERS_CLIENTMACHINE"; return;
    case 3: *pszDesc = "ASURA_GUID_PLAYER"; return;
    case 4: *pszDesc = "ASURA_GUID_PLAYER_ONTHISMACHINE"; return;
    default: break;
    }
}






// match: 0x01079590
void Asura_Network::GetEntityClassificationDesc(unsigned short usEntityClassification, const char **pszDesc)
{
    switch (usEntityClassification) {
    case AsuraEntityClass_NotSet: *pszDesc = "AsuraEntityClass_NotSet"; break;
    case AsuraEntityClass_TimeTrigger: *pszDesc = "AsuraEntityClass_TimeTrigger"; break;
    case AsuraEntityClass_PhysicalObject: *pszDesc = "AsuraEntityClass_PhysicalObject"; break;
    case AsuraEntityClass_CutsceneController: *pszDesc = "AsuraEntityClass_CutsceneController"; break;
    case AsuraEntityClass_ServerCutscene: *pszDesc = "AsuraEntityClass_ServerCutscene"; break;
    case AsuraEntityClass_ServerCutsceneActorHierarchy: *pszDesc = "AsuraEntityClass_ServerCutsceneActorHierarchy"; break;
    case AsuraEntityClass_FlowGraphBlock: *pszDesc = "AsuraEntityClass_FlowGraphBlock"; break;
    case AsuraEntityClass_PhysicsObject: *pszDesc = "AsuraEntityClass_PhysicsObject"; break;
    case AsuraEntityClass_ActorController: *pszDesc = "AsuraEntityClass_ActorController"; break;
    case AsuraEntityClass_ObjectiveMarker: *pszDesc = "AsuraEntityClass_ObjectiveMarker"; break;
    case AsuraEntityClass_ParticleGenerator: *pszDesc = "AsuraEntityClass_ParticleGenerator"; break;
    case AsuraEntityClass_SplitterBlock: *pszDesc = "AsuraEntityClass_SplitterBlock"; break;
    case AsuraEntityClass_ServerCutsceneActorCamera: *pszDesc = "AsuraEntityClass_ServerCutsceneActorCamera"; break;
    case AsuraEntityClass_CountedTrigger: *pszDesc = "AsuraEntityClass_CountedTrigger"; break;
    case AsuraEntityClass_SoundController: *pszDesc = "AsuraEntityClass_SoundController"; break;
    case AsuraEntityClass_AnimPreviewObject: *pszDesc = "AsuraEntityClass_AnimPreviewObject"; break;
    case AsuraEntityClass_PointWind_UNUSED: *pszDesc = "AsuraEntityClass_PointWind_UNUSED"; break;
    case AsuraEntityClass_AdvancedLight_UNUSED: *pszDesc = "AsuraEntityClass_AdvancedLight_UNUSED"; break;
    case AsuraEntityClass_ServerCutsceneActorShape: *pszDesc = "AsuraEntityClass_ServerCutsceneActorShape"; break;
    case AsuraEntityClass_Door_UNUSED: *pszDesc = "AsuraEntityClass_Door_UNUSED"; break;
    case AsuraEntityClass_AdvancedVolumeTrigger_UNUSED: *pszDesc = "AsuraEntityClass_AdvancedVolumeTrigger_UNUSED"; break;
    case AsuraEntityClass_Lift: *pszDesc = "AsuraEntityClass_Lift"; break;
    case AsuraEntityClass_DamageVolume: *pszDesc = "AsuraEntityClass_DamageVolume"; break;
    case AsuraEntityClass_SwitchObject_UNUSED: *pszDesc = "AsuraEntityClass_SwitchObject_UNUSED"; break;
    case AsuraEntityClass_MusicTrigger: *pszDesc = "AsuraEntityClass_MusicTrigger"; break;
    case AsuraEntityClass_ExtendedParticleGenerator: *pszDesc = "AsuraEntityClass_ExtendedParticleGenerator"; break;
    case AsuraEntityClass_Explosion: *pszDesc = "AsuraEntityClass_Explosion"; break;
    case AsuraEntityClass_DirectionalWindVolume_UNUSED: *pszDesc = "AsuraEntityClass_DirectionalWindVolume_UNUSED"; break;
    case AsuraEntityClass_FMVTrigger: *pszDesc = "AsuraEntityClass_FMVTrigger"; break;
    case AsuraEntityClass_DebugObject_UNUSED: *pszDesc = "AsuraEntityClass_DebugObject_UNUSED"; break;
    case AsuraEntityClass_MessageSniffer_UNUSED: *pszDesc = "AsuraEntityClass_MessageSniffer_UNUSED"; break;
    case AsuraEntityClass_MetaMusicTrigger_UNUSED: *pszDesc = "AsuraEntityClass_MetaMusicTrigger_UNUSED"; break;
    case AsuraEntityClass_MultiDamageVolume: *pszDesc = "AsuraEntityClass_MultiDamageVolume"; break;
    case AsuraEntityClass_PFX_Effect: *pszDesc = "AsuraEntityClass_PFX_Effect"; break;
    case AsuraEntityClass_Template: *pszDesc = "AsuraEntityClass_Template"; break;
    case AsuraEntityClass_LookAtTrigger: *pszDesc = "AsuraEntityClass_LookAtTrigger"; break;
    case AsuraEntityClass_ClockTrigger: *pszDesc = "AsuraEntityClass_ClockTrigger"; break;
    case AsuraEntityClass_Ragdoll: *pszDesc = "AsuraEntityClass_Ragdoll"; break;
    case AsuraEntityClass_LogicTrigger: *pszDesc = "AsuraEntityClass_LogicTrigger"; break;
    case AsuraEntityClass_Tannoy_UNUSED: *pszDesc = "AsuraEntityClass_Tannoy_UNUSED"; break;
    case AsuraEntityClass_ClientVolumeTrigger_UNUSED: *pszDesc = "AsuraEntityClass_ClientVolumeTrigger_UNUSED"; break;
    case AsuraEntityClass_StartPoint: *pszDesc = "AsuraEntityClass_StartPoint"; break;
    case AsuraEntityClass_TimelineTrigger: *pszDesc = "AsuraEntityClass_TimelineTrigger"; break;
    case AsuraEntityClass_EnvTextureAnimControl: *pszDesc = "AsuraEntityClass_EnvTextureAnimControl"; break;
    case AsuraEntityClass_CountedVolumeTrigger_UNUSED: *pszDesc = "AsuraEntityClass_CountedVolumeTrigger_UNUSED"; break;
    case AsuraEntityClass_Deformatron_UNUSED: *pszDesc = "AsuraEntityClass_Deformatron_UNUSED"; break;
    case AsuraEntityClass_FSFX_Effect_UNUSED: *pszDesc = "AsuraEntityClass_FSFX_Effect_UNUSED"; break;
    case AsuraEntityClass_DebugMessageTrigger_UNUSED: *pszDesc = "AsuraEntityClass_DebugMessageTrigger_UNUSED"; break;
    case AsuraEntityClass_AudioLocator: *pszDesc = "AsuraEntityClass_AudioLocator"; break;
    case AsuraEntityClass_Fragment: *pszDesc = "AsuraEntityClass_Fragment"; break;
    case AsuraEntityClass_Ephemeron: *pszDesc = "AsuraEntityClass_Ephemeron"; break;
    case AsuraEntityClass_CameraVolume: *pszDesc = "AsuraEntityClass_CameraVolume"; break;
    case AsuraEntityClass_ProxyTrigger: *pszDesc = "AsuraEntityClass_ProxyTrigger"; break;
    case AsuraEntityClass_Node: *pszDesc = "AsuraEntityClass_Node"; break;
    case AsuraEntityClass_OrientedNode: *pszDesc = "AsuraEntityClass_OrientedNode"; break;
    case AsuraEntityClass_GamesceneNode: *pszDesc = "AsuraEntityClass_GamesceneNode"; break;
    case AsuraEntityClass_CoverpointNode: *pszDesc = "AsuraEntityClass_CoverpointNode"; break;
    case AsuraEntityClass_GuardZone: *pszDesc = "AsuraEntityClass_GuardZone"; break;
    case AsuraEntityClass_AttractorNode: *pszDesc = "AsuraEntityClass_AttractorNode"; break;
    case AsuraEntityClass_Spline: *pszDesc = "AsuraEntityClass_Spline"; break;
    case AsuraEntityClass_GamesceneSpline: *pszDesc = "AsuraEntityClass_GamesceneSpline"; break;
    case AsuraEntityClass_GamesceneBase: *pszDesc = "AsuraEntityClass_GamesceneBase"; break;
    case AsuraEntityClass_DialogueTrigger: *pszDesc = "AsuraEntityClass_DialogueTrigger"; break;
    case AsuraEntityClass_LiftNode: *pszDesc = "AsuraEntityClass_LiftNode"; break;
    case AsuraEntityClass_LiftSpline: *pszDesc = "AsuraEntityClass_LiftSpline"; break;
    case AsuraEntityClass_Affector: *pszDesc = "AsuraEntityClass_Affector"; break;
    case AsuraEntityClass_Affector_Wind: *pszDesc = "AsuraEntityClass_Affector_Wind"; break;
    case AsuraEntityClass_Projector_UNUSED: *pszDesc = "AsuraEntityClass_Projector_UNUSED"; break;
    case AsuraEntityClass_Teleporter: *pszDesc = "AsuraEntityClass_Teleporter"; break;
    case AsuraEntityClass_TeleportDestination: *pszDesc = "AsuraEntityClass_TeleportDestination"; break;
    case AsuraEntityClass_DebugWaypointTrigger: *pszDesc = "AsuraEntityClass_DebugWaypointTrigger"; break;
    case AsuraEntityClass_DynamicLight: *pszDesc = "AsuraEntityClass_DynamicLight"; break;
    case AsuraEntityClass_ForceField_Conveyor: *pszDesc = "AsuraEntityClass_ForceField_Conveyor"; break;
    case AsuraEntityClass_AttractorController: *pszDesc = "AsuraEntityClass_AttractorController"; break;
    case AsuraEntityClass_ConsoleVar: *pszDesc = "AsuraEntityClass_ConsoleVar"; break;
    case AsuraEntityClass_LightShaft: *pszDesc = "AsuraEntityClass_LightShaft"; break;
    case AsuraEntityClass_StreamingBackgroundSoundController: *pszDesc = "AsuraEntityClass_StreamingBackgroundSoundController"; break;
    case AsuraEntityClass_WaypointBlockerVolume: *pszDesc = "AsuraEntityClass_WaypointBlockerVolume"; break;
    case AsuraEntityClass_VolumeTrigger: *pszDesc = "AsuraEntityClass_VolumeTrigger"; break;
    case AsuraEntityClass_Objective: *pszDesc = "AsuraEntityClass_Objective"; break;
    case AsuraEntityClass_GS2Node: *pszDesc = "AsuraEntityClass_GS2Node"; break;
    case AsuraEntityClass_GS2Spline: *pszDesc = "AsuraEntityClass_GS2Spline"; break;
    case AsuraEntityClass_GS2Attractor: *pszDesc = "AsuraEntityClass_GS2Attractor"; break;
    case AsuraEntityClass_Container: *pszDesc = "AsuraEntityClass_Container"; break;
    case AsuraEntityClass_DynamicMusicTrigger: *pszDesc = "AsuraEntityClass_DynamicMusicTrigger"; break;
    case AsuraEntityClass_DialogueController: *pszDesc = "AsuraEntityClass_DialogueController"; break;
    case AsuraEntityClass_EffectVolume: *pszDesc = "AsuraEntityClass_EffectVolume"; break;
    case AsuraEntityClass_FMVController: *pszDesc = "AsuraEntityClass_FMVController"; break;
    case AsuraEntityClass_FMVSpeaker: *pszDesc = "AsuraEntityClass_FMVSpeaker"; break;
    case AsuraEntityClass_LocalPlayer: *pszDesc = "AsuraEntityClass_LocalPlayer"; break;
    case AsuraEntityClass_PickupObject: *pszDesc = "AsuraEntityClass_PickupObject"; break;
    case AsuraEntityClass_DialogueGraph: *pszDesc = "AsuraEntityClass_DialogueGraph"; break;
    case AsuraEntityClass_Physics_OneBodyConstraint: *pszDesc = "AsuraEntityClass_Physics_OneBodyConstraint"; break;
    case AsuraEntityClass_Physics_TwoBodyConstraint: *pszDesc = "AsuraEntityClass_Physics_TwoBodyConstraint"; break;
    default:
        Project_GetEntityClassificationDesc(usEntityClassification, pszDesc);
        break;
    }
    Asura_EntityClass_Registry::GetEntityClassificationDescription(usEntityClassification, pszDesc);
}










// match: 0x01079E50
// stop: 0-byte-diff relocation CRC on VC9 internal ucIgnore/$LN label
void Asura_Network::LogMsgInfo(const Asura_MessageHeader &xMsgHeader, const void *pData, bool bIndent, bool bReceived, int iMachine)
{
    const bool bGuaranteed = xMsgHeader.IsGuaranteed();
    const char *szLogFile = bReceived ? NETWORK_MSG_LOGFILE_RECEIVED : NETWORK_MSG_LOGFILE_SENT;
    unsigned short usMsgID = xMsgHeader.m_usMsgID;
    unsigned int uTo = xMsgHeader.m_uToGuid;
    unsigned int uFrom = xMsgHeader.m_uFromGuid;
    unsigned int uDataSize = xMsgHeader.GetDataSize();


    ASURA_ASSERT(s_eMsgLogLevel > MSG_LOG_LEVEL_NONE && s_eMsgLogLevel < MSG_LOG_LEVEL_NUM_LEVELS, "");
    const char *szMsgID = NULL;
    GetMsgIDDesc(usMsgID, &szMsgID);
    unsigned int uBytesSent = Asura_MessagePacking::GetBytesRequiredForMessage(xMsgHeader);
    Asura_NetDebug::RecordMessageInfo(usMsgID, xMsgHeader.GetEntityClassification(), uBytesSent, bGuaranteed, false, ASURA_NETDEBUG_MESSAGE_UDP, bReceived ? ASURA_NETDEBUG_MESSAGE_RECV : ASURA_NETDEBUG_MESSAGE_SEND);
    const unsigned int uMAX_FROM_TO_LENGTH = 64u;
    const unsigned int uMAX_GUID_DIGITS = 10u;
    char acFromTo[64];
    char acFrom[11];
    char acTo[11];
    bool bFrom = (uFrom != ASURA_GUID_UNREGISTERED);
    bool bTo = (uTo != ASURA_GUID_UNREGISTERED);
    const char *szMsgDest = NULL;
    GetGuidDesc(uTo, &szMsgDest);
    const char *szMsgFrom = NULL;
    GetGuidDesc(uFrom, &szMsgFrom);
    if (szMsgDest == NULL) {
        Asura_PrintfToBfr(acTo, "%u", uMAX_GUID_DIGITS, true, uTo);
        szMsgDest = acTo;
    }
    if (szMsgFrom == NULL) {
        Asura_PrintfToBfr(acFrom, "%u", uMAX_GUID_DIGITS, true, uFrom);
        szMsgFrom = acFrom;
    }
    Asura_PrintfToBfr(acFromTo, "%s %s %s", uMAX_FROM_TO_LENGTH, true, bFrom ? szMsgFrom : "", (bFrom || bTo) ? "->" : "", bTo ? szMsgDest : "");
    const char *szEntityClassification = "no entity class";
    GetEntityClassificationDesc(xMsgHeader.GetEntityClassification(), &szEntityClassification);
    if (!xMsgHeader.GetEntityClassification()) {
        szEntityClassification = "";
    }
    const unsigned int uFrame = Asura_Timers::GetFrameNumber();
    static unsigned int uLastFrame = 0;
    if (uLastFrame != uFrame) {
        __Asura_LogfileOutput(szLogFile, "Frame %d\n", uFrame);
        uLastFrame = uFrame;
    }
    char szToMachine[16] = "";
    const char *szToMachinePad = "";
    if (iMachine != -1) {
        Asura_PrintfToBfr(szToMachine, " %c-> %2d", 16u, true, bGuaranteed ? '!' : '-', iMachine);
        szToMachinePad = "       ";
    }
    if (bIndent) {
        __Asura_LogfileOutput(szLogFile, "%s         (%u, %s, %s) %s\n", szToMachinePad, uBytesSent, szMsgID, szEntityClassification, acFromTo);
    } else {
        const float fTime = Asura_Timers::GetGlobalGameTime();
        __Asura_LogfileOutput(szLogFile, "%7.2f%s: (%u, %s, %s) %s\n", Asura_Maths::FtoD(fTime), szToMachine, uBytesSent, szMsgID, szEntityClassification, acFromTo);
    }
    if (usMsgID == 154 && s_eMsgLogLevel >= MSG_LOG_LEVEL_EXPAND_PACKED_MESSAGES) {
        const unsigned char *pucData = static_cast<const unsigned char *>(pData);
        const unsigned char *pucEnd = pucData + uDataSize;
        while (pucData < pucEnd) {
            Asura_MessageHeader xNextHdr;
            unsigned int uSizeOfPackedData = 0u;
            const void *pUnpackedBuffer = Asura_MessagePacking::UnpackBufferToMessageHeader(static_cast<const char *>(static_cast<const void *>(pucData)), bGuaranteed, xNextHdr, uSizeOfPackedData);
            LogMsgInfo(xNextHdr, pUnpackedBuffer, true, bReceived, iMachine);
            pucData = static_cast<const unsigned char *>(pUnpackedBuffer) + (uSizeOfPackedData != 0u ? uSizeOfPackedData : xNextHdr.GetDataSize());
        }
        return;
    } else if (usMsgID == 155 && s_eMsgLogLevel >= MSG_LOG_LEVEL_EXPAND_NETMSG_CONTENTS) {
        const unsigned char *pucData = static_cast<const unsigned char *>(pData);
        const unsigned int uMAX_NETMSG_ENTRIES = 64u;
        unsigned char aucHeaderSize[64];
        unsigned short ausMsgID[64];
        unsigned short ausEntClass[64];
        unsigned int auGuid[64];
        unsigned short ausDataSize[64];
        bool abIsFullUpdate[64];
        bool abIsTimeOffset[64];
        unsigned int uNumSummaries = Asura_NetMsg_System::GetMessageSummaries(pucData, static_cast<unsigned short>(uDataSize), uMAX_NETMSG_ENTRIES, aucHeaderSize, ausMsgID, ausEntClass, auGuid, ausDataSize, abIsFullUpdate, abIsTimeOffset);











































        ASURA_ASSERT(uNumSummaries <= uMAX_NETMSG_ENTRIES, "");
        __Asura_LogfileOutput(szLogFile, "                 8 bytes, Asura Msg Header\n");
        __Asura_LogfileOutput(szLogFile, "                 1 byte, NetMsg Header\n");
        unsigned int uCurEntry = 0u;
        while (uCurEntry < uNumSummaries) {
            unsigned int uHeaderSize = aucHeaderSize[uCurEntry];
            GetMsgIDDesc(ausMsgID[uCurEntry], &szMsgID);
            const char *szType = abIsFullUpdate[uCurEntry] ? "full" : "partial";
            unsigned short usDataSize = ausDataSize[uCurEntry];
            const char *szEntityClass = "unknown entity type";
            GetEntityClassificationDesc(ausEntClass[uCurEntry], &szEntityClass);
            unsigned int uGuid = auGuid[uCurEntry];
            if (abIsTimeOffset[uCurEntry]) {




                ASURA_ASSERT(usDataSize == 0, "time offsets should have no data");
                __Asura_LogfileOutput(szLogFile, "                 %u bits, Time Offset (%u ms).\n", uHeaderSize, uGuid);
            } else {
                __Asura_LogfileOutput(szLogFile, "                 %u bits, NetMsg per-message Header\n", uHeaderSize);
                __Asura_LogfileOutput(szLogFile, "                 %u bits, %s - %s, %s -> %u\n", usDataSize, szType, szMsgID, szEntityClass, uGuid);
            }
            Asura_NetDebug::RecordMessageInfo(ausMsgID[uCurEntry], ausEntClass[uCurEntry], ausDataSize[uCurEntry], false, true, ASURA_NETDEBUG_MESSAGE_UDP, bReceived ? ASURA_NETDEBUG_MESSAGE_RECV : ASURA_NETDEBUG_MESSAGE_SEND);
            ++uCurEntry;
        }
    }
}













// match: 0x0107AB20
const char *Asura_Network::GetMsgIDDesc(unsigned int uMsgID)
{
    const char *szDesc;
    GetMsgIDDesc(uMsgID, &szDesc);
    return szDesc;
}





// match: 0x0107ABB0
// stop: 0-byte-diff relocation CRC on VC9 internal static local scope number
const char *Asura_Network::GetGuidDesc(unsigned int uGuid)
{
    static char aacBuffer[2][11];
    static unsigned int uBuffer = 0;
    const char *szDesc = NULL;
    GetGuidDesc(uGuid, &szDesc);
    if (szDesc != NULL) {
        return szDesc;
    }
    uBuffer ^= 1;
    Asura_PrintfToBfr(aacBuffer[uBuffer], "%u", 11u, true, uGuid);
    return aacBuffer[uBuffer];
}



// match: 0x0107ACA0
// stop: 0-byte-diff relocation CRC on VC9 internal static local scope number
const char *Asura_Network::GetEntityClassificationDesc(unsigned short usEntityClassification)
{
    static char acBuffer[6];
    const char *szDesc = NULL;
    GetEntityClassificationDesc(usEntityClassification, &szDesc);
    if (szDesc != NULL) {
        return szDesc;
    }
    Asura_PrintfToBfr(acBuffer, "%u", 6u, true, usEntityClassification);
    return acBuffer;
}



// match: 0x0107AD70
unsigned int Asura_Network::GetMSecsSinceLastMessageReceived()
{
    return Asura_Timers::GetMSecsSinceStart() - s_uTimeOfLastMessageReceived;
}


// match: 0x0107ADC0
void Asura_Network::RegisterClientForCreateMessages(unsigned int uGuid)
{
    ASURA_ASSERT(IsServer(), "Only the server should be using the client creation lists.");
    ASURA_ASSERTF(!s_xClientsAwaitingCreateMessages.Find(uGuid), "Sending create messages to client guid %d twice.", uGuid);
    if (s_bReadyForMessages && GetMachineForPlayer(uGuid, false) == 0) {
        SendAllClientCreateMessages(uGuid);
        if (s_pfnClientCreateMessagesSentFn != NULL) {
            s_pfnClientCreateMessagesSentFn(uGuid);
        }
        return;
    }
    s_xClientsAwaitingCreateMessages.Push_Back(uGuid);
}









// match: 0x0107AF60
void Asura_Network::AddClientToIgnoreNetMsgUpdatesList(unsigned int uGuid)
{
    ASURA_ASSERT(IsServer(), "Only the server should be using the net message ignore list.");
    ASURA_ASSERTF(!s_xClientsIgnoringNetMsgUpdates.Find(uGuid), "Client %d set to ignore net message updates twice.", uGuid);
    if ((GetMachineForPlayer(uGuid, false) == 0) == false) {
        s_xClientsIgnoringNetMsgUpdates.Push_Front(uGuid);
    }
}



// match: 0x0107B0C0
void Asura_Network::RemoveClientFromIgnoreNetMsgUpdatesList(unsigned int uGuid)
{
    ASURA_ASSERT(IsServer(), "Only the server should be using the net message ignore list.");
    s_xClientsIgnoringNetMsgUpdates.Remove(uGuid);
}

// match: 0x0107B180
const Asura_NetMsg *Asura_Network::RegisterNetMsg(unsigned short usMsgID, unsigned short usEntityClassification)
{
    const Asura_NetMsg *pxResult = Project_RegisterNetMsg(usMsgID, usEntityClassification);
    return pxResult;
}



















































// match: 0x0107B1E0
bool Asura_Network::IsMessageDataInNetworkByteOrder(unsigned short usMsgID, unsigned short usEntityClassification)
{
    switch (usMsgID) {
    case 155:
        return true;
    default:
        break;
    }
    return Project_IsMessageDataInNetworkByteOrder(usMsgID, usEntityClassification);
}
// match: 0x0107B260
void Asura_Network::UpdateClientCreateMessageList()
{
    ASURA_ASSERT(IsServer(), "Only the server should be using the client creation lists.");
    if (!s_xClientsAwaitingCreateMessages.Size() && !s_xClientsReceivingCreateMessages.Size()) {
        return;
    }
    while (s_xClientsAwaitingCreateMessages.Size() > 0 && s_xClientsReceivingCreateMessages.Size() < dbg_uMaxSimultaneousClientsReceivingCreateMessages) {
        Asura_ListElt<unsigned int> *pxElement = s_xClientsAwaitingCreateMessages.Front();



        CreatingClientData *pxNewData = new CreatingClientData;
        if (pxNewData != NULL) {
            pxNewData->m_uClientGuid = pxElement->Data();
            BuildEntitiesToCreateList(pxNewData->m_xEntitiesToCreate);
            s_xClientsReceivingCreateMessages.Push_Front(pxNewData);
            s_xClientsAwaitingCreateMessages.Remove(pxElement);
        } else {





            ASURA_ASSERTF(false, "Failed to set up data for create messages to send to client %d.", pxElement->Data());
            break;
        }
    }
    Asura_ListElt<CreatingClientData *> *pxElement = s_xClientsReceivingCreateMessages.Front();
    while (pxElement != NULL) {
        Asura_ListElt<CreatingClientData *> *pxCurrentElement = pxElement;
        pxElement = pxElement->Next();
        CreatingClientData *pxData = pxCurrentElement->Data();
        if (!Platform_GetOutgoingBufferState(pxData->m_uClientGuid)) {
            continue;
        }
        for (unsigned int u = 0u; pxData->m_xEntitiesToCreate.Size() > 0; ++u) {
            Asura_ListElt<unsigned int> *pxGuidElement = pxData->m_xEntitiesToCreate.Front();
            Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(pxGuidElement->Data(), true);
            if (pxEntity != NULL) {
                if (pxEntity->GetHasCreateMessage()) {
                    pxEntity->MakeCreateMessage(pxData->m_uClientGuid, true);
                } else if (pxEntity->HasClientEntities() && (pxEntity->IsInClientUpdateLists() || pxEntity->GetShouldAddToClientUpdateListWhenActivated())) {
                    SetSendToSpecificMachineGuid(pxData->m_uClientGuid);
                    pxEntity->MakeClientUpdateMessage();
                    ResetSendToSpecificMachineGuid();
                }
            }
            pxData->m_xEntitiesToCreate.Remove(pxGuidElement);
            if (!Platform_GetOutgoingBufferState(pxData->m_uClientGuid)) {
                break;
            }
        }
        if (!pxData->m_xEntitiesToCreate.Size()) {
            s_xClientsReceivingCreateMessages.Remove(pxCurrentElement);
            if (s_pfnClientCreateMessagesSentFn != NULL) {
                s_pfnClientCreateMessagesSentFn(pxData->m_uClientGuid);
            }
            delete pxData;
        }
    }
}





















// match: 0x0107B8A0
void Asura_Network::RemoveClientFromInitialisationLists(unsigned int uGuid)
{
    ASURA_ASSERT(IsServer(), "Only the server should be using the client creation lists.");
    s_xClientsAwaitingCreateMessages.Remove(uGuid);
    s_xClientsIgnoringNetMsgUpdates.Remove(uGuid);
    Asura_ListElt<CreatingClientData *> *pxElement = s_xClientsReceivingCreateMessages.Front();
    while (pxElement != NULL) {
        CreatingClientData *pxData = pxElement->Data();
        if (pxData->m_uClientGuid == uGuid) {
            s_xClientsReceivingCreateMessages.Remove(pxElement);
            if (s_pfnClientCreateMessagesSentFn != NULL) {
                s_pfnClientCreateMessagesSentFn(uGuid);
            }
            delete pxData;
            return;
        }
        pxElement = pxElement->Next();
    }
}








// match: 0x0107BA40
void Asura_Network::BuildEntitiesToCreateList(Asura_LinkList<unsigned int> &xList)
{
    ASURA_ASSERT(IsServer(), "Only the server should be using the client creation lists.");
    Asura_Classified_List_Const_It<Asura_Entity_Server> xIt(Asura_Entity_Server::GetList(), true);
    while (!xIt.Done()) {
        const Asura_Entity_Server *pxCurrent = xIt.GetCurrent();
        xIt.Next();
        if (ShouldAddToCreateMessageList(pxCurrent)) {
            xList.Push_Back(pxCurrent->GetGuid());
        }
    }
}





// match: 0x0107BBA0
void Asura_Network::SendAllClientCreateMessages(unsigned int uGuid)
{
    ASURA_ASSERT(IsServer(), "Only the server should be using the client creation lists.");
    Asura_Classified_List_It<Asura_Entity_Server> xIt(Asura_Entity_Server::GetList(), true);
    while (!xIt.Done()) {
        Asura_Entity_Server *pxCurrent = xIt.GetCurrent();
        xIt.Next();
        if (ShouldAddToCreateMessageList(pxCurrent)) {
            if (pxCurrent->GetHasCreateMessage()) {
                pxCurrent->MakeCreateMessage(uGuid, true);
            } else if (pxCurrent->HasClientEntities() && (pxCurrent->IsInClientUpdateLists() || pxCurrent->GetShouldAddToClientUpdateListWhenActivated())) {
                SetSendToSpecificMachineGuid(uGuid);
                pxCurrent->MakeClientUpdateMessage();
                ResetSendToSpecificMachineGuid();
            }
        }
    }
}








// match: 0x0107BDB0
bool Asura_Network::ShouldAddToCreateMessageList(const Asura_Entity_Server *pxEntity)
{
    return pxEntity != NULL && pxEntity->IsEntityActive();
}












// match: 0x0107BE30
Asura_Network_MessageBuffer::Asura_Network_MessageBuffer(int iDestinationMachine, bool bGuaranteed)
    : m_pcBuffer(new char[ASURA_NETWORK_MESSAGE_BUFFER_SIZE]),
      m_uPosition(0u),
      m_uMsgCount(0u),
      m_iDestination(iDestinationMachine),
      m_bGuaranteed(bGuaranteed)
{
}


// match: 0x0107BEE0
Asura_Network_MessageBuffer::~Asura_Network_MessageBuffer()
{
    delete[] m_pcBuffer;
}
// match: 0x0107BF50
// stop: 0-byte-diff relocation CRC on VC9 internal ucIgnore/$LN label
void Asura_Network_MessageBuffer::AddMessage(const Asura_Message *pxMsg)
{
    if (m_iDestination >= 1) {
        bool bShouldSend = false;
        const Asura_Network_ClientMachineStatus *pxMachine = &Asura_Network::s_pxClientMachineStatus[m_iDestination];
        unsigned int uNumPlayers = pxMachine->GetNumberOfPlayers();




        ASURA_ASSERT(uNumPlayers, "no players on machine");
        for (unsigned int u = 0u; u < uNumPlayers; ++u) {
            unsigned int uGuid = pxMachine->GetPlayerGuid(u);
            if (Asura_Network::ShouldMessageBeSentToClient(pxMsg, uGuid)) {
                bShouldSend = true;
                break;
            }
        }
        if (!bShouldSend) {
            return;
        }
    }
    if (dbg_bPrintAllBufferedMessages) {
        __Asura_OutputToDebugger("Buffer Message ID = %d, From Guid %d, To Guid %d, Data Size = %d.\n", pxMsg->GetMsgID(), pxMsg->From, pxMsg->To, pxMsg->GetDataSize());
    }
    if (!Asura_Core::IsMainThread()) {
        SendMessageToMyDestination(pxMsg);
        return;
    }
    if (pxMsg->GetDataSize() + 20 > ASURA_NETWORK_MESSAGE_BUFFER_SIZE) {
        SendMessageToMyDestination(pxMsg);
        return;
    }
    unsigned int uBytesUsed = Asura_MessagePacking::PackMessageToBuffer(static_cast<unsigned char *>(static_cast<void *>(m_pcBuffer + m_uPosition)), ASURA_NETWORK_MESSAGE_BUFFER_SIZE - m_uPosition, *pxMsg);
    if (uBytesUsed == 0u) {
        Flush();
        uBytesUsed = Asura_MessagePacking::PackMessageToBuffer(static_cast<unsigned char *>(static_cast<void *>(m_pcBuffer)), ASURA_NETWORK_MESSAGE_BUFFER_SIZE, *pxMsg);
    }
















    ASURA_ASSERT(uBytesUsed, "message packing failed");
    Asura_MessageHeader xTempMsgHeader;
    unsigned int uSizeOfPackedData = 0u;
    const void *pData = Asura_MessagePacking::UnpackBufferToMessageHeader(m_pcBuffer + m_uPosition, pxMsg->IsUsingGuaranteedDelivery(), xTempMsgHeader, uSizeOfPackedData);
    Asura_MessageHeader xTempMsgHeader2;
    xTempMsgHeader2 = *pxMsg;






    ASURA_ASSERT(xTempMsgHeader == xTempMsgHeader2, "msg header didn't unpack");

    ASURA_ASSERT(uSizeOfPackedData || !Asura_Mem::Compare(pData, pxMsg->GetData(), pxMsg->GetDataSize()), "msg data wasn't unpacked");
    if (uBytesUsed != 0u) {
        m_uPosition += uBytesUsed;
        ++m_uMsgCount;
    }




    ASURA_ASSERT(m_uPosition <= ASURA_NETWORK_MESSAGE_BUFFER_SIZE, "sanity check");
}

// match: 0x0107C570
void Asura_Network_MessageBuffer::Flush()
{
    ASURA_ASSERT(m_uPosition <= ASURA_NETWORK_MESSAGE_BUFFER_SIZE, "sanity check");
    ASURA_ASSERT(!m_uPosition == !m_uMsgCount, "");
    if (m_uPosition > 0u) {
        Asura_Message *pxMsg;
        if (m_uMsgCount > 1u) {
            pxMsg = Asura_Network::CreateMessage(154, m_uPosition, 0, m_pcBuffer);
            if (pxMsg != NULL) {
                pxMsg->From = Asura_Network::IsServer() ? 0u : 1u;
            }
        } else {
            Asura_MessageHeader xMsgHdr;
            unsigned int uSizeOfPackedData = 0u;
            const void *pMsgData = Asura_MessagePacking::UnpackBufferToMessageHeader(m_pcBuffer, m_bGuaranteed, xMsgHdr, uSizeOfPackedData);
            pxMsg = Asura_Network::CreateMessage(xMsgHdr.m_usMsgID, (uSizeOfPackedData != 0u) ? uSizeOfPackedData : xMsgHdr.GetDataSize(), xMsgHdr.m_usEntityClassification, pMsgData);
            if (pxMsg != NULL) {
                pxMsg->To = xMsgHdr.m_uToGuid;
                pxMsg->From = xMsgHdr.m_uFromGuid;
                pxMsg->SentTime = xMsgHdr.m_fSentTime;
            }
            if (dbg_bPrintAllBufferedMessages) {
                __Asura_OutputToDebugger("unbuffer Message ID = %d, From Guid %d, To Guid %d, Data Size = %d.\n", pxMsg->GetMsgID(), pxMsg->From, pxMsg->To, pxMsg->GetDataSize());
            }
        }
        if (pxMsg != NULL) {
            if (m_bGuaranteed) {
                pxMsg->UseGuaranteedDelivery();
            }
            SendMessageToMyDestination(pxMsg);
            Asura_Network::DestroyMessage(pxMsg);
        }
        m_uPosition = 0u;
        m_uMsgCount = 0u;
    }
}


































// match: 0x0107C8B0
// stop: 0-byte-diff relocation CRC on VC9 internal RTC $LN label
void Asura_Network_MessageBuffer::SendMessageToMyDestination(const Asura_Message *pxMessage)
{
    if (g_eForceNetworkMsgLogLevel != Asura_Network::MSG_LOG_LEVEL_NUM_LEVELS) {
        Asura_Network::SetMsgLogLevel(g_eForceNetworkMsgLogLevel, true, false);
        g_eForceNetworkMsgLogLevel = Asura_Network::MSG_LOG_LEVEL_NUM_LEVELS;
    }
    if (Asura_Network::GetMsgLogLevel() && Asura_Network::s_bLogMessagesSent) {
        Asura_MessageHeader xMessageHeader;
        xMessageHeader = *pxMessage;
        bool bIndent = false;
        bool bReceived = false;
        int iMachine = m_iDestination;
        Asura_Network::LogMsgInfo(xMessageHeader, pxMessage->GetData(), bIndent, bReceived, iMachine);
    }
    if (m_iDestination == 0) {
        Asura_Network::Platform_SendMessageToServer(pxMessage);
        return;
    }
    Asura_Network::Platform_SendMessageToClientMachine(pxMessage, m_iDestination);
}

















// match: 0x0107CA10
Asura_Network_MessageBuffer_Manager::Asura_Network_MessageBuffer_Manager(int iNumMachines)
{
    m_paxBufferArray[0] = new Asura_Network_MessageBuffer *[iNumMachines];
    m_paxBufferArray[1] = new Asura_Network_MessageBuffer *[iNumMachines];
    for (int i = 0; i < iNumMachines; ++i) {

        m_paxBufferArray[0][i] = new Asura_Network_MessageBuffer(i, false);
        m_paxBufferArray[1][i] = new Asura_Network_MessageBuffer(i, true);
    }
    m_iNumMachines = iNumMachines;
}




// match: 0x0107CC20
Asura_Network_MessageBuffer_Manager::~Asura_Network_MessageBuffer_Manager()
{
    for (int i = 0; i < m_iNumMachines; ++i) {
        delete m_paxBufferArray[1][i];
        delete m_paxBufferArray[0][i];
    }
    delete[] m_paxBufferArray[1];
    delete[] m_paxBufferArray[0];
}





// match: 0x0107CE00
void Asura_Network_MessageBuffer_Manager::AddMessage(const Asura_Message *pxMessage, int iDestinationMachine)
{
    unsigned int uIndex = pxMessage->IsUsingGuaranteedDelivery() ? 1u : 0u;
    ASURA_ASSERT(iDestinationMachine >= 0 && iDestinationMachine < m_iNumMachines, "invalid destination");
    m_paxBufferArray[uIndex][iDestinationMachine]->AddMessage(pxMessage);
}









// match: 0x0107CEF0
void Asura_Network_MessageBuffer_Manager::FlushAll()
{
    for (int i = 0; i < m_iNumMachines; ++i) {
        m_paxBufferArray[0][i]->Flush();
        m_paxBufferArray[1][i]->Flush();
    }
}
