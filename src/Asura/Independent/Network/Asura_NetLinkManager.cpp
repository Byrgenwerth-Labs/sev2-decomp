#include "Network/Asura_NetLinkManager.h"
#include "Network/Asura_Network.h"
#include "Network/Online/API/Asura_NetAPIManager.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Online/Asura_FriendsList.h"
#include "Network/Online/Asura_Leaderboards.h"
#include "Network/Online/Asura_SinglePlayerStats.h"
#include "Network/Asura_NetDebug.h"
#include "Network/Asura_ReliableSocket.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_DebugText.h"

// data: 0x01A2F174
static const wchar_t *wszNETLINK_CONNECT = L"Network.NetLink.Connect";
// data: 0x01A2F178
static const wchar_t *wszNETLINK_DISCONNECT = L"Network.NetLink.Disconnect";
// data: 0x01A2F17C
static const wchar_t *wszNETLINK_RESETERROR = L"Network.NetLink.ResetError";
// data: 0x01A2F180
static const wchar_t *wszNETLINK_ISDISCONNECTED = L"Network.NetLink.IsDisconnected";
// data: 0x01A2F184
static const wchar_t *wszNETLINK_STATUS = L"Network.NetLink.Status";
// data: 0x01A2F188
static const wchar_t *wszNETLINK_TYPE = L"Network.NetLink.Type";
// data: 0x01A2F18C
static const wchar_t *wszNETLINK_ERROR = L"Network.NetLink.Error";
// data: 0x01A2F190
static const wchar_t *wszNETLINK_LEVEL = L"Network.NetLink.Level";
// data: 0x01A2F194
static const wchar_t *wszNETLINK_PROGRESS = L"Network.NetLink.Progress";
// data: 0x01A2F198
static const wchar_t *wszNETLINK_DROPCONNECTIONBASIC = L"Network.NetLink.DropConnection.Basic";
// data: 0x01A2F19C
static const wchar_t *wszNETLINK_DROPCONNECTIONFULL = L"Network.NetLink.DropConnection.Full";
// data: 0x01A2F1A0
static const wchar_t *wszNETLINK_SHOWDEBUGOUTPUT = L"Network.NetLink.ShowDebugOutput";

// data: 0x01BCD83C
unsigned int Asura_NetLinkManager::s_uStatus = ASURA_NETLINK_DISCONNECTED;
// data: 0x01BCD838
unsigned int Asura_NetLinkManager::s_uType = ASURA_NETLINK_INTERNET;
// data: 0x01BCD834
unsigned int Asura_NetLinkManager::s_uLevel = ASURA_NETLINK_BASIC;
// data: 0x01BCD830
unsigned int Asura_NetLinkManager::s_uError = ASURA_NETLINK_ERROR_NONE;
// data: 0x01BCD82C
bool Asura_NetLinkManager::s_bCanReturnToBasicConnection = false;
// data: 0x01BCD828
unsigned int Asura_NetLinkManager::s_uLastTargetLevel = ASURA_NETLINK_BASIC;
// data: 0x01BCD827
bool Asura_NetLinkManager::s_bShouldReturnToBasicConnection = false;
// data: 0x01BCD826
bool Asura_NetLinkManager::s_bIsOnline = false;
// data: 0x01BCD825
bool Asura_NetLinkManager::s_bIsCurrentlyMeasuringBandwidth = false;
// data: 0x01BCD824
bool Asura_NetLinkManager::s_bNewBandwidthTestRequested = false;
// data: 0x01BCD820
Asura_NetLinkManager::PROMPT_REPLY Asura_NetLinkManager::s_ePromtReply = Asura_NetLinkManager::REPLY_NONE;
// data: 0x01BCD81C
ASURA_NETLINK_ONLINE_DATA_FETCH Asura_NetLinkManager::s_eFetchOnlineDataTask = ASURA_NETLINK_ONLINE_DATA_FETCH_NONE;
// data: 0x01A2F1A4
int Asura_NetLinkManager::s_iInvitationPending = ASURA_NETLINK_NUM_TYPES;
// data: 0x01BCD844
int Asura_NetLinkManager::s_iStateProgress = 0;
// data: 0x01BCD848
unsigned int Asura_NetLinkManager::s_uUploadBitsPerSec = 0;
// data: 0x01BCD84C
unsigned int Asura_NetLinkManager::s_uDownloadBitsPerSec = 0;
// data: 0x01BCD850
unsigned int Asura_NetLinkManager::s_uUploadkbps = 0;
// data: 0x01BCD854
unsigned int Asura_NetLinkManager::s_uDownloadkbps = 0;
// data: 0x01BCD858
Asura_NetLinkManager *Asura_NetLinkManager::s_pxInstance = NULL;
// data: 0x01BCD840
static bool g_bShowDebugOutput = false;

























