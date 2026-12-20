#include "FrontEnd/InGame/Sniper2_FrontEnd_InGame_MissionComplete.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_PrimeSearch.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Sniper2_Leaderboards.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "Network/Sniper2_Stats.h"

// data: 0x019FA03C
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
static const float fRANDOM_STAT_TIMEOUT = 5.0f;

// data: 0x01A37774
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
static unsigned int g_auFixedStats[4][3] = {
    { 1011, 1012, 1014 },
    { 1004, 1024, 1026 },
    { 1011, 1031, 0 },
    { 1011, 1020, 0 },
};

// data: 0x01A377A4
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
unsigned int g_auExtraStats[7] = {
    1015, 1018, 1016, 1011, 1019, 1022, 1032,
};

// data: 0x01E66C58
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
float g_fTimeToSwapStats = 0.0f;

// data: 0x01E66C5C
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
unsigned int g_auRandomisedStatsIDs[7];

// data: 0x01E66C78
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
unsigned int Sniper2_FrontEnd_InGame_MissionComplete::s_uMissionCompleteSubtitleTextHashID = 0;

// data: 0x01E66C88
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_PrimeSearch g_xRandomIterator(7);


















// match: 0x01671740
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_FrontEnd_InGame_MissionComplete::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.MissionComplete.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.MissionComplete.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.MissionComplete.OnDeInit", Cmd_OnDeInit);

    Asura_CommandConsole::AddCmd(L"FrontEnd.InGame.MissionComplete.PopulateTitleText", Cmd_PopulateTitleText);
    Asura_CommandConsole::AddCmd(L"FrontEnd.InGame.MissionComplete.PopulateSubtitleText", Cmd_PopulateSubtitleText);

    Asura_CommandConsole::AddCmd(L"FrontEnd.InGame.MissionComplete.MissionCleared", Cmd_MissionCleared);
    Asura_CommandConsole::AddCmd(L"FrontEnd.InGame.MissionComplete.ContinueToNextLevel", Cmd_ContinueToNextLevel);

    Asura_CommandConsole::AddCmd(L"FrontEnd.InGame.MissionComplete.PopulateRandomStatName", Cmd_PopulateRandomStatName);
    Asura_CommandConsole::AddCmd(L"FrontEnd.InGame.MissionComplete.PopulateRandomStatValue", Cmd_PopulateRandomStatValue);

    Asura_CommandConsole::AddCmd(L"FrontEnd.InGame.MissionComplete.PopulateStatHeaders", Cmd_PopulateFixedStatHeader);

    Asura_CommandConsole::AddCmd(L"Frontend.InGame.MissionComplete.PopulatePlayerName", Cmd_PopulatePlayerName);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.MissionComplete.PopulateStat1", Cmd_PopulateFirstStatValue);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.MissionComplete.PopulateStat2", Cmd_PopulateSecondStatValue);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.MissionComplete.PopulateStat3", Cmd_PopulateThirdStatValue);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.MissionComplete.PopulateCombinedStat1", Cmd_PopulateFirstCombinedStatValue);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.MissionComplete.PopulateCombinedStat2", Cmd_PopulateSecondCombinedStatValue);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.MissionComplete.PopulateCombinedStat3", Cmd_PopulateThirdCombinedStatValue);
}
// match: 0x01671900
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_FrontEnd_InGame_MissionComplete::AddVariables()
{
}
// match: 0x01671930
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_OnInit(bool bHelp)
{
    if (!bHelp) {
        g_xRandomIterator.Regenerate();
        g_fTimeToSwapStats = fRANDOM_STAT_TIMEOUT;
        for (unsigned int u = 0; u < 7; ++u) {
            int iRandomIndex = g_xRandomIterator.GetNext();
            g_auRandomisedStatsIDs[u] = g_auExtraStats[iRandomIndex];
        }
    }
    return true;
}











// match: 0x016719F0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) {
        if (g_fTimeToSwapStats > 0.0f) {
            g_fTimeToSwapStats -= Asura_Timers::GetFrameTime();
        } else {
            for (unsigned int uTimes = 0; uTimes < 3; ++uTimes) {
                unsigned int uFirstStatID = g_auRandomisedStatsIDs[0];
                for (unsigned int u = 0; u < 6; ++u) {
                    g_auRandomisedStatsIDs[u] = g_auRandomisedStatsIDs[u + 1];
                }
                g_auRandomisedStatsIDs[6] = uFirstStatID;
            }
            g_fTimeToSwapStats = fRANDOM_STAT_TIMEOUT;
        }
    } else {
        Asura_CommandConsole::PrintRaw(L"Mission complete menu update");
    }
    return true;
}












// match: 0x01671B10
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_OnDeInit(bool bHelp)
{
    return true;
}








