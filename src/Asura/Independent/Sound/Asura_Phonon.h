#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_OrientedVolume.h"
#include "Network/Asura_GUID.h"
class Asura_Sound_Event;
class Asura_VolumeGroup;
class Asura_Phonon {
    friend class Asura_Chunk_SoundEvent_Phonon;
    friend class Asura_Phonon_Handler;
    friend class Asura_Phonon_System;
public:
    // match: 0x00C5AB90
    Asura_Phonon()
    {
        m_pxEvent = NULL;
        m_uGuid = 999;
        m_pxClipVolume = NULL;
        m_fClipFadeRange = 0.0f;
        m_fLastPlayedTime = -LargeFloat;
    }
    // match: 0x00C5AC70
    ~Asura_Phonon()
    {
        Shutdown();
    }
    const Asura_Phonon &operator=(const Asura_Phonon &xOther);
    void Initialise();
    void Shutdown();
    void Activate();
    void Deactivate();
    void Trigger();
    // match: 0x011AEBA0
    unsigned int GetGuid() const { return m_uGuid; }
    bool IsDestroyed() const;
    // match: 0x011B5230
    const Asura_Sound_Event *GetEvent() const { return m_pxEvent; }
    bool IsPlaying() const;
    void SetPosition(const Asura_Vector_3 &vPos);
    // match: 0x011BA440
    float GetInnerRadius() const { return m_fInnerRadius; }
    // match: 0x011BA480
    float GetOuterRadius() const { return m_fOuterRadius; }
    // match: 0x00E89D20
    Asura_Vector_3 GetPosition() const { return m_xPosition; }
    // match: 0x011B5270
    const Asura_Vector_3 *GetPositionPtr() const { return &m_xPosition; }
    Asura_Quat GetOrientation() const;
    // match: 0x011BA4C0
    bool GetUseCuboidFalloff() const { return m_bUseCuboidFalloff; }
    // match: 0x011BA500
    const Asura_Vector_3 &GetInnerCuboidRadius() const { return m_xInnerCuboidRadius; }
    // match: 0x011BA540
    const Asura_Vector_3 &GetOuterCuboidRadius() const { return m_xOuterCuboidRadius; }
    // match: 0x011BA580
    bool GetUseClipVolume() const { return m_bUseClipVolume; }
    // match: 0x011BA5D0
    bool GetInvertClipVolume() const { return m_bInvertClipVolume; }
    // match: 0x011BA620
    const Asura_VolumeGroup *GetClipVolume() const { return m_pxClipVolume; }
    // match: 0x011BA660
    float GetClipFadeRange() const { return m_fClipFadeRange; }
    // match: 0x011BA6A0
    bool GetUseOrient() const { return m_bUseOrient; }
    // match: 0x011BA6F0
    const Asura_Quat &GetOrient() const { return m_xOrient; }
    float GetReplayDelay() const;

private:
    void Set(const Asura_Phonon &xOther);
    void Restart();
    bool operator==(const Asura_Phonon &xOther) const;
    void CalculateLargestRadius();
    bool CurrentlyPlaying() const;
    bool HasValidSoundHandle() const;
    void CreateSound();
    void DestroySound(bool bAllowOutro);

    unsigned int m_uGuid;
    const Asura_Sound_Event *m_pxEvent;
    Asura_Vector_3 m_xPosition;
    float m_fInnerRadius;
    float m_fOuterRadius;
    float m_fPlayRadius;
    Asura_Vector_3 m_xInnerCuboidRadius;
    Asura_Vector_3 m_xOuterCuboidRadius;
    float m_fLargestRadius;
    Asura_VolumeGroup *m_pxClipVolume;
    Asura_Quat m_xOrient;
    float m_fClipFadeRange;
    float m_fReplayDelay;
    union {
        struct {
            unsigned int m_bUseCuboidFalloff : 1;
            unsigned int m_bStartsActive : 1;
            unsigned int m_bUseClipVolume : 1;
            unsigned int m_bInvertClipVolume : 1;
            unsigned int m_bUseOrient : 1;
            unsigned int m_bRetriggerable : 1;
            unsigned int m_bDelayTriggerUntilInRange : 1;
            unsigned int m_bUsePlayRadius : 1;
            unsigned int m_bUseRetriggerRadius : 1;
            unsigned int m_bUseRetriggerBoundingBox : 1;
        };
        unsigned int m_uFlags;
    };
    float m_fRetriggerRadius;
    Asura_Bounding_Box m_xRetriggerBoundingBox;
    int m_iSoundEventHandle;
    float m_fLastPlayedTime;
    bool m_bShouldTrigger;
    bool m_bHasLeftRetriggerVolume;
    bool m_bHasChanged;
    bool m_bIsActive;
};

