#pragma once

// pdbx: 0x24D06, 1 bytes
class Sniper2_FrontEnd_SinglePlayer_Mission_Select {
public:
    static void AddCommands();
    static void AddVariables();














    // match: 0x01670CE0
    static int GetMissionIndex() { return s_iMissionIndex; }
    // match: 0x0150BE50
    static void SetMissionIndex(int iIndex) { s_iMissionIndex = iIndex; }
    static void CalculateBottlesCollected();
    static void CalculateGoldCollected();
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_OnNewGamePressed(bool);
    static bool Cmd_SetMissionIndex(int iIndex, bool bInterrogate, bool bHelp);
    static int s_iMissionIndex;
    static int s_iLatestMissionIndex;
    static unsigned int s_uNumBottlesInLevel;
    static unsigned int s_uCollectedBottlesInLevel;
    static unsigned int s_uNumGoldInLevel;
    static unsigned int s_uCollectedGoldInLevel;
    static int s_iHighestScoreLevel;
    static bool s_bCompletedOnHard;
};

// guess: BottleIndices: read by 1 modules; narrowest common header (6 readers)
// pdbx: 0x24D08, 8 bytes
struct BottleIndices {
    /* 0x0000 */ unsigned int m_uBottles;
    /* 0x0004 */ unsigned int m_uFirstIndex;
};

// guess: GoldIndices: read by 1 modules; narrowest common header (6 readers)
// pdbx: 0x24D0A, 8 bytes
struct GoldIndices {
    /* 0x0000 */ unsigned int m_uNumGold;
    /* 0x0004 */ unsigned int m_uFirstIndex;
};
