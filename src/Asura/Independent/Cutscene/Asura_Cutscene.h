#pragma once

#include "Core/Asura_String.h"
#include "Core/Asura_Maths.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Collections/Deprecated/Asura_NameList.h"
#include "FileAccess/Asura_FileAccess.h"
class Asura_Chunk_Stream;
class Asura_Chunk_Cutscene;
class Asura_Cutscene_Actor;
class Asura_Cutscene_Actor_Camera;
class Asura_Cutscene_Event;
class Asura_Bounding_Rectangle;
const float fASURA_DEFAULT_SUBTITLE_FADE_TIME = 0.25f;
// guess: declared with the class it types (GetCutsceneType)
enum Asura_Cutscene_Type {
    ACT_StandardCutscene = 0,
    ACT_FirstProjectSpecific = 1000,
};


































































// vtable: 0x0193CFD0
class Asura_Cutscene {
public:
    Asura_Cutscene(const Asura_String &xName);
    virtual ~Asura_Cutscene();

    static Asura_Cutscene *AllocateCutscene(int iType, const Asura_String &xName);
    static Asura_Cutscene *Project_AllocateCutscene(int iType, const Asura_String &xName);
    static float Project_GetDefaultInitialFOV();

    virtual void PreDestructionCleanup();
    virtual void Initialise(bool bReset);
    virtual void Finish();
    virtual void SkipToEndOfCutscene();
    // match: 0x00D27C50
    virtual float GetVolume() const { return 1.0f; }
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




    // match: 0x00D2B210
    bool IsPlaying() const { return Playing; }
    // match: 0x00D27C90
    virtual bool IsAllowedToPlay() const { return true; }
    bool HasEverPlayed() const;
    // match: 0x00D27D20
    bool HasSoundTrack() const { return UseSoundTrack; }
    // match: 0x00D27CD0
    virtual bool ShouldUseSoundTrack() const { return HasSoundTrack(); }
    // match: 0x00D27D60
    virtual bool ShouldPauseSoundTrackUntilFirstFrame() const { return true; }
    // match: 0x00D27DA0
    virtual bool SoundTrackContainsMusic() const { return m_bSoundTrackContainsMusic; }
    bool WouldCutsceneBePlayingAtThisTime(float fTime) const;









    // match: 0x00D28C50
    const Asura_String &GetName() const { return CutsceneName; }
    // match: 0x00D27DE0
    virtual int GetCutsceneType() const { return ACT_StandardCutscene; }
    void SetSubtitle(unsigned int uHash, float fDuration);
    void ResetEventsForActor(Asura_Cutscene_Actor *pxActor);






    // match: 0x00D45D00
    void EnableAllEvents() { m_uEnabledEvents = 0xFFFFFFFFu; }
    virtual void SetProfiling(bool bProfiling);
    struct ProfileData {
        /* 0x0000 */ bool bProfiling;
        /* 0x0004 */ unsigned int uTotalTris;
        /* 0x0008 */ unsigned int uMaxTris;
        /* 0x000C */ float fMinFPS;
        /* 0x0010 */ float fFPSSum;
        /* 0x0014 */ unsigned int uNumSamples;
    };
    bool IsProfiling() const;
    const ProfileData *GetProfileData() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Cutscene *pxChunk);
    bool ControlsCamera() const;














    // match: 0x00D33F60
    bool IsControllingCamera() const { return m_bIsControllingCamera; }
    // match: 0x00D45F10
    bool IsSkippable() const { return (m_iCutsceneFlags & 0x200) != 0; }

    // match: 0x00DAD790
    bool GetCoarseBoundingBox(Asura_Bounding_Box &xAABB) const { xAABB = m_xCoarseBoundingBox; return true; }
    bool IsUsingSoundTrack();
    virtual void LocaliseSoundName(const char *szIn, char *szOut, unsigned int uOutSize) const;
    Asura_Cutscene_Actor *FindCutsceneActor(unsigned int uHash);
    Asura_Cutscene_Actor *GetActorByName(const char *szName);
    Asura_Cutscene_Actor *GetActorByHash(unsigned int uHash);



















































    // match: 0x00D32900
    const Asura_Cutscene_Actor_Camera *GetActiveCamera() const { return m_pxActiveCamera; }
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






















    // match: 0x00D2E5F0
    bool IsSkyboxCutscene() const { return (m_iCutsceneFlags & 0x4000) ? true : false; }





    // match: 0x00D33FA0
    float GetTimer() const { return Timer; }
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



























































    // match: 0x00D27E20
    virtual bool CutsceneSoundTrackIsExclusive() const { return true; }
    ProfileData *m_pxProfileData;

private:
    mutable int m_iNumberOfCameras;
    bool m_bIsControllingCamera;
    float m_fInitialNearClip;
    float m_fInitialFarClip;
    bool m_bHadAnUpdate;
    bool m_bSkipNextUpdate;
    unsigned int m_uSkipNextUpdateFrameStamp;
    Asura_Bounding_Box m_xCoarseBoundingBox;
};
