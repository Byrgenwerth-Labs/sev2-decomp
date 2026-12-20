#pragma once

#include "Core/Asura_LOS_Penetration.h"
#include "Sound/Asura_Audio_System.h"

class Asura_Audio_Graph;
class Asura_VolumeGroup;
class Asura_LOS_OutputData;

enum ASURA_AUDIO_SPEAKER_MAPPING {
    ASURA_ASM_SPATIAL = 0,
    ASURA_ASM_DIRECT = 1
};

enum ASURA_AUDIO_SPATIAL_SOURCE {
    ASURA_SS_POSITION = 0,
    ASURA_SS_FIXED = 1,
    ASURA_SS_RANDOM = 2
};

// vtable: 0x0199BCBC
class Asura_Audio_Voice {
public:
    Asura_Audio_Voice();
    // match: 0x01185930
    virtual ~Asura_Audio_Voice() {}
    // match: 0x01189900
    const char *GetFilename() const { return m_szFilename; }
    // match: 0x011959B0
    void SetSpeakerMappingType(ASURA_AUDIO_SPEAKER_MAPPING eMapping) { m_eSpeakerMappingType = eMapping; }
    void SetSpatialisationSource(const ASURA_AUDIO_SPATIAL_SOURCE eSource);
    // match: 0x01195A00
    void SetHasPosition(const bool bHasPosition) { m_bHasPosition = bHasPosition; }
    // match: 0x01186430
    bool HasPosition() const { return m_bHasPosition; }
    // match: 0x011BA260
    void SetInnerRadiusDoesNotSpacialise(const bool bNoSpacial) { m_bInnerRadiusNotSpacial = bNoSpacial; }
    void SetVolume(const float fVolume);
    void SetPitch(const float fPitch);
    void SetPitchUsesTimescale(const bool bUseTimescale);
    void SetPos(const Asura_Vector_3 &vPos);
    void SetFixedSoundFieldPos(const Asura_Vector_2 &vPos);
    void SetRandomPos(const Asura_Vector_3 &vPos);
    void SetRadii(const float fInner, const float fOuter);
    void SetCuboid(const Asura_Vector_3 &vInner, const Asura_Vector_3 &vOuter, const Asura_Quat &qOrient);
    void SetInvertClipVolume(const bool bInvert);
    void SetClipVolume(const Asura_VolumeGroup *const pxClipVolume);
    void SetClipFadeRange(const float fFadeRange);
    void SetUsingOcclusion(bool bOcclusion);
    // match: 0x01186470
    bool IsUsingOcclusion() const { return m_bUsingOcclusion; }
    void SetUsingDistanceFiltering(bool bFilter);
    bool IsUsingDistanceFiltering() const;
    void SetReverbSendLevel(float fLevel);
    float GetReverbSendLevel() const;
    void SetUsingReverb(bool bReverb);
    bool IsUsingReverb() const;
    void SetMasterDSPWetDry(float fWetDry);
    float GetMasterDSPWetDry() const;
    void SetUsingMasterDSP(bool bDSP);
    bool IsUsingMasterDSP() const;
    void SetRearFill(const bool bRearFill);
    void SetRearFill(const float fRearFill);
    float GetRearFillAmplitude() const;
    void SetUsingDoppler(const bool bDoppler);
    // match: 0x01188AF0
    bool IsUsingDoppler() const { return m_bUsingDoppler; }
    // match: 0x011BA2B0
    void SetAxDGraph(const Asura_Audio_Graph *pxGraph) { m_pxAxDGraph = pxGraph; }
    // match: 0x01195A50
    void SetIsSidechainSource(bool bSideChainSource) { m_bIsSidechainSource = bSideChainSource; }
    bool IsSidechainSource();
    virtual void Update(const bool bForceUpdate);
    virtual void EnqueueWave(const unsigned int uWave) = 0;
    virtual void Start() = 0;
    virtual bool IsPlaying() const = 0;
    virtual float GetPlayPosition() const = 0;
    virtual bool SetSubmixOutputs(const int *piSubmixes, const unsigned int uNumSubmixes) = 0;
    virtual void ClearSubmixOutputs() = 0;
    // match: 0x01185880
    virtual bool IsPreparing() const { return false; }
    virtual void Pause() = 0;
    virtual void Unpause() = 0;
    virtual void EnableMusicCrossfade() = 0;
    virtual void DisableMusicCrossfade() = 0;

protected:
    float GetVolume() const;
    float GetPitch() const;
    float GetSpeakerAmplitude(Asura_Audio_System::Speakers eSpeaker) const;
    float GetDistanceFilterFactor() const;
    float GetOcclusionFactor() const;
    void GetNearestListener(unsigned int *puListener) const;
    float GetRelativeSoundDistanceFromInner(unsigned int *puListener) const;
    float GetRelativeSoundDistanceFromPoint(unsigned int *puListener) const;
    float GetRelativeSoundDistanceFromPoint(unsigned int uListener) const;
    float GetSoundDistanceFromPoint(unsigned int uListener) const;
    float GetReverbSendLevelInternal() const;
    bool IsUsingAxDGraph() const;
    ASURA_AUDIO_SPEAKER_MAPPING GetSpeakerMappingType() const;
    Asura_Vector_3 GetPosition() const;
    float GetHRTFFactor() const;
    void SetIsMusic(bool bMusic);
    bool IsMusic() const;
    void GetNearestPointOnCuboidVolume(const Asura_Vector_3 &vPos, Asura_Vector_3 &vOut);
    const char *m_szFilename;
    virtual unsigned int GetNumChannels() const = 0;

private:
    void SetAllSpeakerAmplitudes(const float fAmp, const bool bSave);
    void UpdateSpeakerAmplitudes(const float fAmp, const Asura_Vector_3 &vPos, const unsigned int uListener, const float fDist);
    void SetAllSpeakerMinAmplitudes(const float fAmp);
    void UpdateClippedAmplitude(const unsigned int uListener);
    float CalcVolFalloff(const Asura_Vector_3 &vPos, const Asura_Vector_3 &vListenerPos, const Asura_Vector_3 &vNearest) const;
    float CalcVolFalloff(const float fDist, const float fInner, const float fOuter) const;
    static void PreUpdate();
    static void PostUpdate();
    bool ShouldUpdateOcclusion();
    void UpdateOcclusionData();
    void GetOcclusionForLeastOccludedListener(float &fOcclusion, Asura_Vector_3 &vPos);
    float GetOcclusionForListener(const unsigned int uListener);
    void UpdateDopplerFactor();
    float GetDopplerFactor() const;
    void UpdateHRTFFactor(unsigned int uListener, float fDist);