// match: 0x0104CCB0
Asura_NetLinkManager::Asura_NetLinkManager()
{
    Asura_NetAPIManager::InstanceHelper::Set<Asura_NetLinkManager>(s_pxInstance, this);
}
// match: 0x0104CF20
Asura_NetLinkManager::~Asura_NetLinkManager()
{
    Asura_NetAPIManager::InstanceHelper::Clear<Asura_NetLinkManager>(s_pxInstance);
}
// match: 0x0104CF80
void Asura_NetLinkManager::Initialise()
{
    static bool ls_bInitialised = false;
    if (ls_bInitialised)
    {
        ASURA_ASSERT(false, "Asura_NetLinkManager already initialised");
        return;
    }
    ls_bInitialised = true;
    Asura_CommandConsole::AddCmd(wszNETLINK_CONNECT, Asura_NetLinkManager::Connect);
    Asura_CommandConsole::AddCmd(wszNETLINK_DISCONNECT, Asura_NetLinkManager::Disconnect);
    Asura_CommandConsole::AddCmd(wszNETLINK_DROPCONNECTIONBASIC, Asura_NetLinkManager::ConsoleCmd_DropConnectionBasic);
    Asura_CommandConsole::AddCmd(wszNETLINK_DROPCONNECTIONFULL, Asura_NetLinkManager::ConsoleCmd_DropConnectionFull);
    Asura_CommandConsole::AddCmd(wszNETLINK_RESETERROR, Asura_NetLinkManager::ResetError);
    Asura_CommandConsole::AddCmd(wszNETLINK_ISDISCONNECTED, Asura_NetLinkManager::ConsoleCmd_IsDisconnected);

    Asura_CommandConsole::AddVar(wszNETLINK_STATUS, &s_uStatus, 0u, 5u)
        .SetHelpText("Network Link Status:\n 0=discon, 1=cncting, 2=conn, 4=dcncting, 5=onlncnf\n\n255=chk gspy, 1277=gspy unavail, 1278=gspy temp unavail, 1279=gspy DNSfail\n\n 512=dropped, 513=duplogon, 514=signedout\n\n 1024=failed, 1025=prntlctrl, 1026=notsignedin")
        .MakeReadOnly();

    Asura_CommandConsole::AddVar(wszNETLINK_TYPE, &s_uType, 0u, 1u)
        .SetHelpText("network link type:\n 0 = internet, 1 = LAN, 2 = Adhoc")
        .MakeReadOnly();

    Asura_CommandConsole::AddVar(wszNETLINK_ERROR, &s_uError, 0u, 1u)
        .SetHelpText("network error")
        .MakeReadOnly();

    Asura_CommandConsole::AddVar(wszNETLINK_LEVEL, &s_uLevel, 0u, 1u)
        .SetHelpText("network level type: 0=Basic Backend (Singleplayer), 1=Full Multiplayer")
        .MakeReadOnly();

    Asura_CommandConsole::AddVar(wszNETLINK_PROGRESS, &s_iStateProgress, 0, 100)
        .SetHelpText("network link progress: progress of the current state, range = 0 -> 100")
        .MakeReadOnly();

    Asura_CommandConsole::AddVar(L"Network.Lobby.Speeds.Uploadkbsp", &s_uUploadkbps, 0u, 0x7FFFFFFF).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Network.Lobby.Speeds.Downloadkbsp", &s_uDownloadkbps, 0u, 0x7FFFFFFF).MakeReadOnly();

    Asura_CommandConsole::AddVar(wszNETLINK_SHOWDEBUGOUTPUT, &g_bShowDebugOutput);

    Asura_NetAPIManager::AddConsoleCmdsAndVars();

    Asura_SinglePlayerStats::AddConsoleCmdsAndVars();

    SetIsOnline(false);
}









