#pragma once

#include "Core/Asura_String.h"
#include "Core/Asura_Maths.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Collections/Deprecated/Asura_NameList.h"

class Asura_Chunk_Stream;
class Asura_Chunk_Cutscene;
class Asura_Cutscene_Actor;
class Asura_Cutscene_Actor_Camera;
class Asura_Cutscene_Event;
class Asura_Bounding_Rectangle;

class Asura_Cutscene {
public:
    struct ProfileData;

    Asura_Cutscene(const Asura_String &xName);
    virtual ~Asura_Cutscene();

    static Asura_Cutscene *AllocateCutscene(int iType, const Asura_String &xName);
    static Asura_Cutscene *Project_AllocateCutscene(int iType, const Asura_String &xName);
    static float Project_GetDefaultInitialFOV();

    virtual void PreDestructionCleanup();
    virtual void Initialise(bool bReset);
    virtual void Finish();
    virtual void SkipToEndOfCutscene();
    virtual float GetVolume() const;
    void SendAllMessages();
    virtual void PerformEndOfCutsceneTasks();
    virtual void Update(float fDeltaTime);
    void AdvanceToTime(float fTime);
    // match: 0x00D3B930
    bool IsAdvancingToTime() { return m_bAdvancingToTime; }
    virtual void Render();
    virtual void RenderShadows();
    virtual void RenderSubtitles();
    virtual void SetTexturePriority();
    static void GetSubtitleRect(Asura_Bounding_Rectangle &xRect);
    virtual void RenderSubtitle(const wchar_t *wszText, float fAlpha) const;
    virtual bool ShouldRenderWidescreenBars() const;
    bool IsPlaying() const;
    virtual bool IsAllowedToPlay() const;
    bool HasEverPlayed() const;
    bool HasSoundTrack() const;
    virtual bool ShouldUseSoundTrack() const;
    virtual bool ShouldPauseSoundTrackUntilFirstFrame() const;
    virtual bool SoundTrackContainsMusic() const;
    bool WouldCutsceneBePlayingAtThisTime(float fTime) const;
    const Asura_String &GetName() const;
    virtual int GetCutsceneType() const;
    void SetSubtitle(unsigned int uHash, float fDuration);
    void ResetEventsForActor(Asura_Cutscene_Actor *pxActor);
    // match: 0x00D45D00
    void EnableAllEvents() { m_uEnabledEvents = 0xFFFFFFFFu; }
    virtual void SetProfiling(bool bProfiling);
    bool IsProfiling() const;
    const ProfileData *GetProfileData() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Cutscene *pxChunk);
    bool ControlsCamera() const;
    bool IsControllingCamera() const;
    // match: 0x00D45F10
    bool IsSkippable() const { return (m_iCutsceneFlags & 512) != 0; }
    bool GetCoarseBoundingBox(Asura_Bounding_Box &xBox) const;
    bool IsUsingSoundTrack();
    virtual void LocaliseSoundName(const char *szIn, char *szOut, unsigned int uOutSize) const;
    Asura_Cutscene_Actor *FindCutsceneActor(unsigned int uHash);
    Asura_Cutscene_Actor *GetActorByName(const char *szName);
    Asura_Cutscene_Actor *GetActorByHash(unsigned int uHash);
    const Asura_Cutscene_Actor_Camera *GetActiveCamera() const;
    unsigned int GetNumberOfCameras() const;
    const Asura_Cutscene_Actor_Camera *GetCameraByIndex(unsigned int uIndex) const;
    Asura_Cutscene_Actor_Camera *GetCameraByIndex(unsigned int uIndex);
    bool SetActiveCamera(Asura_Cutscene_Actor_Camera *pxCamera);
    bool SetActiveCameraByName(const char *szName);
    bool SetActiveCameraByHash(unsigned int uHash);
    bool SetActiveCameraByIndex(unsigned int uIndex);
    void DisableCameraControl();
    void SetCutsceneEndTimeFromRealTimeDuration(float fDuration);
    void UpdateVolume(bool bImmediate);
    bool IsSkyboxCutscene() const;
    float GetTimer() const;
    void UpdateClipPlanes(float fNear, float fFar);
    void SetMixerPreset(unsigned int uHash);
    static float ConvertHorizontalToVerticalFOV(float fHFOV, float fAspect);
    static float ConvertVerticalToHorizontalFOV(float fVFOV, float fAspect);
    bool GetHadAnUpdate() const;

    Asura_String CutsceneName;
    Asura_String CutsceneDirectory;
    int NumberOfActors;
    Asura_Cutscene_Actor **Actors;
    int NumberOfEvents;
    Asura_Cutscene_Event **Events;
    Asura_String SoundTrackName;
    int SoundTrackHandle;
    float m_fSoundTrackVolume;
    float m_fCutsceneStartTime;
    float CutsceneEndTime;
    int m_iCutsceneFlags;
    bool PlaysOnServer;
    Asura_StaticMessageBlock m_xEndCutsceneMessageBlock;
    Asura_NameList SkinNames;
    Asura_NameList SkinFileNames;
    Asura_NameList AnimationNames;
    Asura_NameList AnimationFileNames;
    unsigned int m_uLightSets;
    unsigned int m_uMixerPreset;
    unsigned int m_uMixerPresetUsed;
    bool Playing;
    bool m_bHasEverPlayed;
    float Timer;
    bool UseSoundTrack;
    bool m_bSoundTrackContainsMusic;
    float m_fAudioStartTime;
    unsigned int m_uSubtitleHash;
    float m_fSubtitleStartTime;
    float m_fSubtitleEndTime;
    bool m_bWaitingForSoundTrack;
    bool m_bAdvancingToTime;
    bool m_bSkipMessagesAfterLoad;
    unsigned int m_uEnabledEvents;
    Asura_Cutscene_Actor_Camera *m_pxActiveCamera;
    unsigned int m_uGuid;
    Asura_Vector_3 Position;
    static bool ToolsPlayback;

protected:
    virtual bool CutsceneSoundTrackIsExclusive() const;
    ProfileData *m_pxProfileData;

private:
    int m_iNumberOfCameras;
    bool m_bIsControllingCamera;
    float m_fInitialNearClip;
    float m_fInitialFarClip;
    bool m_bHadAnUpdate;
    bool m_bSkipNextUpdate;
    unsigned int m_uSkipNextUpdateFrameStamp;
    Asura_Bounding_Box m_xCoarseBoundingBox;
};
























































// match: 0x00DAD790
inline bool Asura_Cutscene::GetCoarseBoundingBox(Asura_Bounding_Box &xAABB) const { xAABB = m_xCoarseBoundingBox; return true; }
