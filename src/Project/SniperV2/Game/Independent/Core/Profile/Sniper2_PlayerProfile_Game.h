#pragma once
class Asura_Chunk_Stream;
// guess: SNIPER2_HUD_PROMPT_ID: read by 157 modules; narrowest common header (157 readers); moved here to break include cycle with Sniper2_PlayerProfile.h
// pdbx: 0x24722, 4 bytes
enum SNIPER2_HUD_PROMPT_ID {
    HP_ID_PICKUP_BODY = 0,
    HP_ID_RELOAD = 1,
    HP_ID_SEARCH_BODY = 2,
    HP_ID_TAG = 3,
    HP_ID_SOUND_MASKING = 4,
    HP_ID_USE_ITEM = 5,
    HP_ID_RESUSCITATE_BUDDY = 6,
    HP_ID_EXIT_COVER = 7,
    HP_ID_EMERGE_COVER = 8,
    HP_ID_MAX_CODE_CONTROLLED_PROMPTS = 9,
    HP_ID_TOGGLE_ZOOM = 9,
    HP_ID_STEALTH_KILL = 10,
    HP_ID_ZOOM_IO = 11,
    HP_ID_LEAVE_TURRET = 12,
    HP_ID_DROP_BODY = 13,
    HP_ID_VAULT = 14,
    HP_ID_MANTLE = 15,
    HP_ID_CLIMB = 16,
    HP_ID_LOOK = 17,
    HP_ID_MOVE = 18,
    HP_ID_COVER = 19,
    HP_ID_CROUCH_PRONE = 20,
    HP_ID_USE_TURRET = 21,
    HP_ID_PICKUP_WEAPON = 22,
    HP_ID_SWAP_WEAPON = 23,
    HP_ID_SWAP_ITEM = 24,
    HP_ID_USE_CRATE = 25,
    HP_ID_USE_WEAPON = 26,
    HP_ID_EMPTY_LUNG = 27,
    HP_ID_SHOW_OBJECTIVE = 28,
    HP_ID_SHOW_MAP = 29,
    HP_ID_BINOCULARS = 30,
    HP_ID_START_OF_CUSTOM_SLOTS = 31,
    HP_ID_CUSTOM_1 = 31,
    HP_ID_CUSTOM_2 = 32,
    HP_ID_CUSTOM_3 = 33,
    HP_ID_CUSTOM_4 = 34,
    HP_ID_CUSTOM_5 = 35,
    HP_ID_CUSTOM_6 = 36,
    HP_ID_CUSTOM_7 = 37,
    HP_ID_CUSTOM_8 = 38,
    HP_ID_CUSTOM_9 = 39,
    HP_ID_CUSTOM_10 = 40,
    HP_ID_CUSTOM_11 = 41,
    HP_ID_CUSTOM_12 = 42,
    HP_ID_CUSTOM_13 = 43,
    HP_ID_CUSTOM_14 = 44,
    HP_ID_CUSTOM_15 = 45,
    HP_ID_END_OF_CUSTOM_SLOTS = 45,
    HP_ID_CANCEL_USE_ITEM = 46,
    HP_ID_FAILED_CORPSE_SEARCH = 47,
    HP_ID_SPRINT = 48,
    HP_ID_USE_TRIP_MINE = 49,
    HP_ID_PLACE_ITEM = 50,
    HP_ID_THROW_ITEM = 51,
    HP_ID_MOVE_COVER = 52,
    HP_ID_DISMOUNT_TURRET = 53,
    HP_ID_MAX_SUPPORT_BY_MESSAGE = 54,
    HP_ID_INTERACTION_TRIGGER = 54,
    HP_ID_START_OF_AMMO_PICKUP_SLOTS = 55,
    HP_ID_PICKUP_AMMO = 55,
    HP_ID_PICKUP_AMMO_FULL = 56,
    HP_ID_PICKUP_AMMO_INCOMPATIBLE = 57,
    HP_ID_END_OF_AMMO_PICKUP_SLOTS = 57,
    HP_ID_PICKUP_ITEM_1 = 58,
    HP_ID_PICKUP_ITEM_2 = 59,
    HP_ID_PICKUP_ITEM_3 = 60,
    HP_ID_PICKUP_ITEM_4 = 61,
    HP_ID_PICKUP_ITEM_5 = 62,
    HP_ID_SKIP_CUTSCENE = 63,
    HP_ID_NUM_PROMPT_IDS = 64,
};
// pdbx: 0x24732, 404 bytes
class Sniper2_GeneralGameSettings {
    friend class Sniper2_FrontEnd_Options_Game;
public:
    enum {
        INVALID_CHUNK_VERSION = 0,
        MINIMUM_CHUNK_VERSION = 12,
        CURRENT_CHUNK_VERSION = 28,
    };
    Sniper2_GeneralGameSettings();
    // match: 0x01508F30
    bool operator!=(const Sniper2_GeneralGameSettings &xOther) const { return Asura_Mem::Compare(this, &xOther, sizeof(Sniper2_GeneralGameSettings)) != 0; }
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void AddConsoleCommands();
    void AddConsoleVars();
    void SetLocalToDefaults();
    void UnlockWeaponsFromBP(unsigned int uLoadoutBP);
    void ClearRecentUnlockWeapons();
    void ApplySettings();
    static const unsigned int uNUM_BOTTLES = 37;
    static const unsigned int uNUM_LEVELS = 11;
    static const unsigned int uNUM_OW_LEVELS = 3;
    static const unsigned int uNUM_WEAPON_UNLOCKS = 32;
    static const unsigned int uNUM_GOLD = 100;
    bool GetBottleFound(unsigned int uBottleIndex) const;
    unsigned int GetNumBottlesFound() const;
    void FindBottle(unsigned int uBottleIndex);
    // match: 0x0166F040
    unsigned int GetMaxBottles() const { return 37u; }
    bool GetGoldFound(unsigned int uGoldIndex) const;
    unsigned int GetNumGoldFound() const;
    void FindGold(unsigned int uGoldIndex);
    unsigned int GetMaxGold() const;
    bool TutorialsEnabled() const;
    void SetTutorialsEnabled(bool bEnabled) { m_bTutorialsEnabled = bEnabled; } // match: 0x01670A90
    bool HasTutorialBeenDisplayed(SNIPER2_HUD_PROMPT_ID eID) const;
    void SetTutorialDisplayed(SNIPER2_HUD_PROMPT_ID eID, bool bDisplayed);
    unsigned int GetFirstPlayDay() const;
    unsigned int GetFirstPlayMonth() const;
    unsigned int GetFirstPlayYear() const;
    unsigned int GetSPCampaignCurrentMission() const { return m_uSPCampaignCurrentMission; } // match: 0x014E9E90
    unsigned int GetCoopCampaignCurrentMission() const { return m_uCoopCampaignCurrentMission; } // match: 0x014E9ED0
    unsigned int GetSPCampaignLatestUnlockedMission() const { return m_uSPCampaignLatestUnlockedMission; } // match: 0x0150BC90
    unsigned int GetCoopCampaignLatestUnlockedMission() const { return m_uCoopCampaignLatestUnlockedMission; } // match: 0x0150BCD0
    int GetLatestMissionIndex() const;
    unsigned int GetDifficultyBPHash() const { return m_uDifficultyBPHash; } // match: 0x0150C880
    unsigned int GetDifficultyAIBPHash() const { return m_uDifficultyAIBPHash; } // match: 0x01670020
    unsigned int GetDifficultyWeaponBPHash() const { return m_uDifficultyWeaponBPHash; } // match: 0x01670060
    unsigned int GetDifficultyTacticalBPHash() const { return m_uDifficultyTacticalBPHash; } // match: 0x016700A0
    unsigned int GetDifficultyCoopBPHash() const { return m_uDifficultyCoopBPHash; } // match: 0x0150C9A0
    unsigned int GetDifficultyCoopAIBPHash() const { return m_uDifficultyCoopAIBPHash; } // match: 0x016700E0
    unsigned int GetDifficultyCoopWeaponBPHash() const { return m_uDifficultyCoopWeaponBPHash; } // match: 0x01670120
    unsigned int GetDifficultyCoopTacticalBPHash() const { return m_uDifficultyCoopTacticalBPHash; } // match: 0x01670160
    void SetCampaignCurrentMission(unsigned int uMissionHash);
    bool GetLevelCompletedOnHard(int iIndex) const;
    void SetLevelCompletedOnHard(int iIndex);
    bool GetOverWatchLevelComplete(int iIndex) const;
    void SetOverWatchLevelComplete(int iIndex);
    void UnlockWeapon(unsigned int uWeaponHash);
    bool IsWeaponUnlocked(unsigned int uWeaponHash) const;
    bool IsWeaponNewlyUnlocked(unsigned int uWeaponHash) const;
    unsigned int GetLevelHighestScore(int iIndex) const;
    void SetLevelHighestScore(int iIndex, unsigned int uScore);
    void SetDifficultyBPHash(unsigned int uDiffHash) { m_uDifficultyBPHash = uDiffHash; } // match: 0x0166FCC0
    void SetDifficultyAIBPHash(unsigned int uDiffHash) { m_uDifficultyAIBPHash = uDiffHash; } // match: 0x016703F0
    void SetDifficultyWeaponBPHash(unsigned int uDiffHash) { m_uDifficultyWeaponBPHash = uDiffHash; } // match: 0x01670440
    void SetDifficultyTacticalBPHash(unsigned int uDiffHash) { m_uDifficultyTacticalBPHash = uDiffHash; } // match: 0x01670490
    void SetDifficultyCoopBPHash(unsigned int uDiffHash) { m_uDifficultyCoopBPHash = uDiffHash; } // match: 0x0166FD10
    // match: 0x016704E0
    void SetDifficultyCoopAIBPHash(unsigned int uDiffHash) { m_uDifficultyCoopAIBPHash = uDiffHash; }
    // match: 0x01670530
    void SetDifficultyCoopWeaponBPHash(unsigned int uDiffHash) { m_uDifficultyCoopWeaponBPHash = uDiffHash; }
    // match: 0x01670580
    void SetDifficultyCoopTacticalBPHash(unsigned int uDiffHash) { m_uDifficultyCoopTacticalBPHash = uDiffHash; }
private:
    void SetSPCampaignCurrentMission(unsigned int uMission) { m_uSPCampaignCurrentMission = uMission; } // match: 0x0150BD10
    void SetSPCampaignLatestUnlockedMission(unsigned int uMission) { m_uSPCampaignLatestUnlockedMission = uMission; } // match: 0x0150BD60
    void SetCoopCampaignCurrentMission(unsigned int uMission) { m_uCoopCampaignCurrentMission = uMission; } // match: 0x0150BDB0
    void SetCoopCampaignLatestUnlockedMission(unsigned int uMission) { m_uCoopCampaignLatestUnlockedMission = uMission; } // match: 0x0150BE00
    static bool Cmd_GetCurrentCoopDifficulty(bool bHelp);
    static bool Cmd_GetCurrentDifficulty(bool bHelp);
    static bool Cmd_GetCurrentCoopDifficultyString(bool bHelp);
    static bool Cmd_GetCurrentDifficultyString(bool bHelp);
    static bool Cmd_NewWeaponUnlocked(bool bHelp);
    static bool Cmd_NewWeaponPop(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_CheatUnlock(bool bHelp);
public:
private:
    /* 0x0000 */ bool m_abBottlesFound[37];
    /* 0x0025 */ bool m_abGoldFound[100];
    /* 0x008C */ unsigned int m_uFirstPlayDay;
    /* 0x0090 */ unsigned int m_uFirstPlayMonth;
    /* 0x0094 */ unsigned int m_uFirstPlayYear;
    /* 0x0098 */ unsigned int m_uSPCampaignCurrentMission;
    /* 0x009C */ unsigned int m_uSPCampaignLatestUnlockedMission;
    /* 0x00A0 */ unsigned int m_uCoopCampaignCurrentMission;
    /* 0x00A4 */ unsigned int m_uCoopCampaignLatestUnlockedMission;
    /* 0x00A8 */ bool m_abLevelsOnHard[11];
    /* 0x00B3 */ bool m_abOWLevels[3];
    /* 0x00B8 */ unsigned int m_auLevelHighestScore[11];
    /* 0x00E4 */ unsigned int m_auWeaponUnlocks[32];
    static unsigned int s_auNewWeaponUnlocks[32];
    /* 0x0164 */ bool m_bSubtitles;
    /* 0x0165 */ bool m_bRumbles;
    /* 0x0166 */ bool m_bTutorialsEnabled;
    /* 0x0167 */ bool m_abTutorialPromptsDisplayed[9];
    /* 0x0170 */ unsigned int m_uNumberOfCodeControlledPrompts;
    /* 0x0174 */ unsigned int m_uDifficultyBPHash;
    /* 0x0178 */ unsigned int m_uDifficultyAIBPHash;
    /* 0x017C */ unsigned int m_uDifficultyWeaponBPHash;
    /* 0x0180 */ unsigned int m_uDifficultyTacticalBPHash;
    /* 0x0184 */ unsigned int m_uDifficultyCoopBPHash;
    /* 0x0188 */ unsigned int m_uDifficultyCoopAIBPHash;
    /* 0x018C */ unsigned int m_uDifficultyCoopWeaponBPHash;
    /* 0x0190 */ unsigned int m_uDifficultyCoopTacticalBPHash;
};

// match: 0x0152A6F0
inline bool Sniper2_GeneralGameSettings::TutorialsEnabled() const { return m_bTutorialsEnabled; }
// match: 0x0170C1E0
inline bool Sniper2_GeneralGameSettings::HasTutorialBeenDisplayed(SNIPER2_HUD_PROMPT_ID eID) const
{
    if (static_cast<unsigned int>(eID) < m_uNumberOfCodeControlledPrompts)
    {
        return m_abTutorialPromptsDisplayed[eID];
    }

    return true;
}
// match: 0x0170AB10
inline void Sniper2_GeneralGameSettings::SetTutorialDisplayed(SNIPER2_HUD_PROMPT_ID eID, bool bDisplayed)
{
    if (static_cast<unsigned int>(eID) < m_uNumberOfCodeControlledPrompts)
    {
        m_abTutorialPromptsDisplayed[eID] = bDisplayed;
    }
}