// match: 0x0104D260
void Asura_NetLinkManager::Update()
{
    switch (s_uStatus) {
    case ASURA_NETLINK_CONNECTING:
        Asura_SinglePlayerStats::Update();
        s_pxInstance->API_UpdateConnecting();
        break;

    case ASURA_NETLINK_FETCHING_ONLINE_DATA:
        {
            s_pxInstance->API_UpdateConnected();

            bool bFinished = !GetIsOnline();
            if (!bFinished && UpdateOnlineDataFetch()) {
                bFinished = NextOnlineDataFetch();
            }
            if (bFinished) {
                SetStatus(ASURA_NETLINK_CONNECTED);
            }
            break;
        }

    case ASURA_NETLINK_CONNECTED:
        Update_Connected();
        s_pxInstance->API_UpdateConnected();
        if (GetLevel() == ASURA_NETLINK_FULL) { // RULE-EXCEPTION: R17, empty if required by target's GetLevel() call and switch label count
        }
        break;

    case ASURA_NETLINK_DISCONNECTING:
        s_pxInstance->API_UpdateDisconnecting();
        break;
    default:
        break;
    }

    UpdateDebugOutput();
}



































































// match: 0x0104D480
bool Asura_NetLinkManager::NextOnlineDataFetch()
{
    s_eFetchOnlineDataTask = static_cast<ASURA_NETLINK_ONLINE_DATA_FETCH>(s_eFetchOnlineDataTask + 1);

    switch (s_eFetchOnlineDataTask) {
    case ASURA_NETLINK_ONLINE_DATA_FETCH_COMPLETIONHISTORY:
        Asura_GameCompletionHistory::GetInstance().GetData_Start();
        break;
    }

    return s_eFetchOnlineDataTask == ASURA_NETLINK_ONLINE_DATA_FETCH_FINISHED;
}

















// match: 0x0104D570
bool Asura_NetLinkManager::UpdateOnlineDataFetch()
{
    bool bResult = true;

    switch (s_eFetchOnlineDataTask) {
    case ASURA_NETLINK_ONLINE_DATA_FETCH_COMPLETIONHISTORY:
        bResult = Asura_GameCompletionHistory::GetInstance().GetData_Update();
        break;
    }

    return bResult;
}















// match: 0x0104D650
void Asura_NetLinkManager::UpdateDebugOutput()
{
    if (g_bShowDebugOutput) {
        unsigned int uX = 5;
        unsigned int uY = 5;
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Status: %s", GetStatusDebugText(NULL));
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Error: %s", GetErrorDebugText(NULL));
        if (!IsDisconnected()) {
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Type: %s", GetTypeDebugText(GetType()));
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "API: %s", Asura_NetAPIManager::GetAPIName(-1));
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Level: %s", GetLevelDebugText(GetLevel()));
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "UseLobby: %s", GetIsOnline() ? "Yes" : "No");
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "CanReturnToBasic: %s", s_bCanReturnToBasicConnection ? "Yes" : "No");
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "ShouldReturnToBasic: %s", s_bShouldReturnToBasicConnection ? "Yes" : "No");
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "TargetLevel: %s", GetLevelDebugText(GetTargetLevel()));
            if (GetStatus() == ASURA_NETLINK_FETCHING_ONLINE_DATA) {
                Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "OnlineDataFetch: %s", GetOnlineDataFetchDebugText(s_eFetchOnlineDataTask));
            }
        }
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "LastTargetLevel: %s", GetLevelDebugText(GetLastTargetLevel()));
    }
}








// match: 0x0104DB80
void Asura_NetLinkManager::SetStatus(ASURA_NETLINK_STATUS eStatus)
{
    s_uStatus = eStatus;
}

