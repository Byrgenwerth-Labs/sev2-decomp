#pragma once

#include "Collections/Deprecated/Asura_HeapArray.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Sound/Asura_Audio_DSP.h"
#include "Sound/Asura_Sound_Event.h"

class Asura_Chunk_Stream;
class Asura_Sound_Mixer;
class Asura_Sound_Mixer_Channel;
class Asura_Sound_Mixer_Preset;

class Asura_Sound_Mixer_Channel_Settings {
public:
    Asura_Sound_Mixer_Channel_Settings();

    float m_fVolume;
    Asura_SurroundPan m_xSurroundPan;
    float m_fMasterDSPWetDryMix;
    float m_fReverbSendLevel;
    bool m_bPanOverride;
    bool m_bMute;
    bool m_bSolo;
    bool m_bIgnoreGameSpeedPitch;
    bool m_bUseDistanceFilter;
    bool m_bUseDoppler;
    bool m_bUseOcclusion;
};

class Asura_Sound_Mixer_System {
    friend class Asura_Sound_Mixer_Channel;
    friend class Asura_Chunk_SoundEvent_Mixer;
public:
    static void Initialise();
    static void Update();
    static void Reset();
    static void Shutdown();
    static bool IsInitialised();
    static void Debug_GetActivePreset(char *const, unsigned int);
    static void Debug_RenderInfo(const Asura_Vector_2, const Asura_Vector_2);
    // match: 0x00C59430
    // Asura_Sound_Mixer_System::FindChannel
    static Asura_Sound_Mixer_Channel *FindChannel(unsigned int uHashID) { return FindChannelInternal(uHashID); }
    // match: 0x011B55E0
    static const Asura_Sound_Mixer_Preset *FindPreset(unsigned int uHashID) { return FindPresetInternal(uHashID); }
    static bool QueuePreset(unsigned int, float);
    static bool UnqueuePreset(unsigned int, float);
    static bool IsPresetQueued(unsigned int);
    static bool IsIgnoreGameSpeedPitch(const Asura_Sound_Mixer_Channel *const);
    static bool GetMixerUseDistanceFilter(const Asura_Sound_Mixer_Channel *const);
    static bool GetMixerUseDoppler(const Asura_Sound_Mixer_Channel *const);
    static bool GetMixerUseOcclusion(const Asura_Sound_Mixer_Channel *const);
    static bool GetMixerUseSidechainCompression();
    static float GetMixerMasterDSPWetDryMix(const Asura_Sound_Mixer_Channel *const);
    static float GetMixerReverbSendLevel(const Asura_Sound_Mixer_Channel *const);
    static float GetMixerVolume(const Asura_Sound_Mixer_Channel *const);
    static void WriteToStream(Asura_Chunk_Stream &);
    static void ReadFromStream(Asura_Chunk_Stream &);
    static unsigned int GetTopPresetHash();
    // match: 0x00C5A5F0
    static Asura_DSP_Params_Compressor &GetCompressorParams() { return s_xCompressorParams; }
    static void MuteMaster();
    static void UnmuteMaster();
    // match: 0x011C36A0
    // Asura_Sound_Mixer_System::IsMasterMuted
    static bool IsMasterMuted() { return s_bMuteMaster; }
    // match: 0x011C33E0
    // Asura_Sound_Mixer_System::SetUnMuteOnFocus
    static void SetUnMuteOnFocus(bool bUnMuteOnFocus) { s_bUnMuteOnFocus = bUnMuteOnFocus; }
    static bool ShouldUnMuteOnFocus();
    // match: 0x011BE050
    // Asura_Sound_Mixer_System::MixerChangedThisFrame
    static bool MixerChangedThisFrame() { return s_bMixerChangedThisFrame; }
    static unsigned int GetCutsceneChannel();
    static unsigned int GetMusicChannel();
    static unsigned int GetStreamingSoundChannel();

private:
    static Asura_Sound_Mixer_Channel *FindChannelInternal(unsigned int);
    static Asura_Sound_Mixer_Preset *FindPresetInternal(unsigned int);
    static bool SetPresetInternal(unsigned int, float);
    static void AddSolo();
    static void RemoveSolo();
    static void AddChannelToTree(Asura_Sound_Mixer_Channel &);
    static void RemoveChannelFromTree(Asura_Sound_Mixer_Channel &);
    static void SetChanged();
    static void DeleteChannel(unsigned int, Asura_Sound_Mixer_Channel **);
    static void DeletePreset(unsigned int, Asura_Sound_Mixer_Preset **);
    static bool ChannelTreeCallback(unsigned int, Asura_Sound_Mixer_Channel **, void *);

