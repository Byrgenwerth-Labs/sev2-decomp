#pragma once

// guess: Sniper2_FrontEnd_SinglePlayer_Difficulty: out-of-line functions in Sniper2_FrontEnd_SinglePlayer_Difficulty.cpp (22)
// pdbx: 0x24D18, 1 bytes
class Sniper2_FrontEnd_SinglePlayer_Difficulty {
public:
    static void AddCommands();
    static void AddVariables();
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnInitCustom(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_OnDifficultyPressed(bool bHelp);
    static bool Cmd_SetDifficulty(const char *szArg, bool bInterrogate, bool bHelp);
    static void SetDifficultyAI(unsigned int uBPHash);
    static void SetDifficultyWeapon(unsigned int uBPHash);
    static void SetDifficultyTactical(unsigned int uBPHash);
    static bool Cmd_PopDiffList(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_OnCustomDiffPressed(bool bHelp);
    static unsigned int GetDiffStringHashFromIndex(unsigned int uIndex);
    static unsigned int GetDiffBPHashFromIndex(unsigned int uIndex);
    static unsigned int GetIndexFromDiffBPHash(unsigned int uDiffHash);
    static unsigned int GetSelectedCustomDiffIndex(unsigned int uListBoxHash);
    static void SetCustomDiffIndex(unsigned int uListBoxHash, unsigned int uIndex);
    static void FocusOnCurrentDifficultyButton(unsigned int uBPDiff, unsigned int uMenuPage);
    static void StartGame();
    static void Cancel();
    static void Confirm();
};
