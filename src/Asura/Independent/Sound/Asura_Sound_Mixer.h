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
    static bool IsMasterMuted();
    static void SetUnMuteOnFocus(bool bUnMuteOnFocus);
    static bool ShouldUnMuteOnFocus();
    static bool MixerChangedThisFrame();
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
        PresetListItem();
        void Reset();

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
    void SetChanged();
    unsigned int GetNumChannels() const;
    const Asura_Sound_Mixer_Channel *GetChannel(unsigned int) const;
    Asura_Sound_Mixer_Channel *GetChannel(unsigned int);
    bool MixerChangedThisFrame() const;

private:
    Asura_HeapArray<Asura_Sound_Mixer_Channel *> m_xChannelsArray;
    float m_fMasterVolume;
    unsigned int m_uNumSolo;
    unsigned int m_uUpdateFrameStamp;
    bool m_bChanged;
    bool m_bMixerUpdatedThisFrame;
};

class Asura_Sound_Mixer_Channel {
    friend class Asura_Chunk_SoundEvent_Mixer;
public:
    Asura_Sound_Mixer_Channel(const char *);
    ~Asura_Sound_Mixer_Channel();
    float GetCurrentVolume() const;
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
    void SetMute(bool bIsMute);
    void SetPanOverride(bool);
    void SetIgnoreGameSpeedPitch(const bool bIgnore);
    void SetReverbSendLevel(float fReverbSend);
    void SetMasterDSPWetDry(float fWetDry);
    void SetUseDistanceFilter(const bool);
    void SetUseDoppler(const bool);
    void SetUseOcclusion(const bool);
    bool IsSolo() const;
    bool IsMute() const;
    bool IsPanOverride() const;
    bool IsIgnoreGameSpeedPitch() const;
    float GetReverbSendLevel() const;
    bool GetUseDistanceFilter() const;
    bool GetUseDoppler() const;
    bool GetUseOcclusion() const;
    float GetMasterDSPWetDryMix() const;
    const Asura_Sound_Mixer_Channel_Settings &GetSettings() const;
    void Set(const Asura_Sound_Mixer_Channel_Settings &, float);
    unsigned int GetHashID() const;
    bool IsCodeMixer() const;
    const char *GetName() const;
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
    const Asura_Sound_Mixer_Channel_Settings &GetSettings() const;
    unsigned int GetChannelHashID() const;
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
    unsigned int GetNumChannels() const;
    const Asura_Sound_Mixer_ChannelPreset *GetChannel(unsigned int uChannel) const;
    Asura_Sound_Mixer_ChannelPreset *GetChannel(unsigned int uChannel);
    unsigned int GetHashID() const;
    unsigned char GetPriority() const;
    float GetFadeInTime() const;
    float GetFadeOutTime() const;
    // match: 0x011B5630
    float GetLifeTime() const { return m_fLifeTime; }
    const char *GetName() const;
    unsigned int GetDSPChain() const;
    bool GetUseSidechain() const;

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