// match: 0x0104DBC0
void Asura_NetLinkManager::SetType(ASURA_NETLINK_TYPE eType)
{
    s_uType = eType;
}

// match: 0x0104DC00
void Asura_NetLinkManager::SetError(ASURA_NETLINK_ERROR eError)
{
    s_uError = eError;
}

// match: 0x0104DC40
void Asura_NetLinkManager::SetLevel(ASURA_NETLINK_LEVEL eLevel)
{
    s_uLevel = eLevel;
}

// match: 0x0104DC80
void Asura_NetLinkManager::SetLastTargetLevel(ASURA_NETLINK_LEVEL eLevel)
{
    s_uLastTargetLevel = eLevel;
}

// match: 0x0104DCC0
void Asura_NetLinkManager::SetShouldReturnToBasicConnection(bool bReturnToBasic)
{
    s_bCanReturnToBasicConnection = bReturnToBasic;
}



// match: 0x0104DD00
void Asura_NetLinkManager::SetCanReturnToBasicConnection(bool bReturnToBasic)
{
    s_bCanReturnToBasicConnection = bReturnToBasic;
}



// match: 0x0104DD40
void Asura_NetLinkManager::SetIsOnline(bool bUseLobby)
{
    s_bIsOnline = bUseLobby;
}

// match: 0x0104DD80
void Asura_NetLinkManager::Update_Connected()
{
    if (GetLevel() == ASURA_NETLINK_FULL) {
        if (GetIsOnline()) {
            Asura_Lobby_System::Update();
        }
        Asura_NetDebug::Update();
        Asura_ReliableSocket_Info::Update();
        return;
    }

    Asura_SinglePlayerStats::Update();
}



















// match: 0x0104DE00
void Asura_NetLinkManager::Shutdown()
{
    if (IsConnected(ASURA_NETLINK_FULL)) {
        Disconnect(false);
        Update();
    }

    Asura_NetAPIManager::Shutdown();
}


// match: 0x0104DE70
bool Asura_NetLinkManager::Connect(int iType, bool bHelp, bool bInterrogate)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("initiate network startup with type (0 = internet, 1 = LAN, 2 = Adhoc)");
        return true;
    }
    return Connect(iType);
}



// match: 0x0104DEF0
bool Asura_NetLinkManager::Connect(int iType)
{









    if (iType < 0 || iType >= ASURA_NETLINK_NUM_TYPES) {
        ASURA_ASSERT(false, "invalid netlink type");
        Asura_CommandConsole::Printf("invalid netlink type");
        return false;
    }

    bool bReturnValue = false;

    if (HasConnectionDropped() || HasConnectionFailed()) {
        ResetError(false);
    }

    if (IsDisconnected() || ((IsConnecting() || IsConnected(ASURA_NETLINK_BASIC)) && GetLevel() == ASURA_NETLINK_BASIC && GetTargetLevelForType(iType) == ASURA_NETLINK_FULL)) {
        if (!IsConnecting() && !IsConnected(ASURA_NETLINK_BASIC) && GetTargetLevelForType(iType) == ASURA_NETLINK_BASIC) {
            s_bShouldReturnToBasicConnection = true;
        }

        if (Asura_NetAPIManager::Initialise(iType) && s_pxInstance != NULL) {
            SetType(static_cast<ASURA_NETLINK_TYPE>(iType));

            if (IsConnecting()) {
                bReturnValue = true;
            } else {
                ASURA_NETLINK_LEVEL eLevel = IsConnected(ASURA_NETLINK_BASIC) ? ASURA_NETLINK_FULL : ASURA_NETLINK_BASIC;
                SetLevel(eLevel);
                SetStatus(ASURA_NETLINK_CONNECTING);
                s_ePromtReply = REPLY_NONE;

                ASURA_NETLINK_ERROR eError = s_pxInstance->API_InitiateConnection();
                if (eError == ASURA_NETLINK_ERROR_NONE) {
                    bReturnValue = true;
                } else {
                    ConnectionFailed(eError);
                }
            }
        } else {




























            ASURA_ASSERT(iType == ASURA_NETLINK_INTERNET_BASIC, "Failed to initialise API");
            s_bShouldReturnToBasicConnection = false;
            SetError(ASURA_NETLINK_ERROR_FAILED_GENERIC);
        }

        ClearInvitationPending();
    } else {





        ASURA_ASSERT(false, "Can only connect when disconnected.");
    }

    SetIsOnline(GetTypeRequiresOnline(iType) && bReturnValue);
    return bReturnValue;
}

