#pragma once

#include "Collections/Deprecated/Asura_HeapArray.h"
#include "Core/Asura_ModificationInfo.h"
#include "Core/Asura_String.h"

class Asura_Audio_Graph;
class Asura_PrimeSearch;
class Asura_Sound_Mixer_Channel;

enum ASURA_SOUND_PLAYBACK_TYPE {
    ASURA_PT_SIMULTANEOUS = 0,
    ASURA_PT_ALLSEQUENTIAL = 1,
    ASURA_PT_ONEBYONE = 2,
    ASURA_PT_RANDOM = 3,
    ASURA_PT_CDPLAYERRANDOM = 4,
    ASURA_PT_VARIABLE = 5
};

enum ASURA_SOUND_CAPPING {
    ASURA_SOUND_CAPPING_OLDEST = 0,
    ASURA_SOUND_CAPPING_NEWEST = 1,
    ASURA_SOUND_CAPPING_FARTHEST = 2
};

enum ASURA_AUDIO_SPEAKER_MAPPING {
    ASURA_ASM_SPATIAL = 0,
    ASURA_ASM_DIRECT = 1
};

enum ASURA_AUDIO_SPATIAL_SOURCE {
    ASURA_SS_POSITION = 0,
    ASURA_SS_FIXED = 1,
    ASURA_SS_RANDOM = 2
};

enum ASURA_AUDIO_UPMIX {
    ASURA_AU_STEREO = 0,
    ASURA_AU_QUAD = 1
};

enum ASURA_SOUND_PLAYABLE_TYPE {
    ASURA_SOUND_PLAYABLE_SAMPLE = 0,
    ASURA_SOUND_PLAYABLE_EVENT = 1
};

class Asura_Sound_PlayableID {
public:
    ASURA_SOUND_PLAYABLE_TYPE m_eType;
    unsigned int m_uHashID;

    bool operator==(const Asura_Sound_PlayableID &xOther) const;
    bool operator!=(const Asura_Sound_PlayableID &xOther) const;
};

class Asura_SurroundPan {
public:
    // match: 0x011B30E0
    // Asura_SurroundPan::Asura_SurroundPan
    Asura_SurroundPan()
    {
        m_fPan = 0.5f;
        m_fFade = 1.0f;
    }

    Asura_SurroundPan &operator+=(const Asura_SurroundPan &xOther);

    float m_fPan;
    float m_fFade;
};

class Asura_Sound_PlayParams {
public:
    void Initialise();

    Asura_SurroundPan m_xSurroundPan;
    const Asura_Sound_Mixer_Channel *m_pxMixingChannel;
    const Asura_Audio_Graph *m_pxAxDGraph;
    float m_fVolume;
    float m_fPitch;
    float m_fDelay;
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bForcedPan : 1;
            unsigned int m_bUseOcclusion : 1;
            unsigned int m_bUseDistanceFilter : 1;
            unsigned int m_bUseDoppler : 1;
            unsigned int m_bUseEnvReverb : 1;
            unsigned int m_bUseMasterDSP : 1;
            unsigned int m_bIsSideChainSource : 1;
            unsigned int m_bSpatialiseInner : 1;
        };
    };
};

class Asura_Sound_VariableParams {
public:
    // match: 0x011B4060
    // Asura_Sound_VariableParams::Initialise
    void Initialise()
    {
        m_fMinInterval = 1.0f;
        m_fMaxInterval = 1.0f;
        m_fMinVolumeChangeTime = 1.0f;
        m_fMaxVolumeChangeTime = 1.0f;
        m_fMinPitchChangeTime = 1.0f;
        m_fMaxPitchChangeTime = 1.0f;
    }

    float m_fMinInterval;
    float m_fMaxInterval;
    float m_fMinVolumeChangeTime;
    float m_fMaxVolumeChangeTime;
    float m_fMinPitchChangeTime;
    float m_fMaxPitchChangeTime;
};

// vtable: 0x0199E770
class Asura_Sound_Playable {
public:
    // match: 0x011B3140
    // Asura_Sound_Playable::Asura_Sound_Playable
    Asura_Sound_Playable() {}

    // match: 0x011B3200
    // Asura_Sound_Playable::~Asura_Sound_Playable
    virtual ~Asura_Sound_Playable() {}

