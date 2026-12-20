#include "Cheat/Sniper2_Cheat_System.h"
#include "Cheat/Sniper2_Cheat_Functions.h"
#include "Collections/Asura_Collection_Map.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_Assert.h"






























// data: 0x01E6A9C4
Asura_Collection_Map<unsigned int, bool *> Sniper2_Cheat_System::s_xAllCheats;
// match: 0x017B76A0
// Sniper2_Cheat_System::Initialise
void Sniper2_Cheat_System::Initialise()
{
    Sniper2_Cheat_System::s_xAllCheats.Reserve(16u);

    Sniper2_Cheat_System::RegisterCheat(0x0C096CB3u, L"Cheat.Global.KillAll", false);
    Sniper2_Cheat_System::RegisterCheat(0x80D32554u, L"Cheat.Global.KillAllForever", false);

    Sniper2_Cheat_System::RegisterCheat(0xBCF30A48u, L"Cheat.Player.ImmunityToDamage", false);
    Sniper2_Cheat_System::RegisterCheat(0x748AC734u, L"Cheat.Player.InfiniteAmmo", false);
    Sniper2_Cheat_System::RegisterCheat(0x16635532u, L"Cheat.Player.SilentFootsteps", false);
    Sniper2_Cheat_System::RegisterCheat(0xB902289Bu, L"Cheat.Player.Invisible", false);
    Sniper2_Cheat_System::RegisterCheat(0x745C0D4Cu, L"Cheat.Player.ShowCoordinates", false);

    Sniper2_Cheat_System::RegisterCheat(0xEA392A61u, L"Cheat.AI.ImmunityToDamage", false);
}
// match: 0x017B77C0
// Sniper2_Cheat_System::Update
void Sniper2_Cheat_System::Update()
{
    if (Sniper2_Cheat_System::IsCheatActive(0x0C096CB3u)) {
        Sniper2_Cheat_Functions::KillAll();
        Sniper2_Cheat_System::SetCheatActive(0x0C096CB3u, false);
    }
    if (Sniper2_Cheat_System::IsCheatActive(0x80D32554u)) {
        Sniper2_Cheat_Functions::KillAll();
    }
}


// match: 0x017B7850
// Sniper2_Cheat_System::Shutdown
void Sniper2_Cheat_System::Shutdown()
{
    for (CheatCollection::Iterator xIt = Sniper2_Cheat_System::s_xAllCheats.BeginIteration(); xIt.IsIterating(); xIt.Next()) {
        delete xIt.GetData();
    }
    Sniper2_Cheat_System::s_xAllCheats.Release();
}


// match: 0x017B7930
// Sniper2_Cheat_System::RegisterCheat
bool Sniper2_Cheat_System::RegisterCheat(const unsigned int uCheatHashID, const wchar_t *wszConsoleVarName, const bool bIsActiveByDefault)
{
    if (Sniper2_Cheat_System::s_xAllCheats.Contains(uCheatHashID) || Asura_CommandConsole::VarExists(wszConsoleVarName)) {

        ASURA_ASSERT(false, "Cheat registered twice or duplicate names");
        return false;
    }

    bool *pbCheatFlag = new bool;
    if (pbCheatFlag == NULL) {

        return false;
    }

    *pbCheatFlag = bIsActiveByDefault;

    CheatCollection::Iterator xIt = Sniper2_Cheat_System::s_xAllCheats.InsertReturningIterator(uCheatHashID, pbCheatFlag);
    if (!xIt.IsValid()) {
        ASURA_ASSERT(false, "Too many cheats!");
        return false;
    }

    if (!Asura_CommandConsole::AddVar(wszConsoleVarName, pbCheatFlag).SetRemoveType(Asura_CommandConsole::REMOVE_AT_RESET).IsValid()) {

        ASURA_ASSERT(false, "Failed to add console var for cheat");
        return false;
    }

    return true;
}

// match: 0x017B7BC0
// Sniper2_Cheat_System::IsCheatActive
bool Sniper2_Cheat_System::IsCheatActive(const unsigned int uCheatHashID)
{
    CheatCollection::Iterator xIt = Sniper2_Cheat_System::s_xAllCheats.FindIterator(uCheatHashID);
    if (xIt.IsValid()) {
        return *xIt.GetData();
    }
    return false;
}

// match: 0x017B7C70
// Sniper2_Cheat_System::SetCheatActive
void Sniper2_Cheat_System::SetCheatActive(const unsigned int uCheatHashID, const bool bActive)
{
    CheatCollection::Iterator xIt = Sniper2_Cheat_System::s_xAllCheats.FindIterator(uCheatHashID);
    if (xIt.IsValid()) {
        *xIt.GetData() = bActive;
    }
}