// match: 0x0104E340
bool Asura_NetLinkManager::Disconnect(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("initiate network shutdown");
        return true;
    }


    ASURA_ASSERT(IsConnected() || IsDisconnecting(), "can only disconnect when connected");
    if (IsConnected(ASURA_NETLINK_FULL) || IsDisconnecting()) {
        InitiateDisconnection();
        SetStatus(ASURA_NETLINK_DISCONNECTING);
        return true;
    }
    return false;
}

// match: 0x0104E460
bool Asura_NetLinkManager::ResetError(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("if connection state is 'dropped' change it to 'disconnected'");
    } else {




        if (!HasConnectionDropped() && !HasConnectionFailed()) {
            ASURA_ASSERT(false, "invalid state");
            return false;
        }
        SetError(ASURA_NETLINK_ERROR_NONE);
    }
    return true;
}

// match: 0x0104E550
bool Asura_NetLinkManager::IsConnecting()
{
    switch (s_uStatus) {
    case ASURA_NETLINK_CONNECTING:
    case ASURA_NETLINK_FETCHING_ONLINE_DATA:
        return true;
    default:
        return false;
    }
}




// match: 0x0104E5B0
bool Asura_NetLinkManager::IsDisconnecting()
{
    switch (s_uStatus) {
    case ASURA_NETLINK_DISCONNECTING:
        return true;
    default:
        return false;
    }
}

// match: 0x0104E610
bool Asura_NetLinkManager::IsConnected(ASURA_NETLINK_LEVEL eLevel)
{
    bool bResult = false;
    if (s_uStatus == ASURA_NETLINK_CONNECTED) {
        bResult = GetLevel() >= eLevel;
    } else if (eLevel == ASURA_NETLINK_BASIC && GetLevel() == ASURA_NETLINK_FULL) {
        if (IsConnecting()) {
            bResult = true;
        } else if (IsDisconnecting() && GetReturnToBasicConnection()) {
            bResult = true;
        }
    }
    return bResult;
}








// match: 0x0104E740
bool Asura_NetLinkManager::ConsoleCmd_IsDisconnected(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("use to detect error conditions");
    }
    Asura_CommandConsole::Printf(IsDisconnected() ? "1" : "0");
    return true;
}

// match: 0x0104E7E0
bool Asura_NetLinkManager::IsDisconnected()
{
    return s_uStatus == ASURA_NETLINK_DISCONNECTED;
}
// match: 0x0104E820
void Asura_NetLinkManager::FinishedPlatformConnecting(bool bSuccess, ASURA_NETLINK_ERROR eFailureStatus)
{
    ASURA_ASSERT(s_uStatus == ASURA_NETLINK_CONNECTING, "wrong state");
    if (!bSuccess)
    {
        ASURA_ASSERTF(eFailureStatus & ASURA_NETLINK_ERROR_FAILED_GENERIC, "unexpected failure reason %d", eFailureStatus);
        ConnectionFailed(eFailureStatus);
    } else if (GetLevel() == ASURA_NETLINK_FULL) {
        if (GetIsOnline())
            Asura_Lobby_System::Initialise();
        s_eFetchOnlineDataTask = ASURA_NETLINK_ONLINE_DATA_FETCH_NONE;
        SetStatus(ASURA_NETLINK_FETCHING_ONLINE_DATA);
    } else {
        if (GetIsOnline()) {
            Asura_FriendsList::Initialise();
        }
        SetStatus(ASURA_NETLINK_CONNECTED);
        SetCanReturnToBasicConnection(true);
        if (GetTargetLevelForType(GetType()) == ASURA_NETLINK_FULL) {



























            ASURA_ASSERT(GetLevel() == ASURA_NETLINK_BASIC, "");
            Connect(s_uType);
        }
    }
}

