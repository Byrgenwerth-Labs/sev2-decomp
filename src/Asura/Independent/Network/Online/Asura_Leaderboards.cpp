#include "Network/Online/Asura_Leaderboards.h"
#include "Network/Online/API/Asura_NetAPIManager.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_SortAndSearch.h"
#include "Core/Asura_StringBuffer.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_DebugText.h"

static const unsigned int uASURA_LEADERBOARD_MAX_COLUMNS = 15;
static const unsigned int uASURA_LEADERBOARD_INVALID_NUM_ENTRIES = 0xFFFFFFFF;
#define ASURA_LOBBY_PLAYER_NAME_BUFFER_SIZE 32

// data: 0x01BCEFED
bool Asura_Leaderboard_System::s_bShowDebugOutput = false;
// data: 0x01BCEFEE
bool Asura_Leaderboard_System::s_bError = false;
// data: 0x01BCEFEF
bool Asura_Leaderboard_System::s_bFriendsOnly = false;
// data: 0x01BCEFF0
Asura_Leaderboard *Asura_Leaderboard::s_pxFetchingLeaderboard = NULL;
// data: 0x01BCEFF4
Asura_Leaderboard_PreGameReader *Asura_Leaderboard_PreGameReader::s_pxInstance = NULL;
// data: 0x01BCEFF8
Asura_Leaderboard_System *Asura_Leaderboard_System::s_pxInstance = NULL;
// data: 0x01BCEFFC
Asura_Leaderboard **Asura_Leaderboard_System::s_ppxFriendsLeaderboards = NULL;
// data: 0x01BCF000
unsigned int Asura_Leaderboard_System::s_uCurrentLeaderboard = 0;
// data: 0x01BCF004
Asura_Leaderboard *Asura_Leaderboard_System::s_pxLeaderboard = NULL;
// data: 0x01BCF008
Asura_Leaderboard **Asura_Leaderboard_System::s_ppxLeaderboards = NULL;
// data: 0x01BCF014
void (__cdecl *Asura_Leaderboard_PreGameReader::s_pfnStatsReadyCallback)() = NULL;

class Asura_Leaderboard_Col0 { public: enum { INDEX = 0 }; };
class Asura_Leaderboard_Col1 { public: enum { INDEX = 1 }; };
class Asura_Leaderboard_Col2 { public: enum { INDEX = 2 }; };
class Asura_Leaderboard_Col3 { public: enum { INDEX = 3 }; };
class Asura_Leaderboard_Col4 { public: enum { INDEX = 4 }; };
class Asura_Leaderboard_Col5 { public: enum { INDEX = 5 }; };
class Asura_Leaderboard_Col6 { public: enum { INDEX = 6 }; };
class Asura_Leaderboard_Col7 { public: enum { INDEX = 7 }; };
class Asura_Leaderboard_Col8 { public: enum { INDEX = 8 }; };
class Asura_Leaderboard_Col9 { public: enum { INDEX = 9 }; };
class Asura_Leaderboard_Col10 { public: enum { INDEX = 10 }; };
class Asura_Leaderboard_Col11 { public: enum { INDEX = 11 }; };
class Asura_Leaderboard_Col12 { public: enum { INDEX = 12 }; };
class Asura_Leaderboard_Col13 { public: enum { INDEX = 13 }; };
class Asura_Leaderboard_Col14 { public: enum { INDEX = 14 }; };













