#include "FrontEnd/Options/Sniper2_FrontEnd_Options_Audio.h"
#include "Core/Profile/Sniper2_PlayerProfile_Sound.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Sniper2_Core.h"
#include "Interface/Asura_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Slider.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"



















// data: 0x01E669F0
Sniper2_SoundSettings Sniper2_FrontEnd_Options_Audio::s_xSoundSettings;
// data: 0x01A375A4
int Sniper2_FrontEnd_Options_Audio::s_iSFXHandle = -1;
// data: 0x01A375A8
int Sniper2_FrontEnd_Options_Audio::s_iSpeechHandle = -1;
// data: 0x01A375AC
int Sniper2_FrontEnd_Options_Audio::s_iMusicHandle = -1;








// match: 0x0166D170
void Sniper2_FrontEnd_Options_Audio::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Audio.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Audio.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.Audio.OnDeInit", Cmd_OnDeInit);

    Asura_CommandConsole::AddCmd(L"Frontend.Options.Audio.SetToDefaults", Cmd_SetToDefaults);
}

// match: 0x0166D210
void Sniper2_FrontEnd_Options_Audio::AddVariables()
{
    Asura_CommandConsole::AddVar(L"Frontend.Options.Audio.MusicVolume", &s_xSoundSettings.m_afVolume[MUSIC_MIXER], 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Frontend.Options.Audio.SFXVolume", &s_xSoundSettings.m_afVolume[SFX_MIXER], 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Frontend.Options.Audio.SpeechVolume", &s_xSoundSettings.m_afVolume[SPEECH_MIXER], 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Frontend.Options.Audio.VoiceVolume", &s_xSoundSettings.m_afVolume[VOICE_MIXER], 0.0f, 1.0f);
}

// match: 0x0166D2F0
bool Sniper2_FrontEnd_Options_Audio::Cmd_OnInit(bool bHelp)
{
    if (bHelp) {
        return true;
    }

    s_xSoundSettings = Sniper2_Settings::GetPlayerProfile().GetSoundSettings();
    SetSoundMixersToIgnoreGameTimeScale(true);
    return true;
}

// match: 0x0166D3B0
bool Sniper2_FrontEnd_Options_Audio::Cmd_OnUpdate(bool bHelp)
{
    if (bHelp) {
        return true;
    }

    const Sniper2_SoundSettings &xSoundSettings = Sniper2_Settings::GetPlayerProfile().GetSoundSettings();
    if (xSoundSettings != s_xSoundSettings) {
        if (IsSliderHighlighted(0x41F40C27) && xSoundSettings.m_afVolume[SFX_MIXER] != s_xSoundSettings.m_afVolume[SFX_MIXER]) {
            UpdateSound(s_iSFXHandle, 0xD5862C6A);
        }
        if (IsSliderHighlighted(0x0F97FE00) && xSoundSettings.m_afVolume[SPEECH_MIXER] != s_xSoundSettings.m_afVolume[SPEECH_MIXER]) {
            UpdateSound(s_iSpeechHandle, 0xD58638C4);
        }
        if (IsSliderHighlighted(0x94D3DD47) && xSoundSettings.m_afVolume[MUSIC_MIXER] != s_xSoundSettings.m_afVolume[MUSIC_MIXER]) {
            if (Sniper2_Core::GetGamestate() != SNIPER2_GAMESTATE_FRONT_END) {
                UpdateSound(s_iMusicHandle, 0x8C5EF8CA);
            }
        }
        Sniper2_Settings::GetPlayerProfile().SetSoundSettings(s_xSoundSettings);
    }
    return true;
}

// match: 0x0166D540
bool Sniper2_FrontEnd_Options_Audio::IsSliderHighlighted(unsigned int uSlider)
{
    if (Asura_GUIMenu_System::GetFocusedMenu()) {
        Asura_GUIMenu_Root *pxRoot = Asura_GUIMenu_System::GetFocusedMenu()->FindContainerItemByLocalNameHash(uSlider, true);
        if (pxRoot != NULL && pxRoot->GetType() == 2003) {
            Asura_GUIMenu_Widget_Slider *pxSlider = static_cast<Asura_GUIMenu_Widget_Slider *>(pxRoot);
            return (pxSlider->GetCurrentState() == ASURA_GUIMENU_WIDGET_STATE_HILIGHTED || pxSlider->GetCurrentState() == ASURA_GUIMENU_WIDGET_STATE_EDITING);
        }
    }
    return false;
}

// match: 0x0166D620
bool Sniper2_FrontEnd_Options_Audio::Cmd_OnDeInit(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    Asura_Sound_Event_System::Stop(s_iSFXHandle, -1.0f, true);
    Asura_Sound_Event_System::Stop(s_iSpeechHandle, -1.0f, true);
    Asura_Sound_Event_System::Stop(s_iMusicHandle, -1.0f, true);
    SetSoundMixersToIgnoreGameTimeScale(false);
    return true;
}

// match: 0x0166D6E0
void Sniper2_FrontEnd_Options_Audio::SetSoundMixersToIgnoreGameTimeScale(bool bIgnore)
{
    for (int i = 0; i < 4; ++i) {
        Asura_Sound_Mixer_Channel *pxChannel = Asura_Sound_Mixer_System::FindChannel(s_aID_Mixers[i]);
        if (pxChannel != NULL) {
            pxChannel->SetIgnoreGameSpeedPitch(bIgnore);
        }
    }
}

// match: 0x0166D7E0
bool Sniper2_FrontEnd_Options_Audio::Cmd_SetToDefaults(bool bHelp)
{
    if (bHelp) { // RULE-EXCEPTION: R17, empty if(bHelp) branch emits 2-byte jmp matching target (102 vs 100 bytes)
    } else {
        s_xSoundSettings.SetLocalToDefaults();
        Sniper2_Settings::GetPlayerProfile().SetSoundSettings(s_xSoundSettings);
        Asura_CommandConsole::PrintRaw(L"Sound menu set to defaults");
    }
    return true;
}

// match: 0x0166D860
void Sniper2_FrontEnd_Options_Audio::UpdateSound(int &iHandle, unsigned int uSample)
{
    Asura_Sound_Event_System::Stop(iHandle, -1.0f, true);
    const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSample);
    if (pxEvent != NULL) {
        Asura_Sound_Event_System::PlayEvent(pxEvent, &iHandle, NULL, 1.0f, 999u, 1.0f);
    }
}