// match: 0x0104EA60
void Asura_NetLinkManager::FinishedPlatformDisconnecting()
{
    ASURA_ASSERT(s_uStatus == ASURA_NETLINK_DISCONNECTING, "wrong state");
    if (s_uStatus == ASURA_NETLINK_DISCONNECTING) {
        if (s_uLevel == ASURA_NETLINK_FULL) {
            SetLevel(ASURA_NETLINK_BASIC);
            if (GetReturnToBasicConnection()) {
                SetStatus(ASURA_NETLINK_CONNECTED);
                SetType(ASURA_NETLINK_INTERNET_BASIC);
            } else {
                Disconnect(false);
            }
            return;
        }
        SetStatus(ASURA_NETLINK_DISCONNECTED);
        Asura_NetAPIManager::Shutdown();
    }
}












// match: 0x0104EB70
void Asura_NetLinkManager::InitiateDisconnection()
{
    Asura_Leaderboard_System::Shutdown(false);

    if (GetLevel() == ASURA_NETLINK_BASIC) {
        if (GetIsOnline()) {
            Asura_FriendsList::Shutdown();
        }
    } else {
        Asura_Lobby_System::Shutdown();
    }

    s_pxInstance->API_InitiateDisconnection();
}



















// match: 0x0104EC10
void Asura_NetLinkManager::ConnectionDropped(ASURA_NETLINK_ERROR eDropError, ASURA_NETLINK_LEVEL eLevel)
{
    if (IsConnected(ASURA_NETLINK_BASIC) || (GetLevel() == ASURA_NETLINK_FULL && eLevel == ASURA_NETLINK_BASIC))
    {
        ASURA_ASSERT(eLevel <= GetLevel(), "Received drop for unconnected level?");

        ASURA_ASSERTF(eDropError & ASURA_NETLINK_ERROR_DROPPED_GENERIC, "Invalid drop status %d", eDropError);

        if (Asura_Network::IsNetworkInitialised() && Asura_Network::IsExternalNetworkActive() && Asura_Network::IsConnectionOkay()) {
            Asura_Network::SetConnectionOkay(false);
            Asura_Network::SetReasonForDisconnection(ASURA_NDR_CONNECTION_DROPPED);
        }

        if (eLevel == ASURA_NETLINK_BASIC && GetLevel() == ASURA_NETLINK_FULL) {
            SetCanReturnToBasicConnection(false);
        }

        if (IsDisconnecting()) {
            return;
        }

        SetLastTargetLevel(GetTargetLevel());

        if (GetStatus() == ASURA_NETLINK_CONNECTING)
        {








            ASURA_ASSERT((eLevel == ASURA_NETLINK_BASIC) && (GetLevel() == ASURA_NETLINK_FULL), "");
            FinishedPlatformConnecting(false, ASURA_NETLINK_ERROR_FAILED_GENERIC);
        }

        SetError(eDropError);
        InitiateDisconnection();
        SetStatus(ASURA_NETLINK_DISCONNECTING);
    }
    else
    {

        ASURA_ASSERT(false, "wrong state");
    }
}
// match: 0x0104EF80
bool Asura_NetLinkManager::ConnectionFailed(ASURA_NETLINK_ERROR eFailError)
{
    bool bResult = false;

    ASURA_ASSERT(IsConnecting(), "Can't fail connection if not connecting! Did you mean to drop it instead? DropConnection()");
    if (IsConnecting()) {
        bResult = true;
        SetError(eFailError);
        SetLastTargetLevel(GetTargetLevel());

        if (GetLevel() == ASURA_NETLINK_FULL) {
            SetLevel(ASURA_NETLINK_BASIC);

            if (GetReturnToBasicConnection()) {
                SetStatus(ASURA_NETLINK_CONNECTED);
                SetType(ASURA_NETLINK_INTERNET_BASIC);
            } else {
                InitiateDisconnection();
                SetStatus(ASURA_NETLINK_DISCONNECTING);
            }
        } else {
            SetStatus(ASURA_NETLINK_DISCONNECTED);
            Asura_NetAPIManager::Shutdown();
        }
    }

    return bResult;
}
