    class PresetListItem {
    public:
        // match: 0x011CC440
        // Asura_Sound_Mixer_System::PresetListItem::PresetListItem
        PresetListItem() { Reset(); }
        // match: 0x011C3950
        // Asura_Sound_Mixer_System::PresetListItem::Reset
        void Reset() { m_uHashID = 0; m_fExpiryTime = 0.0f; }

        unsigned int m_uHashID;
        float m_fExpiryTime;
    };

    static Asura_Sound_Mixer *s_pxInstance;
    static PresetListItem *s_pxTopPreset;
    static PresetListItem s_axPresetList[10];
    static Asura_Sound_Mixer_Channel **s_ppxChannelList;
    static unsigned int s_uChannelListSize;
    static bool s_bMuteMaster;
    static bool s_bMixerChangedThisFrame;
    static bool s_bUnMuteOnFocus;
    static Asura_DSP_Params_Compressor s_xCompressorParams;
    static unsigned int s_uDefaultCutsceneChannel;
    static unsigned int s_uDefaultMusicChannel;
    static unsigned int s_uDefaultStreamingSoundChannel;
};

class Asura_Sound_Mixer {
    friend class Asura_Chunk_SoundEvent_Mixer;
public:
    Asura_Sound_Mixer();
    void Update();
    void Reset();
    void AddSolo();
    void RemoveSolo();
    float GetMixerVolume(const Asura_Sound_Mixer_Channel *const);
    bool IsIgnoreGameSpeedPitch(const Asura_Sound_Mixer_Channel *const);
    bool GetUseDistanceFilter(const Asura_Sound_Mixer_Channel *const);
    bool GetUseDoppler(const Asura_Sound_Mixer_Channel *const);
    bool GetUseOcclusion(const Asura_Sound_Mixer_Channel *const);
    float GetMasterDSPWetDryMix(const Asura_Sound_Mixer_Channel *const) const;
    float GetReverbSendLevel(const Asura_Sound_Mixer_Channel *const) const;
    // match: 0x011C4E40
    // Asura_Sound_Mixer::SetChanged
    void SetChanged() { m_bChanged = true; }
    unsigned int GetNumChannels() const;
    const Asura_Sound_Mixer_Channel *GetChannel(unsigned int) const;
    Asura_Sound_Mixer_Channel *GetChannel(unsigned int);
    // match: 0x011C3830
    // Asura_Sound_Mixer::MixerChangedThisFrame
    bool MixerChangedThisFrame() const { return m_bMixerUpdatedThisFrame; }

private:
    Asura_HeapArray<Asura_Sound_Mixer_Channel *> m_xChannelsArray;
    float m_fMasterVolume;
    unsigned int m_uNumSolo;
    unsigned int m_uUpdateFrameStamp;
    bool m_bChanged;
    bool m_bMixerUpdatedThisFrame;
};