    virtual void FillInPlayParams(Asura_Sound_PlayParams &xParams) const = 0;
    virtual bool IsMetaEvent() const = 0;
    virtual bool IsSample() const = 0;
    bool IsEvent() const;

private:
    Asura_Sound_Playable(const Asura_Sound_Playable &);
    Asura_Sound_Playable &operator=(const Asura_Sound_Playable &);
};

// vtable: 0x0199E988
class Asura_Sound_Sample : public Asura_Sound_Playable {
    friend class Asura_Sound_Event_Storage;
    friend class Asura_Chunk_SoundEvent;

    Asura_Sound_Sample(const char *szName);
public:
    virtual ~Asura_Sound_Sample();
    virtual void FillInPlayParams(Asura_Sound_PlayParams &xParams) const;
    // match: 0x011B43F0
    // Asura_Sound_Sample::IsMetaEvent
    virtual bool IsMetaEvent() const { return false; }
    // match: 0x011B4430
    // Asura_Sound_Sample::IsSample
    virtual bool IsSample() const { return true; }
    unsigned int GetHashID() const;
    unsigned int GetWaveHash() const;
    bool GetLooping() const;
    bool GetStreaming() const;

    Asura_String m_xSampleName;
    Asura_String m_xSoundType;
    Asura_String m_xSoundSubType;
    Asura_String m_xFilename;
    unsigned int m_uHashID;
    unsigned int m_uWave;
    float m_fVolume;
    float m_fPitch;
    float m_fDuration;
    bool m_bLooping;
    bool m_bStreaming;
};

// vtable: 0x0199E75C
class Asura_Sound_Event : public Asura_Sound_Playable {
    friend class Asura_Sound_Event_Storage;
    friend class Asura_Sound_Event_Mapping;
    friend class Asura_Chunk_SoundEvent;

