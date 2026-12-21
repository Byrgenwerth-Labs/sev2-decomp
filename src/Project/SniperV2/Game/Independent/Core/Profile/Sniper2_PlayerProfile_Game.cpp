#include "Core/Profile/Sniper2_PlayerProfile_Game.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Time_System.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Profile/Sniper2_PlayerProfile_Sound.h"
#include "Core/Sniper2_Settings.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "FrontEnd/SinglePlayer/Sniper2_FrontEnd_SinglePlayer_Mission_Select.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Shakes/Asura_Shake_System.h"
#include "Sound/Asura_Dialogue_System.h"

// data: 0x01E63E08
unsigned int Sniper2_GeneralGameSettings::s_auNewWeaponUnlocks[32];






























// match: 0x0150A400
Sniper2_GeneralGameSettings::Sniper2_GeneralGameSettings()
    : m_uFirstPlayDay(0u), m_uFirstPlayMonth(0u), m_uFirstPlayYear(0u), m_uSPCampaignCurrentMission(0u), m_uSPCampaignLatestUnlockedMission(0u), m_uCoopCampaignCurrentMission(0u), m_uCoopCampaignLatestUnlockedMission(0u), m_bSubtitles(true), m_bRumbles(true), m_bTutorialsEnabled(true), m_uNumberOfCodeControlledPrompts(9u), m_uDifficultyBPHash(0xBFBE8F75), m_uDifficultyAIBPHash(0xBFBE8F75), m_uDifficultyWeaponBPHash(0xBFBE8F75), m_uDifficultyTacticalBPHash(0xBFBE8F75), m_uDifficultyCoopBPHash(0xBFBE8F75), m_uDifficultyCoopAIBPHash(0xBFBE8F75), m_uDifficultyCoopWeaponBPHash(0xBFBE8F75), m_uDifficultyCoopTacticalBPHash(0xBFBE8F75)
{
}
// match: 0x0150A570
void Sniper2_GeneralGameSettings::AddConsoleCommands()
{
    Asura_CommandConsole::AddCmd(L"Profile.CMD.GetCurrentCoopDifficulty", Sniper2_GeneralGameSettings::Cmd_GetCurrentCoopDifficulty);
    Asura_CommandConsole::AddCmd(L"Profile.CMD.GetCurrentDifficulty", Sniper2_GeneralGameSettings::Cmd_GetCurrentDifficulty);
    Asura_CommandConsole::AddCmd(L"Profile.CMD.GetCurrentCoopDifficultyString", Sniper2_GeneralGameSettings::Cmd_GetCurrentCoopDifficultyString);
    Asura_CommandConsole::AddCmd(L"Profile.CMD.GetCurrentDifficultyString", Sniper2_GeneralGameSettings::Cmd_GetCurrentDifficultyString);
    Asura_CommandConsole::AddCmd(L"Profile.CMD.NewWeaponUnlocked", Sniper2_GeneralGameSettings::Cmd_NewWeaponUnlocked);
    Asura_CommandConsole::AddCmd(L"Profile.CMD.NewWeaponPop", Sniper2_GeneralGameSettings::Cmd_NewWeaponPop);
    Asura_CommandConsole::AddCmd(L"Profile.Cheat.UnlockAll", Sniper2_GeneralGameSettings::Cmd_CheatUnlock);
}
// match: 0x0150A660
void Sniper2_GeneralGameSettings::AddConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Profile.TutorialsEnabled", &m_bTutorialsEnabled);
}
// match: 0x0150A6C0
void Sniper2_GeneralGameSettings::SetLocalToDefaults()
{
    m_bSubtitles = true;
    m_bRumbles = true;




    m_bTutorialsEnabled = true;


    m_uNumberOfCodeControlledPrompts = 9u;

    for (unsigned int u = 0u; u < m_uNumberOfCodeControlledPrompts; u = u + 1) {

        m_abTutorialPromptsDisplayed[u] = false;
    }

    Asura_Mem::Set(m_abBottlesFound, 0, uNUM_BOTTLES);
    Asura_Mem::Set(m_abGoldFound, 0, uNUM_GOLD);
    Asura_Mem::Set(m_abLevelsOnHard, 0, uNUM_LEVELS);
    Asura_Mem::Set(m_abOWLevels, 0, uNUM_OW_LEVELS);
    Asura_Mem::Set(m_auWeaponUnlocks, 0, uNUM_WEAPON_UNLOCKS * sizeof(unsigned int));
    Asura_Mem::Set(m_auLevelHighestScore, 0, uNUM_LEVELS * sizeof(unsigned int));

    UnlockWeaponsFromBP(0x6CAD882E);
    ClearRecentUnlockWeapons();

    const Asura_Time &xTime = Asura_Time_System::GetCurrentDateAndTime();
    m_uFirstPlayDay = xTime.m_ucDayOfMonth;
    m_uFirstPlayMonth = xTime.m_ucMonth;
    m_uFirstPlayYear = xTime.m_usYear;

    m_uSPCampaignCurrentMission = 0u;
    m_uSPCampaignLatestUnlockedMission = 0u;
    m_uCoopCampaignCurrentMission = 0u;
    m_uCoopCampaignLatestUnlockedMission = 0u;
}
// match: 0x0150A8B0
bool Sniper2_GeneralGameSettings::Cmd_CheatUnlock(bool bHelp)
{
    if (!bHelp) {

        Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().UnlockWeaponsFromBP(0xD173AA45);
    }
    return true;
}
// match: 0x0150A920
void Sniper2_GeneralGameSettings::ClearRecentUnlockWeapons()
{
    Asura_Mem::Set(Sniper2_GeneralGameSettings::s_auNewWeaponUnlocks, 0, uNUM_WEAPON_UNLOCKS * sizeof(unsigned int));
}
// match: 0x0150A980
void Sniper2_GeneralGameSettings::UnlockWeaponsFromBP(unsigned int uLoadoutBP)
{
    ClearRecentUnlockWeapons();
    Asura_Collection_Vector<unsigned int> xItemHashes(static_cast<Asura_CollectionHelper_Allocation *>(NULL));
    const Asura_Blueprint *pxLoadout = Asura_Blueprint_System::GetBlueprintByHashID(0x1410F8A8, uLoadoutBP);
    if (pxLoadout != NULL) {

        unsigned int uItems = pxLoadout->EnumerateParamsIntoCollection<unsigned int>("Rifle", 2u, xItemHashes);
        for (unsigned int u = 0u; u < uItems; u = u + 1) {

            UnlockWeapon(xItemHashes[u]);
        }
        xItemHashes.Clear();
        uItems = pxLoadout->EnumerateParamsIntoCollection<unsigned int>("Pistol", 2u, xItemHashes);
        for (unsigned int u = 0u; u < uItems; u = u + 1) {

            UnlockWeapon(xItemHashes[u]);
        }
        xItemHashes.Clear();
        uItems = pxLoadout->EnumerateParamsIntoCollection<unsigned int>("SMG", 2u, xItemHashes);
        for (unsigned int u = 0u; u < uItems; u = u + 1) {

            UnlockWeapon(xItemHashes[u]);
        }
        xItemHashes.Clear();
        uItems = pxLoadout->EnumerateParamsIntoCollection<unsigned int>("Item", 2u, xItemHashes);
        for (unsigned int u = 0u; u < uItems; u = u + 1) {

            UnlockWeapon(xItemHashes[u]);
        }
        xItemHashes.Clear();
    }
}
// match: 0x0150ABF0
void Sniper2_GeneralGameSettings::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    xReadHelper.ReadAndCheckVersion(CURRENT_CHUNK_VERSION, 0xFFFFFFFF);

    if (xReadHelper.GetVersion() < MINIMUM_CHUNK_VERSION) {

        ASURA_ASSERT(0, "Unhandled Game General Settings Version.");
        return;
    }

    xReadHelper.Read(20u, m_uNumberOfCodeControlledPrompts);

    for (unsigned int u = 0u; u < m_uNumberOfCodeControlledPrompts; u = u + 1) {

        xReadHelper.Read(20u, m_abTutorialPromptsDisplayed[u]);
    }

    xReadHelper.Read(19u, m_bTutorialsEnabled);
    xReadHelper.Read(13u, m_bSubtitles);
    xReadHelper.Read(22u, m_bRumbles);
    Asura_ReadFromStream_Array_Wrapper<bool> xBottles(uNUM_BOTTLES, m_abBottlesFound);
    xReadHelper.Read(14u, xBottles);
    Asura_ReadFromStream_Array_Wrapper<bool> xGold(uNUM_GOLD, m_abGoldFound);
    xReadHelper.Read(28u, xGold);
    xReadHelper.Read(15u, m_uFirstPlayDay);
    xReadHelper.Read(15u, m_uFirstPlayMonth);
    xReadHelper.Read(15u, m_uFirstPlayYear);
    xReadHelper.Read(16u, m_uSPCampaignCurrentMission);
    xReadHelper.Read(18u, m_uSPCampaignLatestUnlockedMission);
    xReadHelper.Read(18u, m_uCoopCampaignCurrentMission);
    xReadHelper.Read(18u, m_uCoopCampaignLatestUnlockedMission);

    xReadHelper.Read(17u, m_uDifficultyBPHash);
    xReadHelper.Read(17u, m_uDifficultyAIBPHash);
    xReadHelper.Read(17u, m_uDifficultyWeaponBPHash);
    xReadHelper.Read(17u, m_uDifficultyTacticalBPHash);
    xReadHelper.Read(17u, m_uDifficultyCoopBPHash);
    xReadHelper.Read(17u, m_uDifficultyCoopAIBPHash);
    xReadHelper.Read(17u, m_uDifficultyCoopWeaponBPHash);
    xReadHelper.Read(17u, m_uDifficultyCoopTacticalBPHash);

    unsigned int uNumberOfObjectivesToDisplay = 0u;
    unsigned int uNumberOfCompletedObjectives = 0u;
    xReadHelper.ReadOld(21u, 25u, uNumberOfObjectivesToDisplay);
    xReadHelper.ReadOld(21u, 25u, uNumberOfCompletedObjectives);
    Asura_ReadFromStream_Array_Wrapper<bool> xLevelsOnHard(uNUM_LEVELS, m_abLevelsOnHard);
    xReadHelper.Read(23u, xLevelsOnHard);
    Asura_ReadFromStream_Array_Wrapper<bool> xOWLevels(uNUM_OW_LEVELS, m_abOWLevels);
    xReadHelper.Read(24u, xOWLevels);
    Asura_ReadFromStream_Array_Wrapper<unsigned int> xUnlocks(uNUM_WEAPON_UNLOCKS, m_auWeaponUnlocks);
    xReadHelper.Read(26u, xUnlocks);
    Asura_ReadFromStream_Array_Wrapper<unsigned int> xLevelHighestScore(uNUM_LEVELS, m_auLevelHighestScore);
    xReadHelper.Read(27u, xLevelHighestScore);
}
// match: 0x0150B170
void Sniper2_GeneralGameSettings::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << static_cast<unsigned int>(CURRENT_CHUNK_VERSION);

    xStream << m_uNumberOfCodeControlledPrompts;
    for (unsigned int u = 0u; u < m_uNumberOfCodeControlledPrompts; u = u + 1) {

        xStream << m_abTutorialPromptsDisplayed[u];
    }

    xStream << m_bTutorialsEnabled;
    xStream << m_bSubtitles;
    xStream << m_bRumbles;
    Asura_WriteToStream_Array_Wrapper<bool> xBottles(uNUM_BOTTLES, m_abBottlesFound);
    xStream << xBottles;
    Asura_WriteToStream_Array_Wrapper<bool> xGold(uNUM_GOLD, m_abGoldFound);
    xStream << xGold;
    xStream << m_uFirstPlayDay;
    xStream << m_uFirstPlayMonth;
    xStream << m_uFirstPlayYear;
    xStream << m_uSPCampaignCurrentMission;
    xStream << m_uSPCampaignLatestUnlockedMission;
    xStream << m_uCoopCampaignCurrentMission;
    xStream << m_uCoopCampaignLatestUnlockedMission;

    xStream << m_uDifficultyBPHash;
    xStream << m_uDifficultyAIBPHash;
    xStream << m_uDifficultyWeaponBPHash;
    xStream << m_uDifficultyTacticalBPHash;
    xStream << m_uDifficultyCoopBPHash;
    xStream << m_uDifficultyCoopAIBPHash;
    xStream << m_uDifficultyCoopWeaponBPHash;
    xStream << m_uDifficultyCoopTacticalBPHash;

    Asura_WriteToStream_Array_Wrapper<bool> xLevelsOnHard(uNUM_LEVELS, m_abLevelsOnHard);
    xStream << xLevelsOnHard;
    Asura_WriteToStream_Array_Wrapper<bool> xOWLevels(uNUM_OW_LEVELS, m_abOWLevels);
    xStream << xOWLevels;
    Asura_WriteToStream_Array_Wrapper<unsigned int> xUnlocks(uNUM_WEAPON_UNLOCKS, m_auWeaponUnlocks);
    xStream << xUnlocks;
    Asura_WriteToStream_Array_Wrapper<unsigned int> xLevelHighestScore(uNUM_LEVELS, m_auLevelHighestScore);
    xStream << xLevelHighestScore;
}
// match: 0x0150B570
bool Sniper2_GeneralGameSettings::GetBottleFound(unsigned int uBottleIndex) const
{
    if (uBottleIndex >= uNUM_BOTTLES) {

        ASURA_ASSERT(0, "Sniper2_GeneralGameSettings::GetBottleFound bottle index out of range");
        return false;
    }
    return m_abBottlesFound[uBottleIndex];
}
// match: 0x0150B630
unsigned int Sniper2_GeneralGameSettings::GetNumBottlesFound() const
{
    unsigned int uNumFound = 0u;
    for (unsigned int u = 0u; u < uNUM_BOTTLES; u = u + 1) {

        if (GetBottleFound(u)) {

            uNumFound = uNumFound + 1;
        }
    }
    return uNumFound;
}
// match: 0x0150B6D0
void Sniper2_GeneralGameSettings::FindBottle(unsigned int uBottleIndex)
{
    if (uBottleIndex >= uNUM_BOTTLES) {

        ASURA_ASSERT(0, "Sniper2_GeneralGameSettings::FindBottle bottle index out of range");
        return;
    }
    if (!m_abBottlesFound[uBottleIndex]) {

        m_abBottlesFound[uBottleIndex] = true;

        Sniper2_FrontEnd_SinglePlayer_Mission_Select::CalculateBottlesCollected();
    }
}
// match: 0x0150B7B0
bool Sniper2_GeneralGameSettings::GetGoldFound(unsigned int uGoldIndex) const
{
    if (uGoldIndex >= uNUM_GOLD) {

        ASURA_ASSERT(0, "Sniper2_GeneralGameSettings::GetGoldFound Gold index out of range");
        return false;
    }
    return m_abGoldFound[uGoldIndex];
}
// match: 0x0150B870
unsigned int Sniper2_GeneralGameSettings::GetNumGoldFound() const
{
    unsigned int uNumFound = 0u;
    for (unsigned int u = 0u; u < uNUM_GOLD; u = u + 1) {

        if (GetGoldFound(u)) {

            uNumFound = uNumFound + 1;
        }
    }
    return uNumFound;
}
// match: 0x0150B910
void Sniper2_GeneralGameSettings::FindGold(unsigned int uGoldIndex)
{
    if (uGoldIndex >= uNUM_GOLD) {

        ASURA_ASSERT(0, "Sniper2_GeneralGameSettings::FindGold Gold index out of range");
        return;
    }
    if (!m_abGoldFound[uGoldIndex]) {

        m_abGoldFound[uGoldIndex] = true;

        Sniper2_FrontEnd_SinglePlayer_Mission_Select::CalculateGoldCollected();
    }
}
// match: 0x0150B9F0
void Sniper2_GeneralGameSettings::ApplySettings()
{
    Asura_Dialogue_System::SetShowSubtitles(m_bSubtitles);

    if (Asura_Shake_System::IsRumbleActive() != m_bRumbles) {

        Asura_Shake_System::SetRumbleActive(m_bRumbles);
        if (!m_bRumbles) Asura_Shake_System::StopAllShakes();
    }
}
// match: 0x0150BB60
void Sniper2_GeneralGameSettings::SetCampaignCurrentMission(unsigned int uMissionHash)
{
    if (Sniper2_Settings::IsSinglePlayer()) {
        unsigned int uLastUnlockedMission; int iLastMissionUnlockedOrder; int iNewMissionUnlockedOrder;
        uLastUnlockedMission = GetSPCampaignLatestUnlockedMission();
        iLastMissionUnlockedOrder = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uLastUnlockedMission, false);
        iNewMissionUnlockedOrder = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uMissionHash, false);
        SetSPCampaignCurrentMission(uMissionHash);
        if (iNewMissionUnlockedOrder > iLastMissionUnlockedOrder) {

            SetSPCampaignLatestUnlockedMission(uMissionHash);
        }

        Sniper2_FrontEnd_SinglePlayer_Mission_Select::SetMissionIndex(iNewMissionUnlockedOrder);

    } else {
        unsigned int uLastUnlockedMission; int iLastMissionUnlockedOrder; int iNewMissionUnlockedOrder;
        uLastUnlockedMission = GetCoopCampaignLatestUnlockedMission();
        iLastMissionUnlockedOrder = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uLastUnlockedMission, true);
        iNewMissionUnlockedOrder = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(uMissionHash, true);
        SetCoopCampaignCurrentMission(uMissionHash);
        if (iNewMissionUnlockedOrder > iLastMissionUnlockedOrder) {

            SetCoopCampaignLatestUnlockedMission(uMissionHash);
        }
    }
}
// match: 0x0150BE90
int Sniper2_GeneralGameSettings::GetLatestMissionIndex() const
{
    int iSPIndex = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(m_uSPCampaignLatestUnlockedMission, false);
    int iCoopIndex = Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(m_uCoopCampaignLatestUnlockedMission, false);

    return Asura_Maths::Max<int>(iSPIndex, iCoopIndex);
}

