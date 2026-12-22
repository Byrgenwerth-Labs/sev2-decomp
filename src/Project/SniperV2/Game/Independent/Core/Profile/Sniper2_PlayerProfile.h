#pragma once

#include "Core/Profile/Sniper2_Platform_PlayerProfile_Display.h"
#include "Core/Profile/Sniper2_PlayerProfile_Controls.h"
#include "Core/Profile/Sniper2_PlayerProfile_Game.h"
#include "Core/Profile/Sniper2_PlayerProfile_Sound.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Input/Asura_ControlMapping.h"

class Asura_Chunk_Stream;
class Asura_ControlMap;

// pdbx: 0x24736, 652 bytes
class Sniper2_PlayerProfile {
public:
    enum {
        CURRENT_CHUNK_VERSION = 100002,
        FIRST_VALID_CHUNK_VERSION = 100000,
    };
    Sniper2_PlayerProfile();
    ~Sniper2_PlayerProfile();
    bool ReadFromStorage();
    bool WriteToStorage() const;
    void AddConsoleCommands();
    void AddConsoleVars();
    void SetLocalToDefaults();
    // match: 0x01676A40
    bool IsAutosaveOn() { return m_bAutosave; }
    // match: 0x014E8860
    void SetAutosaveOn(bool bAutosaveOn) { m_bAutosave = bAutosaveOn; }
    const Sniper2_Platform_DisplaySettings &GetDisplaySettings() const;
    // match: 0x0166E360
    Sniper2_Platform_DisplaySettings &GetDisplaySettings() { return m_xDisplaySettings; }
    const Sniper2_SoundSettings &GetSoundSettings() const;
    // match: 0x0166D370
    // Sniper2_PlayerProfile::GetSoundSettings
    Sniper2_SoundSettings &GetSoundSettings() { return m_xSoundSettings; }
    const Sniper2_GeneralGameSettings &GetGeneralGameSettings() const;
    // match: 0x014E9F10
    Sniper2_GeneralGameSettings &GetGeneralGameSettings() { return m_xGeneralGameSettings; }
    const Sniper2_ControlsSettings &GetControlsSettings() const;
    // match: 0x01507120
    Sniper2_ControlsSettings &GetControlsSettings() { return m_xControlsSettings; }
    void OnSaveLoadSuccess() const;
    // match: 0x01508BF0
    void SetChanged(bool bChanged) { m_bChanged = m_bChanged || bChanged; }
    void ForceSetChanged(bool);
    // match: 0x0166D0B0
    bool HasChanged() const { return m_bChanged; }
    void SetDisplaySettings(const Sniper2_Platform_DisplaySettings &xDisplaySettings);
    void SetSoundSettings(const Sniper2_SoundSettings &xSoundSettings);
    void SetControlsSettings(const Sniper2_ControlsSettings &xControlsSettings);
    void SetGeneralGameSettings(const Sniper2_GeneralGameSettings &xGeneralGameSettings);
    // match: 0x01505720
    // Sniper2_PlayerProfile::GetLocalStats
    Sniper2_PlayerStats &GetLocalStats() { return m_xLocalStats; }
    const Sniper2_PlayerStats &GetLocalStats() const;
    void SetFPKeyMappings(Asura_ControlMap &xFPControlMap);
    // match: 0x0170C780
    // Sniper2_PlayerProfile::UnsetFPKeyMappings
    void UnsetFPKeyMappings() { m_pxFPControlMap = NULL; }
    Asura_ControlMap *GetKeyMappings();
    unsigned int GetKeyIDFromControlID(unsigned int uControlID, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType);
    void ApplyControllerConfig();
    void SetDifficultyBPHash(unsigned int);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    bool TutorialsEnabled() const;
    void SetTutorialsEnabled(bool bEnabled);
    bool HasTutorialBeenDisplayed(SNIPER2_HUD_PROMPT_ID eID) const;
    void SetTutorialDisplayed(SNIPER2_HUD_PROMPT_ID eID, bool bDisplayed);
    static unsigned int GetSaveSize();
    bool GetDisableTutorialAlreadyPoppedUp() const;
    void SetDisableTutorialAlreadyPoppedUp(bool bSet);
    bool GetHasCompletedGame() const;
    // match: 0x01658CB0
    void SetHasCompletedGame(bool bSet) { m_bHasCompletedGame = bSet; }
private:
    /* 0x0000 */ bool m_bAutosave;
    /* 0x0001 */ bool m_bChanged;
    /* 0x0004 */ Sniper2_GeneralGameSettings m_xGeneralGameSettings;
    /* 0x0198 */ Sniper2_SoundSettings m_xSoundSettings;
    /* 0x01A8 */ Sniper2_Platform_DisplaySettings m_xDisplaySettings;
    /* 0x01B0 */ Sniper2_ControlsSettings m_xControlsSettings;
    /* 0x01C0 */ Sniper2_PlayerStats m_xLocalStats;
    /* 0x0280 */ Asura_ControlMap *m_pxFPControlMap;
    /* 0x0284 */ unsigned int m_uDifficultyBPHash;
    /* 0x0288 */ bool m_bDisableTutorialAlreadyPoppedUp;
    /* 0x0289 */ bool m_bHasCompletedGame;
};


// match: 0x0152A690
inline bool Sniper2_PlayerProfile::TutorialsEnabled() const { return m_xGeneralGameSettings.TutorialsEnabled(); }
inline void Sniper2_PlayerProfile::SetTutorialsEnabled(bool bEnabled) { m_xGeneralGameSettings.SetTutorialsEnabled(bEnabled); } // match: 0x01670A30
// match: 0x0170C180
inline bool Sniper2_PlayerProfile::HasTutorialBeenDisplayed(SNIPER2_HUD_PROMPT_ID eID) const { return m_xGeneralGameSettings.HasTutorialBeenDisplayed(eID); }
// match: 0x0170AAB0
inline void Sniper2_PlayerProfile::SetTutorialDisplayed(SNIPER2_HUD_PROMPT_ID eID, bool bDisplayed) { m_xGeneralGameSettings.SetTutorialDisplayed(eID, bDisplayed); }


// match: 0x01670900
inline bool Sniper2_PlayerProfile::GetDisableTutorialAlreadyPoppedUp() const { return m_bDisableTutorialAlreadyPoppedUp; }
inline void Sniper2_PlayerProfile::SetDisableTutorialAlreadyPoppedUp(bool bSet) { m_bDisableTutorialAlreadyPoppedUp = bSet; } // match: 0x01670940
// match: 0x01670990
inline bool Sniper2_PlayerProfile::GetHasCompletedGame() const { return m_bHasCompletedGame; }