// match: 0x0104F0D0
bool Asura_NetLinkManager::DropConnection(ASURA_NETLINK_ERROR eDropStatus, ASURA_NETLINK_LEVEL eLevel)
{
    bool bResult = false;

    ASURA_ASSERT(IsConnected(eLevel), "Can't drop connection if not connected! Did you mean to fail it instead? FailConnection()");
    if (IsConnected(eLevel)) {
        bResult = true;
        ConnectionDropped(eDropStatus, eLevel);
    }
    return bResult;
}


// match: 0x0104F1C0
void Asura_NetLinkManager::SetInvitationPending(int iType)
{
    if (!IsConnected(ASURA_NETLINK_FULL) && !IsConnecting())
    {


        ASURA_ASSERT(s_iInvitationPending == ASURA_NETLINK_NUM_TYPES || s_iInvitationPending == iType, "Already have an invitation of a different type");
        s_iInvitationPending = iType;
    }
}
// match: 0x0104F2A0
bool Asura_NetLinkManager::IsInvitationPending()
{
    return s_iInvitationPending >= 0 && s_iInvitationPending < ASURA_NETLINK_NUM_TYPES;
}
// match: 0x0104F310
int Asura_NetLinkManager::GetInvitationType()
{
    return s_iInvitationPending;
}
// match: 0x0104F350
void Asura_NetLinkManager::ClearInvitationPending()
{
    s_iInvitationPending = ASURA_NETLINK_NUM_TYPES;
}
// match: 0x0104F390
bool Asura_NetLinkManager::CanConsumeInvites()
{
    return IsConnected(ASURA_NETLINK_FULL) && Project_CanConsumeInvites();
}



// match: 0x0104F420
void Asura_NetLinkManager::SetApproxUploadBandwidth(unsigned int uUploadBitsPerSec)
{
    s_uUploadBitsPerSec = uUploadBitsPerSec;
    s_uUploadkbps = s_uUploadBitsPerSec / 1000;
}


// match: 0x0104F470
void Asura_NetLinkManager::SetApproxDownloadBandwidth(unsigned int uDownloadBitsPerSec)
{
    s_uDownloadBitsPerSec = uDownloadBitsPerSec;
    s_uDownloadkbps = s_uDownloadBitsPerSec / 1000;
}



// match: 0x0104F4C0
bool Asura_NetLinkManager::ConsoleCmd_DropConnectionBasic(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("for testing dropped basic connection e.g. due to WLAN switch");
    } else {
        ConnectionDropped(ASURA_NETLINK_ERROR_DROPPED_GENERIC, ASURA_NETLINK_BASIC);
    }
    return true;
}



// match: 0x0104F530
bool Asura_NetLinkManager::ConsoleCmd_DropConnectionFull(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("for testing dropped full connection e.g. due to WLAN switch");
    } else {
        ConnectionDropped(ASURA_NETLINK_ERROR_DROPPED_GENERIC, ASURA_NETLINK_FULL);
    }
    return true;
}





// match: 0x0104F5A0
const char *Asura_NetLinkManager::GetStatusDebugText(const ASURA_NETLINK_STATUS *peState)
{
    unsigned int uStatus = (peState != NULL) ? *peState : s_uStatus;
    switch (uStatus) {
    case ASURA_NETLINK_DISCONNECTED:
        return "Disconnected";
    case ASURA_NETLINK_CONNECTING:
        return "Connecting";
    case ASURA_NETLINK_CONNECTED:
        return "Connected";
    case ASURA_NETLINK_DISCONNECTING:
        return "Disconnecting";
    case ASURA_NETLINK_FETCHING_ONLINE_DATA:
        return "Fetching Online Data";
    default:
        break;
    }
    return "Unknown State";
}