// match: 0x0150BF80
bool Sniper2_GeneralGameSettings::GetLevelCompletedOnHard(int iIndex) const
{
    if (iIndex >= 0 && iIndex < 11) {

        return m_abLevelsOnHard[iIndex];
    }
    ASURA_ASSERT(0, "Sniper2_GeneralGameSettings::GetLevelCompletedOnHard - invalid index");
    return false;
}
// match: 0x0150C050
void Sniper2_GeneralGameSettings::SetLevelCompletedOnHard(int iIndex)
{
    if (iIndex >= 0 && iIndex < 11) {

        m_abLevelsOnHard[iIndex] = true;

    } else {

        ASURA_ASSERT(0, "Sniper2_GeneralGameSettings::SetLevelCompletedOnHard - invalid index");
    }
}
// match: 0x0150C120
bool Sniper2_GeneralGameSettings::GetOverWatchLevelComplete(int iIndex) const
{
    if (iIndex >= 0 && iIndex < 3) {

        return m_abOWLevels[iIndex];
    }
    ASURA_ASSERT(0, "Sniper2_GeneralGameSettings::GetOverWatchLevelComplete - invalid index");
    return false;
}
// match: 0x0150C1F0
void Sniper2_GeneralGameSettings::SetOverWatchLevelComplete(int iIndex)
{
    if (iIndex >= 0 && iIndex < 3) {

        m_abOWLevels[iIndex] = true;

    } else {

        ASURA_ASSERT(0, "Sniper2_GeneralGameSettings::SetOverWatchLevelComplete - invalid index");
    }
}
// match: 0x0150C2C0
void Sniper2_GeneralGameSettings::UnlockWeapon(unsigned int uWeaponHash)
{
    for (unsigned int u = 0u; u < uNUM_WEAPON_UNLOCKS; u = u + 1) {

        if (m_auWeaponUnlocks[u] == uWeaponHash) {

            return;
        }
        if (m_auWeaponUnlocks[u] == 0u) {

            m_auWeaponUnlocks[u] = uWeaponHash;
            for (unsigned int v = 0u; v < uNUM_WEAPON_UNLOCKS; v = v + 1) {

                if (m_auWeaponUnlocks[v] == uWeaponHash) {

                    break;
                }
                if (Sniper2_GeneralGameSettings::s_auNewWeaponUnlocks[v] == 0u) {

                    Sniper2_GeneralGameSettings::s_auNewWeaponUnlocks[v] = uWeaponHash;
                    break;
                }
            }
            return;
        }
    }
    ASURA_ASSERT(0, "could not unlock weapon - max number unlocked already");
}
// match: 0x0150C440
bool Sniper2_GeneralGameSettings::IsWeaponUnlocked(unsigned int uWeaponHash) const
{
    const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, uWeaponHash);
    if (pxWeaponBP == NULL) {

        pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, uWeaponHash);
    }
    if (pxWeaponBP != NULL) {

        for (unsigned int u = 0u; u < uNUM_WEAPON_UNLOCKS; u = u + 1) {


            if (m_auWeaponUnlocks[u] == uWeaponHash || pxWeaponBP->IsChildOf(0u, m_auWeaponUnlocks[u], false)) {

                return true;
            }
        }
    }
    return false;
}
// match: 0x0150C530
bool Sniper2_GeneralGameSettings::IsWeaponNewlyUnlocked(unsigned int uWeaponHash) const
{
    const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, uWeaponHash);
    if (pxWeaponBP != NULL) {

        for (unsigned int u = 0u; u < uNUM_WEAPON_UNLOCKS; u = u + 1) {


            if (Sniper2_GeneralGameSettings::s_auNewWeaponUnlocks[u] == uWeaponHash || pxWeaponBP->IsChildOf(0x9372777F, Sniper2_GeneralGameSettings::s_auNewWeaponUnlocks[u], false)) {

                return true;
            }
        }
    }
    return false;
}
// match: 0x0150C600
unsigned int Sniper2_GeneralGameSettings::GetLevelHighestScore(int iIndex) const
{
    if (iIndex >= 0 && iIndex < 11) {

        return m_auLevelHighestScore[iIndex];
    }
    ASURA_ASSERT(0, "Sniper2_GeneralGameSettings::GetLevelHighestScore - invalid index");
    return 0u;
}
// match: 0x0150C6D0
void Sniper2_GeneralGameSettings::SetLevelHighestScore(int iIndex, unsigned int uScore)
{
    if (iIndex >= 0 && iIndex < 11) {

        m_auLevelHighestScore[iIndex] = uScore;

    } else {

        ASURA_ASSERT(0, "Sniper2_GeneralGameSettings::SetLevelHighestScore - invalid index");
    }
}
// match: 0x0150C7A0
bool Sniper2_GeneralGameSettings::Cmd_GetCurrentDifficulty(bool bHelp)
{
    if (!bHelp) {

        Sniper2_GeneralGameSettings &xSettings = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings();
        if (xSettings.GetDifficultyBPHash()) {


            if (xSettings.GetDifficultyBPHash() == 0x2F6402) {

                Asura_CommandConsole::Printf("1"); }

            else if (xSettings.GetDifficultyBPHash() == 0xBFBE8F75) {

                Asura_CommandConsole::Printf("2");

            } else {

                Asura_CommandConsole::Printf("3");
            }

        } else {


            Asura_CommandConsole::Printf("0");
        }
    }

    return true;
}
// match: 0x0150C8C0
bool Sniper2_GeneralGameSettings::Cmd_GetCurrentCoopDifficulty(bool bHelp)
{
    if (!bHelp) {

        Sniper2_GeneralGameSettings &xSettings = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings();
        if (xSettings.GetDifficultyBPHash()) {


            if (xSettings.GetDifficultyCoopBPHash() == 0x2F6402) {

                Asura_CommandConsole::Printf("1"); }

            else if (xSettings.GetDifficultyCoopBPHash() == 0xBFBE8F75) {

                Asura_CommandConsole::Printf("2");

            } else {

                Asura_CommandConsole::Printf("3");
            }

        } else {


            Asura_CommandConsole::Printf("0");
        }
    }

    return true;
}
// match: 0x0150C9E0
bool Sniper2_GeneralGameSettings::Cmd_GetCurrentDifficultyString(bool bHelp)
{
    if (!bHelp) {

        Sniper2_GeneralGameSettings &xSettings = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings();
        unsigned int uDiffHash = 0u;
        if (xSettings.GetDifficultyBPHash()) {


            if (xSettings.GetDifficultyBPHash() == 0x2F6402) {

                uDiffHash = 0x643B919E; }

            else if (xSettings.GetDifficultyBPHash() == 0xBFBE8F75) {

                uDiffHash = 0x5175C611;

            } else {

                uDiffHash = 0x643CEE87;
            }

        } else {


            uDiffHash = 0x846E4859;
        }

        if (Asura_HashedLocalisedText::IsValidString(0x33155F, uDiffHash)) {

            Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, uDiffHash));

        } else {

            Asura_CommandConsole::Printf(L"Error, can't get diff from BP");
        }
    }
    return true;
}
// match: 0x0150CB00
bool Sniper2_GeneralGameSettings::Cmd_GetCurrentCoopDifficultyString(bool bHelp)
{
    if (!bHelp) {

        Sniper2_GeneralGameSettings &xSettings = Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings();
        unsigned int uDiffHash = 0u;
        if (xSettings.GetDifficultyBPHash()) {


            if (xSettings.GetDifficultyCoopBPHash() == 0x2F6402) {

                uDiffHash = 0x643B919E; }

            else if (xSettings.GetDifficultyCoopBPHash() == 0xBFBE8F75) {

                uDiffHash = 0x5175C611;

            } else {

                uDiffHash = 0x643CEE87;
            }

        } else {


            uDiffHash = 0x846E4859;
        }

        if (Asura_HashedLocalisedText::IsValidString(0x33155F, uDiffHash)) {

            Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, uDiffHash));

        } else {

            Asura_CommandConsole::Printf(L"Error, can't get diff from BP");
        }
    }
    return true;
}
// match: 0x0150CC20
bool Sniper2_GeneralGameSettings::Cmd_NewWeaponUnlocked(bool bHelp)
{
    if (!bHelp) {

        if (Sniper2_GeneralGameSettings::s_auNewWeaponUnlocks[0] != 0u) {

            Asura_CommandConsole::PrintRaw(L"1");

        } else {

            Asura_CommandConsole::PrintRaw(L"0");
        }
    }
    return true;
}
// match: 0x0150CCA0
bool Sniper2_GeneralGameSettings::Cmd_NewWeaponPop(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {

        return true;
    }
    if (uIndex < uNUM_WEAPON_UNLOCKS) {

        if (Sniper2_GeneralGameSettings::s_auNewWeaponUnlocks[uIndex] != 0u) {

            const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, Sniper2_GeneralGameSettings::s_auNewWeaponUnlocks[uIndex]);
            if (pxWeaponBP == NULL) {

                pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, Sniper2_GeneralGameSettings::s_auNewWeaponUnlocks[uIndex]);
            }
            const wchar_t *wszName = Sniper2_Inventory_Item::GetItemName(pxWeaponBP);
            if (wszName != NULL) {

                Asura_CommandConsole::PrintRaw(wszName);

            } else {

                Asura_CommandConsole::PrintRaw(L"???");
                ASURA_ASSERT(0, "couldn't find BP/name for unlocked weapon");
            }
            return true;
        }
    }
    return false;
}