// match: 0x01671B40
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateTitleText(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {
        return true;
    }
    const wchar_t *wszTitle = L"Mission Success / Failed";
    if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x17259534)) {
        wszTitle = Asura_HashedLocalisedText::GetString(0x33155F, 0x17259534);
    }
    if (Sniper2_Settings::IsMultiPlayer()) {
        const Sniper2_Message_EndLevel &xEndGameReason = Sniper2_Game::GetEndGameReason();
        if (!xEndGameReason.GetIsSuccess()) {
            if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x7E1E54EC)) {
                wszTitle = Asura_HashedLocalisedText::GetString(0x33155F, 0x7E1E54EC);
            }
        }
    }
    Asura_CommandConsole::PrintRaw(wszTitle);
    return true;
}









// match: 0x01671CA0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateSubtitleText(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {
        return true;
    }
    const wchar_t *wszSubtitle = L"";
    if (s_uMissionCompleteSubtitleTextHashID != 0u) {
        wszSubtitle = Asura_HashedLocalisedText::GetString(0x33155F, s_uMissionCompleteSubtitleTextHashID);
    } else if (Sniper2_Settings::IsMultiPlayer()) {
        const Sniper2_Message_EndLevel &xEndGameReason = Sniper2_Game::GetEndGameReason();
        if (!xEndGameReason.GetIsSuccess()) {
            if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0xC12B4DA7)) {
                wszSubtitle = Asura_HashedLocalisedText::GetString(0x33155F, 0xC12B4DA7);
            }
        }
    }
    Asura_CommandConsole::PrintRaw(wszSubtitle);
    return true;
}








// match: 0x01671DB0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_MissionCleared(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Check if mission was cleared (succesful)");
    } else {
        const Sniper2_Message_EndLevel &xEndGameReason = Sniper2_Game::GetEndGameReason();
        Asura_CommandConsole::PrintRaw(xEndGameReason.GetIsSuccess() ? L"1" : L"0");
    }
    return true;
}




// match: 0x01671E60
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_ContinueToNextLevel(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Continue to the next level in the campaign");
    } else {
        Sniper2_Game_Core::SendActionQueryMessage(SNIPER2_GAMESTATE_ACTION_CONTINUE_CAMPAIGN);
    }
    return true;
}



// match: 0x01671ED0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateRandomStatName(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {
        return true;
    }
    if (uIndex < 3u) {
        unsigned int uStatID = g_auRandomisedStatsIDs[uIndex];
        const wchar_t *pxStatName = Sniper2_Stats::GetLocalisedNameFromStatID(uStatID);
        Asura_CommandConsole::PrintRaw(pxStatName);
        return true;
    }
    return false;
}

// match: 0x01671F70
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateRandomStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {
        return true;
    }
    if (g_fTimeToSwapStats == fRANDOM_STAT_TIMEOUT) {
        Asura_CommandConsole::PrintRaw(L" ");
        return true;
    }
    if (uIndex < 3u) {
        unsigned int uStatID = g_auRandomisedStatsIDs[uIndex];
        unsigned int uStatValue = Sniper2_Leaderboards::GetStatResultById(uStatID, 999u);
        if (uStatID != 1022u) {
            Asura_CommandConsole::Printf(L"%d", uStatValue);
        } else {
            unsigned int uHours = uStatValue / 3600;
            unsigned int uRemainingTime = uStatValue % 3600;
            unsigned int uMinutes = uRemainingTime / 60;
            unsigned int uSeconds = uRemainingTime % 60;
            Asura_CommandConsole::Printf(L"%02d:%02d:%02d", uHours, uMinutes, uSeconds);
        }
        return true;
    }
    return false;
}









// match: 0x016720D0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateFixedStatHeader(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {
        return true;
    }
    if (uIndex < 3u) {
        ASURA_ASSERT(Sniper2_Settings::GetGameType() <= SNIPER2_NUM_GAMETYPES, "Invalid game type");
        unsigned int uCurrentGameType = Sniper2_Settings::GetGameType() % 4;
        if (uCurrentGameType < 4u) {
            unsigned int uStatID = g_auFixedStats[uCurrentGameType][uIndex];
            const wchar_t *pxStatName = NULL;
            if (uStatID != 0u) {
                pxStatName = Sniper2_Stats::GetLocalisedNameFromStatID(uStatID);
            }
            if (pxStatName != NULL) {
                Asura_CommandConsole::PrintRaw(pxStatName);
            } else {
                Asura_CommandConsole::PrintRaw(L"");
            }
        }
        return true;
    }
    return false;
}








// match: 0x01672230
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulatePlayerName(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {
        return true;
    }
    if (uPlayerIndex < Asura_Lobby_System::GetNumPlayers()) {
        const Asura_Lobby_Player *pxLobbyPlayer = Asura_Lobby_System::GetPlayerByIndex(uPlayerIndex);
        if (pxLobbyPlayer != NULL) {
            Asura_CommandConsole::PrintRaw(pxLobbyPlayer->GetName());
            return true;
        }
    }
    return false;
}



// match: 0x016722D0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateFirstStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    return PopulateStatValue(uIndex, 0u);
}

// match: 0x01672340
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateSecondStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    return PopulateStatValue(uIndex, 1u);
}

