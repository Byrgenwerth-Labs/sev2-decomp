#pragma once

// pdbx: 0x24CFE, 1 bytes
class Sniper2_FrontEnd_InGame_MissionComplete {
public:
    static void AddCommands();
    static void AddVariables();















    // match: 0x01658D40
    static void SetMissionCompleteSubtitleTextHashID(unsigned int uHash) { s_uMissionCompleteSubtitleTextHashID = uHash; }
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_PopulateTitleText(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateSubtitleText(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_MissionCleared(bool bHelp);
    static bool Cmd_ContinueToNextLevel(bool bHelp);
    static bool Cmd_PopulateRandomStatName(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateRandomStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateFixedStatHeader(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulatePlayerName(unsigned int uPlayerIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateFirstStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateSecondStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateThirdStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateFirstCombinedStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateSecondCombinedStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateThirdCombinedStatValue(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool PopulateStatValue(unsigned int uPlayerIndex, unsigned int StatIndex);
    static bool PopulateCombinedStatValue(unsigned int StatIndex);
    static unsigned int s_uMissionCompleteSubtitleTextHashID;
};
