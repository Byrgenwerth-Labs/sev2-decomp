#include "Network/Online/Asura_SinglePlayerStats.h"
#include "Network/Online/API/Asura_NetAPIManager.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_NetLinkManager.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_DebugText.h"

// data: 0x01BCF4D0
bool Asura_SinglePlayerStats::s_bShowDebugOutput = false;
// data: 0x01BCF4D1
bool Asura_SinglePlayerStats::s_bStartGameQueued = false;
// data: 0x01BCF4D4
Asura_SinglePlayerStats *Asura_SinglePlayerStats::s_pxInstance = NULL;
// data: 0x01BCF4D8
Asura_SinglePlayerStats::STATE Asura_SinglePlayerStats::s_eState = IDLE;





























// match: 0x010BE010
Asura_SinglePlayerStats::Asura_SinglePlayerStats()
{
    Asura_NetAPIManager::InstanceHelper::Set(s_pxInstance, this);
    SetStartGameQueued(false);
}

// match: 0x010BE290
Asura_SinglePlayerStats::~Asura_SinglePlayerStats()
{
    Asura_NetAPIManager::InstanceHelper::Clear(s_pxInstance);
}

// match: 0x010BE2F0
void Asura_SinglePlayerStats::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddVar(L"Network.Leaderboards.SinglePlayer.ShowDebug", &s_bShowDebugOutput);
}

// match: 0x010BE350
bool Asura_SinglePlayerStats::StartGame()
{
    bool bResult = false;
    if (s_pxInstance) {
        if (Asura_Network::IsServer() && !Asura_Network::IsExternalNetworkActive())
            switch (GetState()) {
            case IDLE:
                SetState(STARTING);
                bResult = true;
                break;
            case STARTING:








                ASURA_ASSERT(false, "StartGame called while already starting game - ignoring");
                break;
            case ENDING:
            {


                ASURA_ASSERT(!GetStartGameQueued(), "Shouldn't already have a start queued");
                SetStartGameQueued(true);
                break;
            }
            default:


                ASURA_ASSERTF(false, "StartGame called during unknown state %d", GetState());
                break;
            }
    }
    return bResult;
}




// match: 0x010BE600
bool Asura_SinglePlayerStats::EndGame()
{
    bool bResult = false;
    if (s_pxInstance) {
        if (Asura_Network::IsServer() && !Asura_Network::IsExternalNetworkActive()) {
            SetStartGameQueued(false);
            switch (GetState()) {
            case IDLE:
                SetState(ENDING);
                bResult = true;
                break;
            case STARTING:
                s_pxInstance->API_Abort();
                SetState(IDLE);
                break;
            case ENDING:















                ASURA_ASSERT(false, "EndGame called while already ending game - ignoring");
                break;
            default:

                ASURA_ASSERTF(false, "EndGame called during unknown state %d", GetState());
                break;
            }
        }
    }
    return bResult;
}



// match: 0x010BE7F0
void Asura_SinglePlayerStats::Update()
{
    if (s_pxInstance) {
        if (Asura_NetLinkManager::IsConnecting() && Asura_NetLinkManager::GetLevel() == ASURA_NETLINK_FULL) {


            ASURA_ASSERTF((GetState() == IDLE), "Still processing (%s) at start of Full Netlink Connection, aborting.", GetStateDebugText(GetState()));
            s_pxInstance->API_Abort();
            if (GetState() != IDLE) {
                SetState(IDLE);
            }
        }

        s_pxInstance->API_Update();

        switch (s_eState) {
        case IDLE:
            break;
        case STARTING:
            if (s_pxInstance->API_UpdateState_StartingGame()) {
                SetState(IDLE);
            }
            break;
        case ENDING:
            if (s_pxInstance->API_UpdateState_EndingGame()) {
                if (s_bStartGameQueued) {
                    s_bStartGameQueued = false;
                    SetState(STARTING);
                } else {
                    SetState(IDLE);
                }
            }
            break;
        default:
            break;
        }

        UpdateDebugOutput();
    }
}

// match: 0x010BEA10
void Asura_SinglePlayerStats::UpdateDebugOutput()
{
    if (s_bShowDebugOutput) {
        Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFF, 0, "State: %s", GetStateDebugText(GetState()));
        Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFF, 0, "StartGameQueued: %s", GetStartGameQueued() ? "Yes" : "No");
    }
}

// match: 0x010BEAD0
void Asura_SinglePlayerStats::SetState(STATE eState)
{
    if (s_eState != eState) {
        switch (eState) {
        case STARTING:
            s_pxInstance->API_EnterState_StartingGame();
            break;
        case ENDING:
            s_pxInstance->API_EnterState_EndingGame();
            break;
        case IDLE:
            SetStartGameQueued(false);
            break;
        }
        s_eState = eState;
    }
}

// match: 0x010BEBB0
void Asura_SinglePlayerStats::SetStartGameQueued(bool bStartGameQueued)
{
    if (s_bStartGameQueued != bStartGameQueued) {
        s_bStartGameQueued = bStartGameQueued;
    }
}

// match: 0x010BEC00
const char *Asura_SinglePlayerStats::GetStateDebugText(STATE eState)
{
    const char *pszDesc = "Unknown";
    switch (eState) {
    case IDLE:
        pszDesc = "IDLE";
        break;
    case STARTING:
        pszDesc = "STARTING";
        break;
    case ENDING:
        pszDesc = "ENDING";
        break;
    }
    return pszDesc;
}