// match: 0x016723B0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateThirdStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    return PopulateStatValue(uIndex, 2u);
}

// match: 0x01672420
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateFirstCombinedStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    return PopulateCombinedStatValue(0u);
}

// match: 0x01672490
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateSecondCombinedStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    return PopulateCombinedStatValue(1u);
}

// match: 0x01672500
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::Cmd_PopulateThirdCombinedStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) return true;
    return PopulateCombinedStatValue(2u);
}

// match: 0x01672570
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::PopulateStatValue(unsigned int uPlayerIndex, unsigned int StatIndex)
{
    bool bIsLocalPlayer = true;
    const Asura_Lobby_Player *pxLobbyPlayer = NULL;
    if (uPlayerIndex < Asura_Lobby_System::GetNumPlayers()) {
        pxLobbyPlayer = Asura_Lobby_System::GetPlayerByIndex(uPlayerIndex);
        if (pxLobbyPlayer != NULL) {
            bIsLocalPlayer = pxLobbyPlayer->IsLocalPlayer();
        }
    }





    ASURA_ASSERT(Sniper2_Settings::GetGameType() <= SNIPER2_NUM_GAMETYPES, "Invalid game type");
    unsigned int uCurrentGameType = Sniper2_Settings::GetGameType() % 4;
    if (uCurrentGameType < 4u) {
        unsigned int uStatID = g_auFixedStats[uCurrentGameType][StatIndex];
        if (uStatID == 0u) {
            Asura_CommandConsole::PrintRaw(L"");
            return true;
        }
        if (bIsLocalPlayer) {
            unsigned int uValue = Sniper2_Leaderboards::GetStatResultById(uStatID, 999u);
            Asura_CommandConsole::Printf(L"%d", uValue);
        } else {
            if (pxLobbyPlayer != NULL) {
                unsigned int uStatValue = 0u;
                const Sniper2_Lobby_Player_Data *pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxLobbyPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, GetProjectClientData returns const unsigned char *
                if (pxPlayerData != NULL) {
                    switch (StatIndex) {
                    case 0:
                        uStatValue = pxPlayerData->m_uStat0;
                        break;
                    case 1:
                        uStatValue = pxPlayerData->m_uStat1;
                        break;
                    case 2:
                        uStatValue = pxPlayerData->m_uStat2;
                        break;
                    default:
















                        ASURA_ASSERT(false, "Invalid stat index");
                        break;
                    }
                    Asura_CommandConsole::Printf(L"%d", uStatValue);
                }
            }
        }
        return true;
    }
    return false;
}

// match: 0x01672800
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_FrontEnd_InGame_MissionComplete::PopulateCombinedStatValue(unsigned int StatIndex)
{
    ASURA_ASSERT(Sniper2_Settings::GetGameType() <= SNIPER2_NUM_GAMETYPES, "Invalid game type");
    unsigned int uCurrentGameType = Sniper2_Settings::GetGameType() % 4;
    unsigned int uStatID = 0u;
    if (uCurrentGameType < 4u) {
        uStatID = g_auFixedStats[uCurrentGameType][StatIndex];
        if (uStatID == 0u) {
            Asura_CommandConsole::PrintRaw(L"");
            return true;
        }
    }
    unsigned int uCombinedStatValue = 0u;
    for (unsigned int uPlayerIndex = 0; uPlayerIndex < Asura_Lobby_System::GetNumPlayers(); ++uPlayerIndex) {
        bool bIsLocalPlayer = true;
        const Asura_Lobby_Player *pxLobbyPlayer = NULL;
        if (uPlayerIndex < Asura_Lobby_System::GetNumPlayers()) {
            pxLobbyPlayer = Asura_Lobby_System::GetPlayerByIndex(uPlayerIndex);
            if (pxLobbyPlayer != NULL) {
                bIsLocalPlayer = pxLobbyPlayer->IsLocalPlayer();
            }
        }
        if (bIsLocalPlayer) {
            unsigned int uValue = Sniper2_Leaderboards::GetStatResultById(uStatID, 999u);
            uCombinedStatValue += uValue;
        } else {
            if (pxLobbyPlayer != NULL) {
                unsigned int uStatValue = 0u;
                const Sniper2_Lobby_Player_Data *pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxLobbyPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, GetProjectClientData returns const unsigned char *
                if (pxPlayerData != NULL) {
                    switch (StatIndex) {
                    case 0:
                        uStatValue = pxPlayerData->m_uStat0;
                        break;
                    case 1:
                        uStatValue = pxPlayerData->m_uStat1;
                        break;
                    case 2:
                        uStatValue = pxPlayerData->m_uStat2;
                        break;
                    default:























                        ASURA_ASSERT(false, "Invalid stat index");
                        break;
                    }
                    uCombinedStatValue += uStatValue;
                }
            }
        }
    }
    Asura_CommandConsole::Printf(L"%d", uCombinedStatValue);
    return true;
}