class Asura_Sound_Mixer_Channel {
    friend class Asura_Sound_Mixer;
    friend class Asura_Chunk_SoundEvent_Mixer;
public:
    Asura_Sound_Mixer_Channel(const char *);
    ~Asura_Sound_Mixer_Channel();
    // match: 0x011C6BE0
    // Asura_Sound_Mixer_Channel::GetCurrentVolume
    float GetCurrentVolume() const { return m_fCurrentVolume; }
    void GetCurrentPan(Asura_SurroundPan &) const;
    float GetVolume() const;
    void GetPan(Asura_SurroundPan &) const;
    // match: 0x011C8180
    // Asura_Sound_Mixer_Channel::SetVolume
    void SetVolume(float fVolume)
    {
        m_xSettings.m_fVolume = fVolume;
        m_fFadeEndVolume = fVolume;
        m_fFadeTimer = 1.0f;
        Asura_Sound_Mixer_System::SetChanged();
    }
    void SetPan(const Asura_SurroundPan &);
    void SetSolo(bool);
    // match: 0x011C8200
    // Asura_Sound_Mixer_Channel::SetMute
    void SetMute(bool bIsMute)
    {
        m_xSettings.m_bMute = bIsMute;
        m_bFadeToMute = bIsMute;
        m_fMuteFadeTimer = bIsMute ? 0.0f : 1.0f;
        Asura_Sound_Mixer_System::SetChanged();
    }
    void SetPanOverride(bool);
    void SetIgnoreGameSpeedPitch(const bool bIgnore);
    // match: 0x011C82B0
    // Asura_Sound_Mixer_Channel::SetReverbSendLevel
    void SetReverbSendLevel(float fReverbSend)
    {
        m_xSettings.m_fReverbSendLevel = fReverbSend;
        m_fFadeEndReverbSendLevel = fReverbSend;
        Asura_Sound_Mixer_System::SetChanged();
    }
    // match: 0x011C8320
    // Asura_Sound_Mixer_Channel::SetMasterDSPWetDry
    void SetMasterDSPWetDry(float fWetDry)
    {
        m_xSettings.m_fMasterDSPWetDryMix = fWetDry;
        m_fFadeEndMasterDSPWetDry = fWetDry;
        Asura_Sound_Mixer_System::SetChanged();
    }
    void SetUseDistanceFilter(const bool);
    void SetUseDoppler(const bool);
    void SetUseOcclusion(const bool);
    bool IsSolo() const;
    // match: 0x011C7F70
    // Asura_Sound_Mixer_Channel::IsMute
    bool IsMute() const { return m_xSettings.m_bMute; }
    bool IsPanOverride() const;
    // match: 0x011C7150
    // Asura_Sound_Mixer_Channel::IsIgnoreGameSpeedPitch
    bool IsIgnoreGameSpeedPitch() const
    {
        if (m_pxOutput) {
            return m_xSettings.m_bIgnoreGameSpeedPitch || m_pxOutput->IsIgnoreGameSpeedPitch();
        }
        return m_xSettings.m_bIgnoreGameSpeedPitch;
    }
    // match: 0x011C7370
    // Asura_Sound_Mixer_Channel::GetReverbSendLevel
    float GetReverbSendLevel() const
    {
        if (m_pxOutput) {
            return m_pxOutput->GetReverbSendLevel() * m_xSettings.m_fReverbSendLevel;
        }
        return m_xSettings.m_fReverbSendLevel;
    }
    // match: 0x011C7260
    // Asura_Sound_Mixer_Channel::GetUseDistanceFilter
    bool GetUseDistanceFilter() const
    {
        if (m_pxOutput) {
            return m_xSettings.m_bUseDistanceFilter && m_pxOutput->GetUseDistanceFilter();
        }
        return m_xSettings.m_bUseDistanceFilter;
    }
    // match: 0x011C7440
    // Asura_Sound_Mixer_Channel::GetUseDoppler
    bool GetUseDoppler() const
    {
        if (m_pxOutput) {
            return m_xSettings.m_bUseDoppler && m_pxOutput->GetUseDoppler();
        }
        return m_xSettings.m_bUseDoppler;
    }
    // match: 0x011C7550
    // Asura_Sound_Mixer_Channel::GetUseOcclusion
    bool GetUseOcclusion() const
    {
        if (m_pxOutput) {
            return m_xSettings.m_bUseOcclusion && m_pxOutput->GetUseOcclusion();
        }
        return m_xSettings.m_bUseOcclusion;
    }
    // match: 0x0119FBD0
    // Asura_Sound_Mixer_Channel::GetMasterDSPWetDryMix
    float GetMasterDSPWetDryMix() const
    {
        if (m_pxOutput) {
            return m_pxOutput->GetMasterDSPWetDryMix() * m_xSettings.m_fMasterDSPWetDryMix;
        }
        return m_xSettings.m_fMasterDSPWetDryMix;
    }
    const Asura_Sound_Mixer_Channel_Settings &GetSettings() const;
    void Set(const Asura_Sound_Mixer_Channel_Settings &, float);
    // match: 0x011C4C80
    // Asura_Sound_Mixer_Channel::GetHashID
    unsigned int GetHashID() const { return m_uHashID; }
    // match: 0x011C40D0
    // Asura_Sound_Mixer_Channel::IsCodeMixer
    bool IsCodeMixer() const { return m_bCodeMixer; }
    // match: 0x011C6C20
    // Asura_Sound_Mixer_Channel::GetName
    const char *GetName() const { return m_xName.GetString(); }
    const char *GetOutputMixerName() const;
    void SetOutputMixerName(const char *);

private:
    Asura_Sound_Mixer_Channel(const Asura_Sound_Mixer_Channel &);
    Asura_Sound_Mixer_Channel &operator=(const Asura_Sound_Mixer_Channel &);
    void Update(float, unsigned int);
    void UpdateFade();