    Asura_Sound_Event(const char *szName, unsigned int uHashID);
    virtual ~Asura_Sound_Event();
public:
    unsigned int GetHashID() const;
    virtual void FillInPlayParams(Asura_Sound_PlayParams &xParams) const;
    // match: 0x011B3240
    // Asura_Sound_Event::IsMetaEvent
    virtual bool IsMetaEvent() const { return m_bIsMetaEvent; }
    // match: 0x011B3280
    // Asura_Sound_Event::IsSample
    virtual bool IsSample() const { return false; }
    const Asura_Sound_Playable *GetPlayableSound() const;
    const Asura_Sound_Playable *GetPlayableSound(unsigned int uIndex) const;
    // match: 0x011B4110
    // Asura_Sound_Event::GetNumPlayables
    unsigned int GetNumPlayables() const { return m_xPlayableList.Size(); }
    bool CheckPlayProbability() const;
    bool IsEndlessPlayback() const;
    float GetMaxOuterRadius() const;
    ASURA_SOUND_PLAYBACK_TYPE GetPlaybackType() const;
    bool UsesOcclusion() const;
    bool UsesDistanceFilter() const;
    bool UsesDoppler() const;
    bool UsesEnvironmentalReverb() const;
    bool UsesMasterDSP() const;
    bool GetPlayAfterIntro() const;
    float GetMinVolume() const;
    float GetMaxVolume() const;
    float GetMinPitch() const;
    float GetMaxPitch() const;
    float GetMinDelay() const;
    float GetMaxDelay() const;
    float GetMinDuration() const;
    float GetMaxDuration() const;
    float GetFadeInDuration() const;
    float GetFadeOutDuration() const;
    float GetRandomDuration() const;
    bool HasDuration() const;
    const Asura_SurroundPan &GetSurroundPan() const;
    float GetInnerRadius() const;
    float GetOuterRadius() const;
    bool IsLooping() const;
    const Asura_Sound_VariableParams *GetVariableParams() const;
    unsigned int GetMaxInstances() const;
    ASURA_SOUND_CAPPING GetCappingBehaviour() const;
    unsigned int GetInstanceGroupID() const;
    unsigned char GetPlayProbability() const;
    unsigned int GetSoundType() const;
    unsigned int GetDSPChainHash() const;
    unsigned int GetIntroEvent() const;
    unsigned int GetOutroEvent() const;
    unsigned int GetMixerPresetToQueue() const;
    float GetMixerPresetFadeInOverride() const;
    bool GetUseAxDGraph() const;
    const Asura_Audio_Graph *GetAxDGraph() const;
    bool GetUsePostitionDelay() const;
    bool IsSideChainSource() const;
    ASURA_AUDIO_SPEAKER_MAPPING GetSpeakerMapping() const;
    ASURA_AUDIO_SPATIAL_SOURCE GetSpatialSource() const;
    ASURA_AUDIO_UPMIX GetUpmix() const;
    bool GetSpatialiseInnerRadius() const;
    float GetReplayDelay() const;
    float GetLastPlayTime() const;
    void SetPlaybackType(ASURA_SOUND_PLAYBACK_TYPE eType);
    void SetLastPlayTime(float fTime) const;
    // match: 0x00B735D0
    // Asura_Sound_Event::GetName
    const char *GetName() const { return m_xEventName.GetString(); }
    const char *GetEventType() const;
    const char *GetEventSubType() const;
    const char *GetMixerChannelName() const;
    const char *GetFilename() const;
    const char *GetInstanceGroupName() const;
    bool IsGlobalSound() const;

private:
    Asura_String m_xEventName;
    Asura_String m_xEventType;
    Asura_String m_xEventSubType;
    Asura_String m_xMixerChannelName;
    Asura_String m_xFilename;
    Asura_String m_xInstanceGroupName;
    Asura_HeapArray<Asura_Sound_PlayableID> m_xPlayableIDList;
    Asura_ModificationInfo m_xModificationInfo;
    bool m_bGlobalSound;
    Asura_HeapArray<const Asura_Sound_Playable *> m_xPlayableList;
    Asura_SurroundPan m_xSurroundPan;
    unsigned int m_uHashID;
    ASURA_SOUND_PLAYBACK_TYPE m_ePlaybackType;
    Asura_PrimeSearch *m_pxPrimeSearch;
    mutable unsigned int m_uLastPlayedItem;
    mutable float m_fLastPlayTime;
    ASURA_AUDIO_SPEAKER_MAPPING m_eSpeakerMapping;
    ASURA_AUDIO_SPATIAL_SOURCE m_eSpatialSource;
    ASURA_AUDIO_UPMIX m_eUpmix;
    float m_fMinVol;
    float m_fMaxVol;
    float m_fMinPitch;
    float m_fMaxPitch;
    float m_fMinDelay;
    float m_fMaxDelay;
    float m_fMinDuration;
    float m_fMaxDuration;
    float m_fFadeInDuration;
    float m_fFadeOutDuration;
    const Asura_Sound_Mixer_Channel *m_pxMixingChannel;
    Asura_Sound_VariableParams *m_pxVariableParams;
    unsigned int m_uIntroEvent;
    unsigned int m_uOutroEvent;
    unsigned int m_uMixerPresetToQueue;
    float m_fMP_FadeInOverride;
    float m_fInnerRadius;
    float m_fOuterRadius;
    float m_fMaxOuterRadius;
    Asura_Audio_Graph *m_pxAxDGraph;
    unsigned int m_uMaxInstances;
    unsigned int m_uInstanceGroupID;
    ASURA_SOUND_CAPPING m_eCappingBehaviour;
    float m_fReplayDelay;
    unsigned int m_uMappingCount;
    unsigned int m_uSoundType;
    unsigned int m_uDSPChainHash;
    unsigned char m_ucPlayProbability;
    bool m_bIsMetaEvent;
    bool m_bEndlessPlayback;
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bEventLooping : 1;
            unsigned int m_bUseOcclusion : 1;
            unsigned int m_bUseDistanceFilter : 1;
            unsigned int m_bUseDoppler : 1;
            unsigned int m_bUseEnvironmentalReverb : 1;
            unsigned int m_bUseMasterDSP : 1;
            unsigned int m_bPlayAfterIntro : 1;
            unsigned int m_bUseAmpXDistGraph : 1;
            unsigned int m_bUsePostitionDelay : 1;
            unsigned int m_bSideChainSource : 1;
            unsigned int m_bSpatialiseInner : 1;
        };
    };
};
