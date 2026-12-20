#pragma once

class Sniper2_SoundSettings;

// guess: Sniper2_FrontEnd_Options_Audio: out-of-line functions in Sniper2_FrontEnd_Options_Audio.cpp (9)
// pdbx: 0x144AA, 1 bytes
class Sniper2_FrontEnd_Options_Audio {
public:
    static void AddCommands();
    static void AddVariables();
    static bool Cmd_SetToDefaults(bool bHelp);
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static void UpdateSound(int &iHandle, unsigned int uSample);
    static bool IsSliderHighlighted(unsigned int uSlider);
    static void SetSoundMixersToIgnoreGameTimeScale(bool bIgnore);
    static Sniper2_SoundSettings s_xSoundSettings;
    static int s_iSFXHandle;
    static int s_iSpeechHandle;
    static int s_iMusicHandle;
};
