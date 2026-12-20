#pragma once

#include "Core/Asura_Maths.h"
#include "Sound/Asura_Sound_Event.h"

class Asura_Phonon;
class Asura_Sound_Event_Controller;
class Asura_Sound_VariablePlayParams;

class Asura_Sound_Event_Instance {
public:
    Asura_Sound_Event_Instance();
private:
    Asura_Sound_Event_Instance(const Asura_Sound_Event_Instance &);
public:
    ~Asura_Sound_Event_Instance();
    void Update(bool bForceUpdate);
    void Play(const Asura_Sound_Event *pxEvent, const Asura_Vector_3 *pxPos, float fVolumeScale, float fPitchScale);
    void Play(const Asura_Phonon *pxPhonon);
    void Stop();
    void FadeOut(float fDuration, bool bAllowOutro);
    void SetInitialPosition(const Asura_Vector_3 &xPos);
    void SetPosition(const Asura_Vector_3 &xPos);
    void SetVolumeScale(float fVolumeScale);
    void SetPitchScale(float fPitchScale);
    // match: 0x011C0D20
    bool IsLooping() const { return m_bEndlessPlayback; }
    float GetInnerRadius() const;
    float GetOuterRadius() const;
    // match: 0x011C23A0
    unsigned int GetInstanceGroupID() const { return m_uInstanceGroupID; }
    // match: 0x011BF280
    bool NoExternalHandle() const { return m_bNoExternalHandle; }
    // match: 0x011C0180
    void SetHasExternalHandle(bool bHasExternalHandle) { m_bNoExternalHandle = !bHasExternalHandle; }
    // match: 0x011B68A0
    bool IsPlaying() const { return m_bPlaying; }
    // match: 0x011C1650
    float GetVolumeScale() const { return m_fVolumeScale; }
    // match: 0x011B9880
    float GetVolumeScaleIncludingFade() const { return m_fVolumeScale * m_fVolumeFadeScale; }
    // match: 0x011B98D0
    float GetPitchScale() const { return m_fPitchScale; }
    // match: 0x011B8230
    bool GetUsePosition() const { return m_bUsePosition; }
    // match: 0x011B8270
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x011BA400
    const Asura_Phonon *GetPhonon() const { return m_pxPhonon; }
    // match: 0x011BF2C0
    bool IsRangeCulled() const { return m_bPlaying && !m_bPlayingInternal; }
    // match: 0x011B6430
    float GetEventFadeOut() const { return m_pxEvent ? m_pxEvent->GetFadeOutDuration() : 0.0f; }
    void AddPlayController(Asura_Sound_Event_Controller *pxController);
    void RemovePlayController(Asura_Sound_Event_Controller *pxController);
    // match: 0x011BF340
    const Asura_Sound_Event *GetEvent() const { return m_pxEvent; }
    unsigned int GetNumControllers() const;
    unsigned int GetNumVoices() const;
    // match: 0x011C1350
    float GetStartTime() const { return m_fStartTime; }
    // match: 0x011C1390
    unsigned int GetNumSoundRegistryUpdates() const { return m_uNumSoundRegistryUpdates; }
    // match: 0x011C13D0
    void IncrementNumSoundRegistryUpdates() { m_uNumSoundRegistryUpdates++; }
    // match: 0x011C01D0
    void ResetNumSoundRegistryupdates() { m_uNumSoundRegistryUpdates = 1; }
    // match: 0x011C0220
    void SetSourceGuid(unsigned int uSourceGuid) { m_uSourceGuid = uSourceGuid; }
    // match: 0x011C1420
    unsigned int GetSourceGuid() const { return m_uSourceGuid; }
    // match: 0x011C2A10
    void SetWaitingToBeReleased(bool bSet) { m_bWaitingToBeReleased = bSet; }
    // match: 0x011C1AC0
    bool GetWaitingToBeReleased() const { return m_bWaitingToBeReleased; }

private:
    void PlayInternal(bool bFirstPlay);
    void StopInternal();
    void UpdateRangeCulling(bool bFirstUpdate);
    void PlayIntroEvent();
    void PlayMainEvent();
    void PlayOutroEvent();
    void Reset();

    Asura_Sound_Event_Controller *m_apxFirstController[8];
    Asura_Sound_Event_Controller *m_apxPlayController[8];
    Asura_Vector_3 m_xPosition;
    unsigned int m_uSourceGuid;
    int m_iIntroSoundHandle;
    unsigned int m_uInstanceGroupID;
    unsigned int m_uQueuedMixerPreset;
    const Asura_Sound_Event *m_pxEvent;
    const Asura_Phonon *m_pxPhonon;
    unsigned int m_uNumPlayControllers;
    unsigned int m_uNumSoundRegistryUpdates;
    float m_fStartTime;
    float m_fVolumeScale;
    float m_fPitchScale;
    float m_fVolumeFadeRate;
    float m_fVolumeFadeScale;
    float m_fMaxOuterRadius;
    bool m_bWaitingToBeReleased;
    bool m_bNoExternalHandle;
    bool m_bPlaying;
    bool m_bPlayingInternal;
    bool m_bEndlessPlayback;
    bool m_bManageCulling;
    bool m_bUsePosition;
    bool m_bFadingOut;
    Asura_Sound_Event_Instance *operator=(const Asura_Sound_Event_Instance &);
};