    enum FalloffType {
        FALLOFF_TYPE_NOT_SET = 0,
        FALLOFF_TYPE_SPHERICAL = 1,
        FALLOFF_TYPE_CUBOID = 2
    };

    enum CameraPos {
        LISTENER_POS_LAST_FRAME = 0,
        LISTENER_POS_THIS_FRAME = 1
    };

    struct Falloff_Spherical {
        float m_fInnerRadius;
        float m_fOuterRadius;
    };

    struct Falloff_Cuboid {
        Asura_Vector_3 m_xCuboidInner;
        Asura_Vector_3 m_xCuboidOuter;
        Asura_Quat m_xOrient;
    };

    Falloff_Spherical m_xSphericalFalloff;
    Falloff_Cuboid m_xCuboidFalloff;
    float m_fSpeakerAmplitudes[8];
    float m_fSavedSpeakerAmplitudes[8];
    Asura_Vector_3 m_xPosition;
    Asura_Vector_3 m_xVelocity;
    Asura_Vector_3 m_xRandomPos;
    float m_fVolume;
    float m_fPitch;
    const Asura_VolumeGroup *m_pxClipVolume;
    float m_fClippedAmplitude;
    float m_fClipFadeRange;
    FalloffType m_eFalloffType;
    ASURA_AUDIO_SPEAKER_MAPPING m_eSpeakerMappingType;
    ASURA_AUDIO_SPATIAL_SOURCE m_eSpatialSource;
    float m_fOcclusionFactor;
    float m_fDesiredOcclusionFactor;
    unsigned short m_uOcclusionUpdateCounter;
    float m_fDopplerFactor;
    float m_fHRTFFactor;
    float m_fRearFillAmplitude;
    float m_fMasterDSPWetDry;
    float m_fReverbSendLevel;
    bool m_bUsingDistanceFiltering;
    bool m_bUsingDoppler;
    bool m_bIsMusic;
    bool m_bIsSidechainSource;
    bool m_bPitchUsesTimescale;
    bool m_bInvertClipVolume;
    bool m_bHasPosition;
    bool m_bPositionSetThisFrame;
    bool m_bInnerRadiusNotSpacial;
    bool m_bUsingOcclusion;
    bool m_bHasInitialisedOcclusion;
    const Asura_Audio_Graph *m_pxAxDGraph;
    static unsigned short s_uActiveOcclusionCounter;
    static unsigned int s_uTicksSpentOnOcclusion;
    static Asura_Vector_3 s_xListenerPosition[2];
};

// vtable: 0x0199C378
class Asura_Sound_Penetration : public Asura_Penetration {
public:
    Asura_Sound_Penetration();
    virtual ~Asura_Sound_Penetration();
    virtual float GetStoppingPower(unsigned int uMaterial) const;
    virtual float GetStoppingPower(const Asura_LOS_OutputData &xLOSData, unsigned short uTriangle) const;
    virtual unsigned int GetMaxEnvironmentLoSHits() const;
    virtual unsigned int GetMaxEntityLoSHits() const;
    void SetMaxEnvironmentLoSHits(const int iMaxHits);
    void SetMaxEntityLoSHits(const int iMaxHits);
    void SetDefaults();

private:
    int m_iMaxEnvLoS;
    int m_iMaxEntityLoS;
};
