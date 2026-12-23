#pragma once
#include "Core/Sniper2_Game_Core.h"
// guess: Sniper2_FrontEnd_Multiplayer: out-of-line functions in Sniper2_Frontend_Multiplayer.cpp (28)
// pdbx: 0xFD12, 1 bytes
class Sniper2_FrontEnd_Multiplayer {
public:
    static void AddCommands();
    static void AddVariables();
    static bool Cmd_NetLinkConnect(int iType, bool bHelp, bool bInterrogate);
    static bool Cmd_NetLinkIsConnected(bool bHelp);
    static bool Cmd_NetLinkIsConnectedFull(bool bHelp);
    static bool Cmd_GameTimeRemaining(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_LocalPlayerKills(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_RemotePlayerKills(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PlayerKills(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_EndMatchCountdownZero(bool bHelp);
    static bool Cmd_PopulateMatchEndTimer(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_IsTeamVictorious(bool bHelp);
    static bool Cmd_IsTeamMatchADraw(bool bHelp);
    static bool Cmd_MatchEndPosition(bool bHelp);
    static float GetMatchEndCountdownTime();
    static bool IsScoreboardOpen();
    static bool IsEndGameMenuOpen();
    static void RequestScoreboardMenu();
    static void ReleaseScoreboardMenu(bool bCloseImediate);
    static unsigned int GetScoreboardMenuID();
    static void RequestRespawnMenu();
    static void ReleaseRespawnMenu(bool bCloseImediate);
    static void RequestEndGameMenu();
    static void ReleaseEndGameMenu(bool bCloseImediate);
    static void RequestSpamBox();
    static void ReleaseSpamBox(bool bCloseImediate);
    static void RequestChatEntry(bool bTeam);
    static void ReleaseChatEntry();
};