// match: 0x0104F680
const char *Asura_NetLinkManager::GetErrorDebugText(const ASURA_NETLINK_ERROR *peError)
{
    unsigned int uError = (peError != NULL) ? *peError : s_uError;
    switch (uError) {
    case ASURA_NETLINK_ERROR_NONE:
        return "No Error";
    case ASURA_NETLINK_ERROR_DROPPED_GENERIC:
        return "Connection Dropped";
    case ASURA_NETLINK_ERROR_DROPPED_DUPLICATE_LOGON:
        return "Connection Dropped: Duplicate Logon";
    case ASURA_NETLINK_ERROR_DROPPED_SIGNED_OUT:
        return "Connection Dropped: Signed out";
    case ASURA_NETLINK_ERROR_FAILED_GENERIC:
        return "Connection Failed";
    case ASURA_NETLINK_ERROR_FAILED_PARENTAL_CONTROL:
        return "Connection Failed: Parental Control";
    case ASURA_NETLINK_ERROR_FAILED_NOT_SIGNED_IN:
        return "Connection Failed: Not Signed In";
    }
    return "Unknown Error";
}






// match: 0x0104F7B0
const char *Asura_NetLinkManager::GetTypeDebugText(int iType)
{
    const char *pszDesc = NULL;
    switch (iType) {
    case ASURA_NETLINK_DIRECT:
        pszDesc = "ASURA_NETLINK_DIRECT";
        break;
    case ASURA_NETLINK_INTERNET:
        pszDesc = "ASURA_NETLINK_INTERNET";
        break;
    case ASURA_NETLINK_LAN:
        pszDesc = "ASURA_NETLINK_LAN";
        break;
    case ASURA_NETLINK_ADHOC:
        pszDesc = "ASURA_NETLINK_ADHOC";
        break;
    case ASURA_NETLINK_INTERNET_BASIC:
        pszDesc = "ASURA_NETLINK_INTERNET_BASIC";
        break;
    }
    return pszDesc;
}
// match: 0x0104F870
const char *Asura_NetLinkManager::GetLevelDebugText(int iLevel)
{
    const char *pszDesc = "Unknown";
    switch (iLevel) {
    case ASURA_NETLINK_BASIC:
        pszDesc = "Basic";
        break;
    case ASURA_NETLINK_FULL:
        pszDesc = "Full";
        break;
    }
    return pszDesc;
}

// match: 0x0104F8F0
const char *Asura_NetLinkManager::GetOnlineDataFetchDebugText(int iTask)
{
    const char *pszDesc = "Unknown";
    switch (iTask) {
    case ASURA_NETLINK_ONLINE_DATA_FETCH_NONE:
        pszDesc = "None";
        break;
    case ASURA_NETLINK_ONLINE_DATA_FETCH_COMPLETIONHISTORY:
        pszDesc = "CompletionHistory";
        break;
    case ASURA_NETLINK_ONLINE_DATA_FETCH_FINISHED:
        pszDesc = "Finished";
        break;
    }
    return pszDesc;
}






// match: 0x0104F980
ASURA_NETLINK_LEVEL Asura_NetLinkManager::GetTargetLevelForType(int iType)
{
    ASURA_NETLINK_LEVEL eResult = ASURA_NETLINK_FULL;
    switch (iType) {
    case ASURA_NETLINK_INTERNET_BASIC:
        eResult = ASURA_NETLINK_BASIC;
        break;
    }
    return eResult;
}







// match: 0x0104F9E0
bool Asura_NetLinkManager::GetTypeRequiresOnline(int iType)
{
    bool bResult = true;
    switch (iType) {
    case ASURA_NETLINK_DIRECT:
        bResult = false;
        break;
    case ASURA_NETLINK_INTERNET_BASIC:
        bResult = true;
        break;
    case ASURA_NETLINK_INTERNET:
    case ASURA_NETLINK_LAN:
    case ASURA_NETLINK_ADHOC:
        bResult = true;
        break;
    }
    return bResult;
}


















// match: 0x0104FA70
void Asura_NetLinkManager::SetPromptReply(Asura_NetLinkManager::PROMPT_REPLY eReply)
{
    if (ShouldShowPrompt()) {
        s_ePromtReply = eReply;
    } else {



        ASURA_ASSERT(false, "Not expecting reply");
    }
}
// match: 0x0104FB30
bool Asura_NetLinkManager::ShouldShowPrompt()
{
    return IsConnecting() && s_pxInstance->API_ShouldShowPrompt();
}