class Asura_Phonon_Handler {
public:
    // match: 0x011B1EB0
    Asura_Phonon_Handler() {}
    // match: 0x011B2010
    ~Asura_Phonon_Handler()
    {
        Silence();
    }
    // match: 0x011AF810
    void Reset()
    {
        Silence();
        m_xPhononTree.Reset();
    }
    // match: 0x011AF870
    void Silence() { m_xPhononTree.Traverse(SilencePhonon); }
    // match: 0x011AF6C0
    void Update() { m_xPhononTree.Traverse(UpdatePhonon); }
    void Traverse(void (__cdecl *pfnCallback)(unsigned int, Asura_Phonon *));
    Asura_Phonon *AllocatePhonon(unsigned int uGuid);
    Asura_Phonon *AllocatePhonon(bool bMission);
    void DeallocatePhonon(Asura_Phonon *pxPhonon);
    // match: 0x00E73910
    Asura_Phonon *GetPhonon(unsigned int uGuid) { return m_xPhononTree.GetDataByHash(uGuid, true); }

private:
    Asura_TemplateHashTree<Asura_Phonon> m_xPhononTree;
    static void SilencePhonon(unsigned int uGuid, Asura_Phonon *pxPhonon);
    static void UpdatePhonon(unsigned int uGuid, Asura_Phonon *pxPhonon);
};

class Asura_Phonon_System {
    friend class Asura_Phonon_Handler;
public:
    static void Initialise();
    static void Update();
    static void Shutdown();
    static void Reset();
    static void Silence();
    static void Traverse(void (__cdecl *pfnCallback)(unsigned int, Asura_Phonon *));
    // match: 0x00E738B0
    static Asura_Phonon *GetPhonon(unsigned int uGuid) { return GetCurrentHandler().GetPhonon(uGuid); }
    // match: 0x00C5ACC0
    static Asura_Phonon *AllocatePhonon(unsigned int uGuid) { return GetCurrentHandler().AllocatePhonon(uGuid); }
    static Asura_Phonon *AllocatePhonon(bool bMission);
    static void DeallocatePhonon(Asura_Phonon *pxPhonon);
    static float GetPhononVolumeScale();
    static void DisablePhonons();
    static void EnablePhonons();
    // match: 0x011AEBE0
    static bool ArePhononsDisabled() { return s_bDisablePhonons; }
    static void PausePhononUpdates();
    static void ResumePhononUpdates();
    // match: 0x011AF720
    static bool AreUpdatesPaused() { return s_bPausePhononUpdates; }
    // match: 0x00C5AD20
    static Asura_Phonon_Handler &GetCurrentHandler() { return s_xHandler; }
    // match: 0x011AF760
    static void ResetNumPlayingPhonons() { s_uNumPlayingPhonons = 0; }
    static unsigned int GetNumPlayingPhonons();
    static unsigned int AllocatePhononGuid(bool bMission);

private:
    static float s_fVolumeScale;
    static bool s_bDisablePhonons;
    static bool s_bPausePhononUpdates;
    static unsigned int s_uNextCommonGuid;
    static unsigned int s_uNextMissionGuid;
    static unsigned int s_uNumPlayingPhonons;
    static Asura_Phonon_Handler s_xHandler;
};