// match: 0x01093540
// Asura_Leaderboard_System::Asura_Leaderboard_System
Asura_Leaderboard_System::Asura_Leaderboard_System()
{
    Asura_NetAPIManager::InstanceHelper::Set<Asura_Leaderboard_System>(Asura_Leaderboard_System::s_pxInstance, this);
}
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::~Asura_Leaderboard_System is line 76, but line 73 is the first free one
// match: 0x010937B0
// Asura_Leaderboard_System::~Asura_Leaderboard_System
Asura_Leaderboard_System::~Asura_Leaderboard_System()
{
    Asura_NetAPIManager::InstanceHelper::Clear<Asura_Leaderboard_System>(Asura_Leaderboard_System::s_pxInstance);
} // pdbx: the closing brace's line entry is line 78
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::AddConsoleCmdsAndVars is line 81, but line 80 is the first free one
// match: 0x01093810
// Asura_Leaderboard_System::AddConsoleCmdsAndVars
void Asura_Leaderboard_System::AddConsoleCmdsAndVars()
{
    unsigned int u;
    if (!Asura_CommandConsole::CmdExists(L"Network.Leaderboards.Init")) {
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Init", Asura_Leaderboard_System::Initialise);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Update", Asura_Leaderboard_System::Update);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Shutdown", Asura_Leaderboard_System::Shutdown);
        Asura_CommandConsole::AddVar(L"Network.Leaderboards.ShowDebug", &Asura_Leaderboard_System::s_bShowDebugOutput);


        Asura_CommandConsole::AddVar(L"Network.Leaderboards.Current", &Asura_Leaderboard_System::s_uCurrentLeaderboard, 0u, 0x7FFFFFFF).MakeReadOnly();
        Asura_CommandConsole::AddVar(L"Network.Leaderboards.Error", &Asura_Leaderboard_System::s_bError).MakeReadOnly();
        Asura_CommandConsole::AddVar(L"Network.Leaderboards.FriendsOnly", &Asura_Leaderboard_System::s_bFriendsOnly).MakeReadOnly();
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.ResetErrorFlag", Asura_Leaderboard_System::ConsoleCmd_ResetErrorFlag);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.NumEntries", Asura_Leaderboard_System::ConsoleCmd_GetNumEntries);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.IsDataPending", Asura_Leaderboard_System::ConsoleCmd_IsDataPending);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.SetCurrent", Asura_Leaderboard_System::SetCurrentLeaderboard);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.ToggleFriendsOnly", Asura_Leaderboard_System::ConsoleCmd_ToggleFriendsOnly);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.PageUp", Asura_Leaderboard_System::ConsoleCmd_PageUp);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.PageDown", Asura_Leaderboard_System::ConsoleCmd_PageDown);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.IsOnFirstPage", Asura_Leaderboard_System::ConsoleCmd_IsOnFirstPage);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.IsOnLastPage", Asura_Leaderboard_System::ConsoleCmd_IsOnLastPage);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.GotoTop", Asura_Leaderboard_System::ConsoleCmd_GotoTop);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.FindLoggedInUser", Asura_Leaderboard_System::ConsoleCmd_FindLoggedInUser);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Rank", Asura_Leaderboard_System::ConsoleCmd_GetRank);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Name", Asura_Leaderboard_System::ConsoleCmd_GetName);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col0", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col0>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col1", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col1>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col2", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col2>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col3", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col3>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col4", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col4>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col5", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col5>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col6", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col6>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col7", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col7>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col8", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col8>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col9", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col9>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col10", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col10>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col11", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col11>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col12", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col12>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col13", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col13>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.Col14", Asura_Leaderboard_System::ConsoleCmd_GetCol<Asura_Leaderboard_Col14>);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.DoPlayerListAction", Asura_Leaderboard_System::ConsoleCmd_DoPlayerListAction);
        Asura_CommandConsole::AddCmd(L"Network.Leaderboards.LoggedInUserVis", Asura_Leaderboard_System::ConsoleCmd_LoggedInUserVisibility);
    }




    u = 0u;
    for (; u < Asura_Leaderboard_System::Project_GetNumLeaderboards(); u = u + 1) {




        ASURA_ASSERT(Project_GetNumLeaderboardColumns(u) <= uASURA_LEADERBOARD_MAX_COLUMNS, "need to add column accessor");

    }
}
// match: 0x01093C60
// Asura_Leaderboard_System::Initialise
bool Asura_Leaderboard_System::Initialise(bool bHelp)
{
    if (!bHelp) {
        if (!Asura_Leaderboard_System::IsInitialised()) {
            Asura_Leaderboard_System::s_pxInstance->API_Initialise();





            ASURA_ASSERT(!s_ppxLeaderboards, "memory leak");
            const unsigned int uNumLeaderboards = Asura_Leaderboard_System::Project_GetNumLeaderboards();
            Asura_Leaderboard_System::s_ppxLeaderboards = new Asura_Leaderboard *[uNumLeaderboards];
            Asura_Leaderboard_System::s_ppxFriendsLeaderboards = new Asura_Leaderboard *[uNumLeaderboards];
            for (unsigned int u = 0u; u < uNumLeaderboards; u++) {
                Asura_Leaderboard_System::s_ppxLeaderboards[u] = Asura_Leaderboard_System::s_pxInstance->API_AllocateLeaderboard(u, false);
                Asura_Leaderboard_System::s_ppxLeaderboards[u]->PostCreate();
                Asura_Leaderboard_System::s_ppxFriendsLeaderboards[u] = Asura_Leaderboard_System::s_pxInstance->API_AllocateLeaderboard(u, true);
                Asura_Leaderboard_System::s_ppxFriendsLeaderboards[u]->PostCreate();
            }



            ASURA_ASSERT(s_uCurrentLeaderboard < Project_GetNumLeaderboards(), "invalid leaderboard");
            Asura_Leaderboard_System::s_pxLeaderboard = Asura_Leaderboard_System::s_bFriendsOnly ? Asura_Leaderboard_System::s_ppxFriendsLeaderboards[Asura_Leaderboard_System::s_uCurrentLeaderboard] : Asura_Leaderboard_System::s_ppxLeaderboards[Asura_Leaderboard_System::s_uCurrentLeaderboard];
            Asura_Leaderboard_System::ConsoleCmd_ResetErrorFlag(false);
        }
    }
    return true;
}
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::Update is line 174, but line 172 is the first free one
// match: 0x01094020
// Asura_Leaderboard_System::Update
bool Asura_Leaderboard_System::Update(bool bHelp)
{
    if (!bHelp) {
        if (Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
            Asura_Leaderboard_System::s_pxLeaderboard->Update();
            if (Asura_Leaderboard_System::s_pxLeaderboard->HasErrorOccurred()) {

                Asura_Leaderboard_System::s_bError = true;
            }
        }

        Asura_Leaderboard_System::UpdateDebugOutput();
    }
    return true;
}
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::UpdateDebugOutput is line 193, but line 190 is the first free one
// match: 0x010940F0
// Asura_Leaderboard_System::UpdateDebugOutput
void Asura_Leaderboard_System::UpdateDebugOutput()
{
    if (Asura_Leaderboard_System::s_bShowDebugOutput) {
        Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFF, 0, "Friends Only: %s", Asura_Leaderboard_System::GetFriendsOnly() ? "Yes" : "No");
        Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFF, 0, "Current Leaderboard: %d", Asura_Leaderboard_System::GetCurrentLeaderboardIndex());
        if (Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
            Asura_Leaderboard_System::s_pxLeaderboard->UpdateDebugOutput();
        }
    }
}
// match: 0x01094240
// Asura_Leaderboard_System::Shutdown
bool Asura_Leaderboard_System::Shutdown(bool bHelp)
{
    if (!bHelp) {
        if (Asura_Leaderboard_System::IsInitialised()) {
            const unsigned int uNumLeaderboards = Asura_Leaderboard_System::Project_GetNumLeaderboards();
            for (unsigned int u = 0u; u < uNumLeaderboards; u++) {
                Asura_Leaderboard_System::s_ppxFriendsLeaderboards[u]->PreDestruction();
                delete Asura_Leaderboard_System::s_ppxFriendsLeaderboards[u];
                Asura_Leaderboard_System::s_ppxLeaderboards[u]->PreDestruction();
                delete Asura_Leaderboard_System::s_ppxLeaderboards[u];
            }
            delete[] Asura_Leaderboard_System::s_ppxFriendsLeaderboards;
            delete[] Asura_Leaderboard_System::s_ppxLeaderboards;
            Asura_Leaderboard_System::s_ppxFriendsLeaderboards = NULL;
            Asura_Leaderboard_System::s_ppxLeaderboards = NULL;
            Asura_Leaderboard_System::s_pxLeaderboard = NULL;
            Asura_Leaderboard_System::s_pxInstance->API_Shutdown();
        }
    }
    return true;
}
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::ConsoleCmd_GetNumEntries is line 241, but line 243 is the first free one
// match: 0x010944D0
// Asura_Leaderboard_System::ConsoleCmd_GetNumEntries
bool Asura_Leaderboard_System::ConsoleCmd_GetNumEntries(bool bHelp)
{
    if (!bHelp && Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        Asura_CommandConsole::Printf("%d", Asura_Leaderboard_System::s_pxLeaderboard->GetTotalEntries());
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 251
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::ConsoleCmd_IsDataPending is line 254, but line 254 is the first free one
// match: 0x01094590
// Asura_Leaderboard_System::ConsoleCmd_IsDataPending
bool Asura_Leaderboard_System::ConsoleCmd_IsDataPending(bool bHelp)
{
    if (!bHelp && Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        const bool bDataPending = !Asura_Leaderboard_System::s_bError && Asura_Leaderboard_System::s_pxLeaderboard->IsCurrentPagePending();
        Asura_CommandConsole::Printf("%d", bDataPending);
        return true;
    }
    return false;
}
// match: 0x010946A0
// Asura_Leaderboard_System::ConsoleCmd_ResetErrorFlag
bool Asura_Leaderboard_System::ConsoleCmd_ResetErrorFlag(bool bHelp)
{
    if (!bHelp) {
        Asura_Leaderboard_System::s_bError = false;
        if (Asura_Leaderboard_System::s_ppxLeaderboards != NULL) {
            const unsigned int uNumLeaderboards = Asura_Leaderboard_System::Project_GetNumLeaderboards();
            for (unsigned int u = 0u; u < uNumLeaderboards; u++) {
                Asura_Leaderboard_System::s_ppxLeaderboards[u]->ResetErrorFlag();
            }
        }
    }
    return true;
}




















// match: 0x01094790
// Asura_Leaderboard_System::SetCurrentLeaderboard
bool Asura_Leaderboard_System::SetCurrentLeaderboard(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return false;
    }
    if (uIndex == Asura_Leaderboard_System::s_uCurrentLeaderboard) {
        return true;
    }



    ASURA_ASSERT(IsInitialised(), "not initialised");
    if (Asura_Leaderboard_System::IsInitialised()) {
        if (uIndex < Asura_Leaderboard_System::Project_GetNumLeaderboards()) {
            Asura_Leaderboard_System::s_uCurrentLeaderboard = uIndex;
            Asura_Leaderboard_System::s_pxLeaderboard = Asura_Leaderboard_System::s_bFriendsOnly ? Asura_Leaderboard_System::s_ppxFriendsLeaderboards[uIndex] : Asura_Leaderboard_System::s_ppxLeaderboards[uIndex];
            Asura_Leaderboard_System::s_bError = false;
            if (Asura_Leaderboard_System::s_pxLeaderboard->HasErrorOccurred()) {
                Asura_Leaderboard_System::s_pxLeaderboard->ResetErrorFlag();
            }
            return true;
        }
    }
    return false;
}


// match: 0x01094910
// Asura_Leaderboard_System::ConsoleCmd_ToggleFriendsOnly
bool Asura_Leaderboard_System::ConsoleCmd_ToggleFriendsOnly(bool bHelp)
{
    if (bHelp) {
        return false;
    } else {



        ASURA_ASSERT(IsInitialised(), "not initialised");
        if (Asura_Leaderboard_System::IsInitialised()) {
            if (Asura_Leaderboard_System::s_uCurrentLeaderboard < Asura_Leaderboard_System::Project_GetNumLeaderboards()) {
                Asura_Leaderboard_System::s_bFriendsOnly = !Asura_Leaderboard_System::s_bFriendsOnly;
                Asura_Leaderboard_System::s_pxLeaderboard = Asura_Leaderboard_System::s_bFriendsOnly ? Asura_Leaderboard_System::s_ppxFriendsLeaderboards[Asura_Leaderboard_System::s_uCurrentLeaderboard] : Asura_Leaderboard_System::s_ppxLeaderboards[Asura_Leaderboard_System::s_uCurrentLeaderboard];
                return true;
            }
        }
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::ConsoleCmd_PageUp is line 335, but line 341 is the first free one
// match: 0x01094A60
// Asura_Leaderboard_System::ConsoleCmd_PageUp
bool Asura_Leaderboard_System::ConsoleCmd_PageUp(bool bHelp)
{
    if (!bHelp && Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        Asura_Leaderboard_System::s_pxLeaderboard->PageUp();
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 345
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::ConsoleCmd_PageDown is line 348, but line 352 is the first free one
// match: 0x01094AD0
// Asura_Leaderboard_System::ConsoleCmd_PageDown
bool Asura_Leaderboard_System::ConsoleCmd_PageDown(bool bHelp)
{
    if (!bHelp && Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        Asura_Leaderboard_System::s_pxLeaderboard->PageDown();
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 358
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::ConsoleCmd_IsOnFirstPage is line 361, but line 363 is the first free one
// match: 0x01094B40
// Asura_Leaderboard_System::ConsoleCmd_IsOnFirstPage
bool Asura_Leaderboard_System::ConsoleCmd_IsOnFirstPage(bool bHelp)
{
    if (!bHelp && Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        Asura_CommandConsole::Printf("%d", Asura_Leaderboard_System::s_pxLeaderboard->IsOnFirstPage());
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 372
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::ConsoleCmd_IsOnLastPage is line 375, but line 374 is the first free one
// match: 0x01094BC0
// Asura_Leaderboard_System::ConsoleCmd_IsOnLastPage
bool Asura_Leaderboard_System::ConsoleCmd_IsOnLastPage(bool bHelp)
{
    if (!bHelp && Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        Asura_CommandConsole::Printf("%d", Asura_Leaderboard_System::s_pxLeaderboard->IsOnLastPage());
        return true;
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::ConsoleCmd_FindLoggedInUser is line 388, but line 385 is the first free one
// match: 0x01094C40
// Asura_Leaderboard_System::ConsoleCmd_FindLoggedInUser
bool Asura_Leaderboard_System::ConsoleCmd_FindLoggedInUser(bool bHelp)
{
    if (!bHelp && Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        Asura_Leaderboard_System::s_pxLeaderboard->FindLoggedInUser();
        return true;
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_Leaderboard_System::ConsoleCmd_GotoTop is line 401, but line 398 is the first free one
// match: 0x01094CB0
// Asura_Leaderboard_System::ConsoleCmd_GotoTop
bool Asura_Leaderboard_System::ConsoleCmd_GotoTop(bool bHelp)
{
    if (!bHelp && Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        Asura_Leaderboard_System::s_pxLeaderboard->SetViewPosition(0u, 0u);
        return true;
    }
    return false;
}
// match: 0x01094D20
// Asura_Leaderboard_System::ConsoleCmd_GetRank
bool Asura_Leaderboard_System::ConsoleCmd_GetRank(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return false;
    }
    if (Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        if (uIndex < Asura_Leaderboard_System::s_pxLeaderboard->GetNumAvailableRowsInPage()) {
            const unsigned int uRank = Asura_Leaderboard_System::s_pxLeaderboard->GetRank(uIndex);
            Asura_CommandConsole::Printf("%u", uRank);
            return true;
        }
    }
    return false;
}
// match: 0x01094DD0
// Asura_Leaderboard_System::ConsoleCmd_GetName
bool Asura_Leaderboard_System::ConsoleCmd_GetName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return false;
    }
    if (Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        if (uIndex < Asura_Leaderboard_System::s_pxLeaderboard->GetNumAvailableRowsInPage()) {
            const wchar_t *wszName = Asura_Leaderboard_System::s_pxLeaderboard->GetName(uIndex);
            Asura_CommandConsole::Printf(L"%s", wszName);
            return true;
        }
    }
    return false;
}
// match: 0x01097290
template <typename T>
bool Asura_Leaderboard_System::ConsoleCmd_GetCol(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return false;
    }
    if (Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        if (uIndex < Asura_Leaderboard_System::s_pxLeaderboard->GetNumAvailableRowsInPage()) {
            Asura_Leaderboard_System::PrintColumnToConsole(uIndex, T::INDEX);
            return true;
        }
    }
    return false;
}
// match: 0x01094E80
// Asura_Leaderboard_System::ConsoleCmd_DoPlayerListAction
bool Asura_Leaderboard_System::ConsoleCmd_DoPlayerListAction(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        return false;
    }
    if (Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
        if (uIndex < Asura_Leaderboard_System::s_pxLeaderboard->GetNumAvailableRowsInPage()) {
            Asura_Leaderboard_System::s_pxInstance->API_DoPlayerListAction(uIndex);
        }
    }
    return true;
}
// match: 0x01094F30
// Asura_Leaderboard_System::ConsoleCmd_LoggedInUserVisibility
bool Asura_Leaderboard_System::ConsoleCmd_LoggedInUserVisibility(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::PrintRaw(L"Can be used as the Visibility function in a listbox, to highlight the logged-in user in a leaderboard");
    } else {
        if (Asura_Leaderboard_System::s_pxLeaderboard != NULL) {
            if (uIndex < Asura_Leaderboard_System::s_pxLeaderboard->GetNumAvailableRowsInPage()) {
                bool bLoggedInUser = Asura_Leaderboard_System::s_pxLeaderboard->GetLoggedInUser() == Asura_Leaderboard_System::s_pxLeaderboard->GetViewPosition() + uIndex;
                Asura_CommandConsole::Printf("%d", bLoggedInUser);
                return true;
            }
        }
    }
    return false;
}
// match: 0x01095050
// Asura_Leaderboard_System::PrintColumnToConsole
void Asura_Leaderboard_System::PrintColumnToConsole(unsigned int uRow, unsigned int uColumn)
{
    if (Asura_Leaderboard_System::s_pxLeaderboard == NULL || uColumn >= Asura_Leaderboard_System::Project_GetNumLeaderboardColumns(Asura_Leaderboard_System::s_uCurrentLeaderboard)) {
        Asura_CommandConsole::Printf("");
        return;
    }
    const float fData = Asura_Leaderboard_System::s_pxLeaderboard->GetData(uRow, uColumn);
    if (!Asura_Leaderboard_System::Project_PrintColumnToConsole(Asura_Leaderboard_System::s_uCurrentLeaderboard, uColumn, fData)) {
        const char *szFormat = Asura_Leaderboard_System::Project_GetDataFormatString(Asura_Leaderboard_System::s_uCurrentLeaderboard, uColumn);





        ASURA_ASSERT(strstr(szFormat, "%") && strstr(szFormat, "f"), "format string must be float specifier");
        Asura_CommandConsole::Printf(szFormat, fData);
    }
}
// match: 0x010951F0
Asura_Leaderboard_PreGameReader::Asura_Leaderboard_PreGameReader()
{
    Asura_NetAPIManager::InstanceHelper::Set<Asura_Leaderboard_PreGameReader>(Asura_Leaderboard_PreGameReader::s_pxInstance, this);
}
// match: 0x01095460
Asura_Leaderboard_PreGameReader::~Asura_Leaderboard_PreGameReader()
{
    Asura_NetAPIManager::InstanceHelper::Clear<Asura_Leaderboard_PreGameReader>(Asura_Leaderboard_PreGameReader::s_pxInstance);
}
// match: 0x010954C0
bool Asura_Leaderboard_PreGameReader::IsReady()
{
    return Asura_Leaderboard_PreGameReader::s_pxInstance->API_IsReady();
}
// match: 0x01095520
void Asura_Leaderboard_PreGameReader::FetchCurrentUser()
{
    Asura_Leaderboard_PreGameReader::s_pxInstance->API_FetchCurrentUser();
}







// match: 0x01095580
unsigned int Asura_Leaderboard_PreGameReader::GetUserUintStat(unsigned int uLeaderboard, unsigned int uColumn)
{
    if (!Asura_Leaderboard_System::Project_GetDataFormat(uLeaderboard, uColumn)) {
        return Asura_Leaderboard_PreGameReader::s_pxInstance->API_GetUserUintStat(uLeaderboard, uColumn);
    }

    ASURA_ASSERT(0, "incorrect stat format");
    return 0u;
}
// match: 0x01095670
float Asura_Leaderboard_PreGameReader::GetUserFloatStat(unsigned int uLeaderboard, unsigned int uColumn)
{
    if (Asura_Leaderboard_System::Project_GetDataFormat(uLeaderboard, uColumn) == ASURA_LB_DATAFORMAT_FLOAT) {
        return Asura_Leaderboard_PreGameReader::s_pxInstance->API_GetUserFloatStat(uLeaderboard, uColumn);
    }

    ASURA_ASSERT(0, "incorrect stat format");
    return 0.0f;
}
// match: 0x01095760
// Asura_Leaderboard_PreGameReader::OnStatsReady
void Asura_Leaderboard_PreGameReader::OnStatsReady()
{
    if (Asura_Leaderboard_PreGameReader::s_pfnStatsReadyCallback != NULL) {
        Asura_Leaderboard_PreGameReader::s_pfnStatsReadyCallback();
    }
}
// match: 0x010957C0
// Asura_Leaderboard::Asura_Leaderboard
Asura_Leaderboard::Asura_Leaderboard(unsigned int uLeaderboardIndex, bool bFriendsOnly)


    : m_bFriendsOnly(bFriendsOnly), m_uLeaderboardIndex(uLeaderboardIndex), m_uNumRows(0u), m_uFirstRow(0u), m_uViewOffset(0u), m_uTotalEntries(0xFFFFFFFF), m_bDataValid(false), m_bError(false), m_bFetchInProgress(false), m_bFetchQueued(false), m_bFetchLoggedInuser(false), m_uLoggedInUser(0xFFFFFFFF), m_pPlatformData(NULL), m_pPlatformPerUserData(NULL)
{
    m_uNumColumns = Asura_Leaderboard_System::Project_GetNumLeaderboardColumns(uLeaderboardIndex);














    m_pxData = new Asura_Leaderboard_Row[100];
    Asura_Mem::Set(m_pxData, 0, sizeof(Asura_Leaderboard_Row) * 100);
}
// match: 0x01095990
// Asura_Leaderboard::~Asura_Leaderboard
Asura_Leaderboard::~Asura_Leaderboard()
{
    delete[] m_pxData;
    if (Asura_Leaderboard::s_pxFetchingLeaderboard == this) {
        Asura_Leaderboard::s_pxFetchingLeaderboard = NULL;
    }
}
// pdbx: overlap: the first line entry of Asura_Leaderboard::Update is line 588, but line 862 is the first free one
// match: 0x01095A20
// Asura_Leaderboard::Update
void Asura_Leaderboard::Update()
{
    if (m_bError) {
        return;
    }
    if (Asura_Leaderboard::s_pxFetchingLeaderboard != NULL) {
        if (Asura_Leaderboard::s_pxFetchingLeaderboard->UpdateFetch()) {
            Asura_Leaderboard::s_pxFetchingLeaderboard = NULL;
        }
    }
    if (!m_bFetchInProgress && (m_bFetchQueued || (!m_bDataValid && !m_bError)) && Asura_Leaderboard::s_pxFetchingLeaderboard == NULL) {
        m_bFetchInProgress = API_FetchData();
        m_bFetchQueued = false;
        m_bDataValid = false;
        m_bError = false;
        if (m_bFetchInProgress) {
            Asura_Leaderboard::s_pxFetchingLeaderboard = this;
        }
    }
}
// match: 0x01095B40
// Asura_Leaderboard::UpdateFetch
bool Asura_Leaderboard::UpdateFetch()
{
    bool bDone = false;
    if (m_bFetchInProgress) {
        if (API_Update()) {
            m_bFetchInProgress = false;
            m_bDataValid = m_bError == 0;
            if (m_bFetchLoggedInuser && m_uLoggedInUser != 0xFFFFFFFF) {
                unsigned int uViewPos = 0u;
                unsigned int uCentre = Asura_Leaderboard_System::Project_GetRowsPerPage() >> 1;
                if (m_uLoggedInUser > uCentre) {
                    uViewPos = m_uLoggedInUser - uCentre;
                }
                SetViewPosition(uViewPos, 0u);
            }
            bDone = true;
        }
    }
    return bDone;
}
// pdbx: overlap: the first line entry of Asura_Leaderboard::GetNumAvailableRowsInPage is line 660, but line 915 is the first free one


























// match: 0x01095C50
// Asura_Leaderboard::GetNumAvailableRowsInPage
unsigned int Asura_Leaderboard::GetNumAvailableRowsInPage() const
{
    if (m_bDataValid && m_uTotalEntries != 0u) {

        ASURA_ASSERT(m_uNumRows > m_uViewOffset, "view offset past end of data");
        return Asura_Maths::Min<unsigned int>(Asura_Leaderboard_System::Project_GetRowsPerPage(), m_uNumRows - m_uViewOffset);
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 667
// pdbx: overlap: the first line entry of Asura_Leaderboard::SetViewPosition is line 672, but line 926 is the first free one
// match: 0x01095D70
// Asura_Leaderboard::SetViewPosition
void Asura_Leaderboard::SetViewPosition(unsigned int uPos, unsigned int uSuggestedPreFetch)
{
    if (m_bDataValid) {

        ASURA_ASSERT(m_uTotalEntries != uASURA_LEADERBOARD_INVALID_NUM_ENTRIES, "valid data should set total entries");
        uPos = Asura_Maths::Min<unsigned int>(uPos, m_uTotalEntries - 1);
        const unsigned int uEndOfRange = Asura_Maths::Min<unsigned int>(Asura_Leaderboard_System::Project_GetRowsPerPage() + uPos, m_uTotalEntries);
        if (uPos >= m_uFirstRow && uEndOfRange <= m_uFirstRow + m_uNumRows) {
            m_uViewOffset = uPos - m_uFirstRow;
            return;
        }
    }
    m_uViewOffset = 0u;
    if (m_uFirstRow != uPos) {
        int iSuggestedFirstRow = static_cast<int>(uPos - uSuggestedPreFetch);
        if (iSuggestedFirstRow <= 0) {
            iSuggestedFirstRow = 0;
        } else {
            if (static_cast<unsigned int>(iSuggestedFirstRow + 100) > m_uTotalEntries) {
                iSuggestedFirstRow = static_cast<int>(m_uTotalEntries - 100);
                if (iSuggestedFirstRow < 0) {
                    iSuggestedFirstRow = 0;
                }
            }
        }
        const unsigned int uSuggestedFirstRow = static_cast<unsigned int>(iSuggestedFirstRow);
        if (uSuggestedFirstRow + 100 <= uPos) {
            m_uFirstRow = uPos;
            m_bFetchLoggedInuser = false;
            m_bFetchQueued = true;
            m_uViewOffset = 0u;
            return;
        }
        m_uFirstRow = uSuggestedFirstRow;
        m_bFetchLoggedInuser = false;
        m_bFetchQueued = true;
        m_uViewOffset = uPos - uSuggestedFirstRow;
    }
}
// match: 0x01095FA0
// Asura_Leaderboard::PageUp
void Asura_Leaderboard::PageUp()
{
    const unsigned int uRowsPerPage = Asura_Leaderboard_System::Project_GetRowsPerPage();
    const unsigned int uCurViewPosition = GetViewPosition();
    if (uCurViewPosition > uRowsPerPage) {
        const unsigned int uNumPagesInMemory = 100 / uRowsPerPage;
        const unsigned int uNumPagesPreFetch = (uNumPagesInMemory >= 2u) ? (uNumPagesInMemory - 2u) : 0u;
        SetViewPosition(uCurViewPosition - uRowsPerPage, uNumPagesPreFetch * uRowsPerPage);
        return;
    }
    if (!IsOnFirstPage()) {
        SetViewPosition(0u, 0u);
    }
}
// match: 0x01096090
// Asura_Leaderboard::PageDown
void Asura_Leaderboard::PageDown()
{
    if (m_uTotalEntries == 0xFFFFFFFF) {
        return;
    }
    const unsigned int uRowsPerPage = Asura_Leaderboard_System::Project_GetRowsPerPage();
    if (IsOnLastPage()) {
        return;
    }
    const unsigned int uLastValidPosition = m_uTotalEntries - 1;
    const unsigned int uNewViewPosition = Asura_Maths::Min<unsigned int>(uLastValidPosition, GetViewPosition() + uRowsPerPage);
    SetViewPosition(uNewViewPosition, uRowsPerPage);
}
// pdbx: overlap: the first line entry of Asura_Leaderboard::IsOnFirstPage is line 776, but line 1012 is the first free one
// match: 0x010961A0
// Asura_Leaderboard::IsOnFirstPage
bool Asura_Leaderboard::IsOnFirstPage()
{
    return GetViewPosition() == 0;
} // pdbx: the closing brace's line entry is line 778
// pdbx: overlap: the first line entry of Asura_Leaderboard::IsOnLastPage is line 781, but line 1019 is the first free one
// match: 0x01096200
// Asura_Leaderboard::IsOnLastPage
bool Asura_Leaderboard::IsOnLastPage()
{
    return GetViewPosition() + GetNumAvailableRowsInPage() >= m_uTotalEntries;
} // pdbx: the closing brace's line entry is line 783
// pdbx: overlap: the first line entry of Asura_Leaderboard::FindLoggedInUser is line 786, but line 1026 is the first free one
// match: 0x01096270
// Asura_Leaderboard::FindLoggedInUser
void Asura_Leaderboard::FindLoggedInUser()
{
    m_bFetchLoggedInuser = true;
    m_bFetchQueued = true;
} // pdbx: the closing brace's line entry is line 789
// pdbx: overlap: the first line entry of Asura_Leaderboard::GetLoggedInUser is line 792, but line 1034 is the first free one
// match: 0x010962C0
// Asura_Leaderboard::GetLoggedInUser
unsigned int Asura_Leaderboard::GetLoggedInUser()
{
    return m_uLoggedInUser;
} // pdbx: the closing brace's line entry is line 794
// pdbx: overlap: the first line entry of Asura_Leaderboard::GetName is line 797, but line 1041 is the first free one























// match: 0x01096300
// Asura_Leaderboard::GetName
const wchar_t *Asura_Leaderboard::GetName(unsigned int uRowOffset) const
{
    ASURA_ASSERT(m_bDataValid, "no valid data, returning 0");
    if (!m_bDataValid) {
        return L"";
    }
    uRowOffset = uRowOffset + m_uViewOffset;

    ASURA_ASSERT(uRowOffset < m_uNumRows, "invalid row offset");
    return m_pxData[uRowOffset].m_awcName;
}
// match: 0x01096450
unsigned int Asura_Leaderboard::GetRank(unsigned int uRowOffset) const
{
    ASURA_ASSERT(m_bDataValid, "no valid data, returning 0");
    if (!m_bDataValid) {
        return 0u;
    }
    uRowOffset = uRowOffset + m_uViewOffset;

    ASURA_ASSERT(uRowOffset < m_uNumRows, "invalid row offset");
    return m_pxData[uRowOffset].m_uRank;
}
// match: 0x010965A0
float Asura_Leaderboard::GetData(unsigned int uRowOffset, unsigned int uColumn) const
{
    ASURA_ASSERT(m_bDataValid, "no valid data, returning 0");
    if (!m_bDataValid) {
        return 0.0f;
    }

    ASURA_ASSERT(uColumn < m_uNumColumns, "invalid leaderboard column");
    uRowOffset = uRowOffset + m_uViewOffset;
    ASURA_ASSERT(uRowOffset < m_uNumRows, "invalid row offset");
    return m_pxData[uRowOffset].m_afData[uColumn];
}
// match: 0x01096750
void Asura_Leaderboard::SetData(unsigned int uRow, unsigned int uColumn, float fData)
{
    ASURA_ASSERT(uColumn < m_uNumColumns, "invalid leaderboard column");
    ASURA_ASSERT(uRow < m_uNumRows, "invalid row offset");
    m_pxData[uRow].m_afData[uColumn] = fData;
}
// match: 0x01096880
void Asura_Leaderboard::SetASCIINameAndRank(unsigned int uRow, const char *szName, unsigned int uRank)
{
    ASURA_ASSERT(uRow < m_uNumRows, "invalid row offset");
    ASURA_ASSERT(strlen(szName) < ASURA_LOBBY_PLAYER_NAME_BUFFER_SIZE, "player name too long");
    Asura_PrintfToBfr(m_pxData[uRow].m_awcName, L"%S", ASURA_LOBBY_PLAYER_NAME_BUFFER_SIZE, true, szName);
    m_pxData[uRow].m_uRank = uRank;
}
// match: 0x010969E0
void Asura_Leaderboard::SetUCS2NameAndRank(unsigned int uRow, const wchar_t *wszName, unsigned int uRank)
{
    ASURA_ASSERT(uRow < m_uNumRows, "invalid row offset");
    ASURA_ASSERT(wcslen(wszName) < ASURA_LOBBY_PLAYER_NAME_BUFFER_SIZE, "player name too long");
    Asura_PrintfToBfr(m_pxData[uRow].m_awcName, L"%s", ASURA_LOBBY_PLAYER_NAME_BUFFER_SIZE, true, wszName);
    m_pxData[uRow].m_uRank = uRank;
}
// match: 0x01096B50
void Asura_Leaderboard::SetUTF8NameAndRank(unsigned int uRow, const char *szName, unsigned int uRank)
{
    ASURA_ASSERT(uRow < m_uNumRows, "invalid row offset");
    Asura_StringUtil::UTF8ToUTF16(szName, m_pxData[uRow].m_awcName, ASURA_LOBBY_PLAYER_NAME_BUFFER_SIZE);
    m_pxData[uRow].m_uRank = uRank;
}
// match: 0x01096C40
// Asura_Leaderboard::SortData
void Asura_Leaderboard::SortData()
{
    Asura_SortAndSearch::Qsort(m_pxData, m_uNumRows, sizeof(Asura_Leaderboard_Row), Asura_SortAndSearch::SortAscendingUint);
}
// match: 0x01096CB0
// Asura_Leaderboard::UpdateDebugOutput
void Asura_Leaderboard::UpdateDebugOutput()
{
    const char *szFecthing = "None";
    if (Asura_Leaderboard::s_pxFetchingLeaderboard == this) {
        szFecthing = "Current leaderboard";
    } else if (Asura_Leaderboard::s_pxFetchingLeaderboard != NULL) {
        szFecthing = "Other leaderboard";
    }
    Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFF, 0, "Fetching: %s", szFecthing);
    const unsigned int uDisplay0 = m_uFirstRow + m_uViewOffset;
    unsigned int uDisplay1 = uDisplay0 + Asura_Leaderboard_System::Project_GetRowsPerPage() - 1;
    if (uDisplay1 >= m_uTotalEntries) {
        uDisplay1 = m_uTotalEntries - 1;
    }
    Asura_StringBuffer<256> xBuffer("%u: cols: num = %u   rows: total = %d  loaded: num = %u  first = %u  viewoff: %u", ASURA_FORMATSTRING, m_uLeaderboardIndex, m_uNumColumns, m_uTotalEntries, m_uNumRows, m_uFirstRow, m_uViewOffset);
    Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFF, 0, xBuffer.GetString());
    Asura_StringBuffer<256> xBuffer2("%u: page: %u -> %u  %s%s%s%s%s", ASURA_FORMATSTRING, m_uLeaderboardIndex, uDisplay0, uDisplay1, m_bDataValid ? "valid " : "", m_bError ? "error " : "", m_bFetchInProgress ? "fetch " : "", m_bFetchQueued ? "queued " : "", m_bFriendsOnly ? "friend " : "");
    Asura_DebugText::AddDefaultTextBlock(0xFFFFFFFF, 0, xBuffer2.GetString());
}

// pdbx: globals the PDB places in Asura_Leaderboards.obj (their lines are not recorded):
//   0x01BCEFED  bool Asura_Leaderboard_System::s_bShowDebugOutput;
//   0x01BCEFEE  bool Asura_Leaderboard_System::s_bError;
//   0x01BCEFEF  bool Asura_Leaderboard_System::s_bFriendsOnly;
//   0x01BCEFF0  Asura_Leaderboard *Asura_Leaderboard::s_pxFetchingLeaderboard;
//   0x01BCEFF4  Asura_Leaderboard_PreGameReader *Asura_Leaderboard_PreGameReader::s_pxInstance;
//   0x01BCEFF8  Asura_Leaderboard_System *Asura_Leaderboard_System::s_pxInstance;
//   0x01BCEFFC  Asura_Leaderboard **Asura_Leaderboard_System::s_ppxFriendsLeaderboards;
//   0x01BCF000  unsigned int Asura_Leaderboard_System::s_uCurrentLeaderboard;
//   0x01BCF004  Asura_Leaderboard *Asura_Leaderboard_System::s_pxLeaderboard;
//   0x01BCF008  Asura_Leaderboard **Asura_Leaderboard_System::s_ppxLeaderboards;
//   0x01BCF014  void (__cdecl *Asura_Leaderboard_PreGameReader::s_pfnStatsReadyCallback)();

// pdbx: functions the PDB places in Asura_Leaderboards.obj whose lines are in other files (or that have none):
//   0x01097CB0  Asura_ClassFactory_Base::Create_Internal<Asura_Leaderboard_System>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:415
//   0x01097F10  Asura_ClassFactory_Base::Create_Internal<Asura_Leaderboard_PreGameReader>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:415
//   0x01096FB0  Asura_AbstractClassFactory<Asura_Leaderboard_System>::Asura_AbstractClassFactory<Asura_Leaderboard_System>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:622
//   0x01097010  Asura_AbstractClassFactory<Asura_Leaderboard_PreGameReader>::Asura_AbstractClassFactory<Asura_Leaderboard_PreGameReader>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:622
//   0x01097070  Asura_AbstractClassFactory<Asura_Leaderboard_System>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:716
//   0x010970E0  Asura_AbstractClassFactory<Asura_Leaderboard_PreGameReader>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:716
//   0x01097150  Asura_NetAPIManager::InstanceHelper::Set<Asura_Leaderboard_System>  c:\sourcecode\asura_root\asura\independent\network\online\api\asura_netapimanager.h:58
//   0x01097B00  Asura_NetAPIManager::InstanceHelper::Set<Asura_Leaderboard_PreGameReader>  c:\sourcecode\asura_root\asura\independent\network\online\api\asura_netapimanager.h:58
//   0x010971F0  Asura_NetAPIManager::InstanceHelper::Clear<Asura_Leaderboard_System>  c:\sourcecode\asura_root\asura\independent\network\online\api\asura_netapimanager.h:65
//   0x01097BA0  Asura_NetAPIManager::InstanceHelper::Clear<Asura_Leaderboard_PreGameReader>  c:\sourcecode\asura_root\asura\independent\network\online\api\asura_netapimanager.h:65
//   0x010935B0  Asura_Leaderboard_System::Duplicate  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:57
//   0x01093670  Asura_Leaderboard_System::GetClassFactory  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:57
//   0x01093F80  Asura_Leaderboard_System::IsInitialised  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:68
//   0x010941C0  Asura_Leaderboard_System::GetCurrentLeaderboardIndex  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:72
//   0x01094200  Asura_Leaderboard_System::GetFriendsOnly  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:73
//   0x01095260  Asura_Leaderboard_PreGameReader::Duplicate  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:140
//   0x01095320  Asura_Leaderboard_PreGameReader::GetClassFactory  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:140
//   0x010940B0  Asura_Leaderboard::HasErrorOccurred  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:178
//   0x01094750  Asura_Leaderboard::ResetErrorFlag  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:179
//   0x01094650  Asura_Leaderboard::IsCurrentPagePending  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:180
//   0x01094550  Asura_Leaderboard::GetTotalEntries  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:184
//   0x01095000  Asura_Leaderboard::GetViewPosition  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:185
//   0x01093FC0  Asura_Leaderboard::PostCreate  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:211
//   0x01094470  Asura_Leaderboard::PreDestruction  c:\sourcecode\asura_root\asura\independent\network\online\asura_leaderboards.h:212
//   0x01098170  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x01097C40  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x010936F0  Asura_AbstractClassFactory<Asura_Leaderboard_System>::~Asura_AbstractClassFactory<Asura_Leaderboard_System>  (no line entries)
//   0x01093740  Asura_Leaderboard_System::`scalar deleting destructor'  (no line entries)
//   0x010953A0  Asura_AbstractClassFactory<Asura_Leaderboard_PreGameReader>::~Asura_AbstractClassFactory<Asura_Leaderboard_PreGameReader>  (no line entries)
//   0x010953F0  Asura_Leaderboard_PreGameReader::`scalar deleting destructor'  (no line entries)
//   0x01095920  Asura_Leaderboard::`scalar deleting destructor'  (no line entries)
//   0x018FFD70  `Asura_Leaderboard_System::GetClassFactory'::`2'::`dynamic atexit destructor for 'xClassFactory''  (no line entries)
//   0x018FFDC0  `Asura_Leaderboard_PreGameReader::GetClassFactory'::`2'::`dynamic atexit destructor for 'xClassFactory''  (no line entries)