    Asura_Sound_Mixer_Channel_Settings m_xSettings;
    Asura_Sound_Mixer_Channel *m_pxOutput;
    bool m_bCodeMixer;
    float m_fCurrentVolume;
    unsigned int m_uUpdateFrameStamp;
    bool m_bFadeToSolo;
    bool m_bFadeToMute;
    float m_fSoloFadeTimer;
    float m_fMuteFadeTimer;
    float m_fFadeStartVolume;
    float m_fFadeEndVolume;
    float m_fFadeStartMasterDSPWetDry;
    float m_fFadeEndMasterDSPWetDry;
    float m_fFadeStartReverbSendLevel;
    float m_fFadeEndReverbSendLevel;
    float m_fFadeTimer;
    float m_fFadeDuration;
    Asura_String m_xName;
    Asura_String m_xOutputMixer;
    unsigned int m_uHashID;
};

class Asura_Sound_Mixer_ChannelPreset {
    friend class Asura_Chunk_SoundEvent_Mixer;
public:
    Asura_Sound_Mixer_ChannelPreset(const Asura_Sound_Mixer_Channel_Settings &, const char *);
    // match: 0x011C4110
    // Asura_Sound_Mixer_ChannelPreset::GetSettings
    const Asura_Sound_Mixer_Channel_Settings &GetSettings() const { return m_xSettings; }
    // match: 0x011C4150
    // Asura_Sound_Mixer_ChannelPreset::GetChannelHashID
    unsigned int GetChannelHashID() const { return m_uChannelHashID; }
    const char *GetChannelName() const;

private:
    // match: 0x00C5A630
    Asura_Sound_Mixer_ChannelPreset() {}

    Asura_Sound_Mixer_Channel_Settings m_xSettings;
    unsigned int m_uChannelHashID;
    Asura_String m_xChannelName;
};

class Asura_Sound_Mixer_Preset {
    friend class Asura_Chunk_SoundEvent_Mixer;
public:
    Asura_Sound_Mixer_Preset(const char *);
    ~Asura_Sound_Mixer_Preset();
    void Reset();
    // match: 0x011C4190
    // Asura_Sound_Mixer_Preset::GetNumChannels
    unsigned int GetNumChannels() const { return m_xChannelsArray.Size(); }
    // match: 0x011C6C80
    // Asura_Sound_Mixer_Preset::GetChannel
    const Asura_Sound_Mixer_ChannelPreset *GetChannel(unsigned int uChannel) const { return m_xChannelsArray[uChannel]; }
    // match: 0x011C41E0
    // Asura_Sound_Mixer_Preset::GetChannel
    Asura_Sound_Mixer_ChannelPreset *GetChannel(unsigned int uChannel) { return m_xChannelsArray[uChannel]; }
    unsigned int GetHashID() const;
    // match: 0x011C5610
    // Asura_Sound_Mixer_Preset::GetPriority
    unsigned char GetPriority() const { return m_ucPriority; }
    // match: 0x011C5650
    // Asura_Sound_Mixer_Preset::GetFadeInTime
    float GetFadeInTime() const { return m_fFadeInTime; }
    // match: 0x011C5BB0
    // Asura_Sound_Mixer_Preset::GetFadeOutTime
    float GetFadeOutTime() const { return m_fFadeOutTime; }
    // match: 0x011B5630
    float GetLifeTime() const { return m_fLifeTime; }
    // match: 0x011C5EF0
    // Asura_Sound_Mixer_Preset::GetName
    const char *GetName() const { return m_xName.GetString(); }
    // match: 0x011C4240
    // Asura_Sound_Mixer_Preset::GetDSPChain
    unsigned int GetDSPChain() const { return m_uDSPChain; }
    // match: 0x011C4280
    // Asura_Sound_Mixer_Preset::GetUseSidechain
    bool GetUseSidechain() const { return m_bUseSidechain; }

private:
    Asura_HeapArray<Asura_Sound_Mixer_ChannelPreset *> m_xChannelsArray;
    float m_fMasterVolume;
    unsigned int m_uHashID;
    Asura_String m_xName;
    unsigned char m_ucPriority;
    float m_fFadeInTime;
    float m_fFadeOutTime;
    float m_fLifeTime;
    unsigned int m_uDSPChain;
    bool m_bUseSidechain;
};

// match: 0x0166D780
// Asura_Sound_Mixer_Channel::SetIgnoreGameSpeedPitch
inline void Asura_Sound_Mixer_Channel::SetIgnoreGameSpeedPitch(const bool bIgnore)
{
    m_xSettings.m_bIgnoreGameSpeedPitch = bIgnore;
    Asura_Sound_Mixer_System::SetChanged();
}
