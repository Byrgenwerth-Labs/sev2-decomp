#pragma once

class Asura_Audio_Voice;
class Asura_Chunk_Stream;
class Asura_Dynamic_Music_JoinRelease_Trigger_Data;
class Asura_Dynamic_Music_Layer_Transition_Trigger_Data;
class Asura_Dynamic_Music_Play_Trigger_Data;
class Asura_Dynamic_Music_Stop_Trigger_Data;
class Asura_Dynamic_Music_Trigger_Data;
template <typename T> class Asura_List;
class Asura_Message;
class Asura_ServerEntity_DynamicMusicTrigger;
class Asura_String;
class Asura_Vector_2;

// guess: Asura_Dynamic_Music_TriggerTypes: read by 20 modules; narrowest common header (20 readers)
// pdbx: 0x148E1, 4 bytes
enum Asura_Dynamic_Music_TriggerTypes {
    DYNAMIC_MUSIC_TRIGGER_TRANSITION = 0,
    DYNAMIC_MUSIC_TRIGGER_PLAY = 1,
    DYNAMIC_MUSIC_TRIGGER_STOP = 2,
    DYNAMIC_MUSIC_TRIGGER_JOINRELEASE = 3,
    DYNAMIC_MUSIC_NUM_TRIGGER_TYPES = 4,
};

// pdbx: 0x148DD, 112 bytes
class Asura_Dynamic_Music_TrackData {
public:
    enum {
        CURRENT_DATA_VERSION = 11,
    };
    enum QUANTISATION {
        QUANTISATION_BARS = 0,
        QUANTISATION_BEATS = 1,
        QUANTISATION_TIME = 2,
    };
    Asura_Dynamic_Music_TrackData() { SetDefaults(); }
    ~Asura_Dynamic_Music_TrackData() {}
    /* 0x0000 */ Asura_String m_xName;
    /* 0x000C */ Asura_String m_axLayerFiles[3];
    /* 0x0030 */ float m_fBodyOffset;
    /* 0x0034 */ float m_fOutroOffset;
    /* 0x0038 */ float m_fTrackStart;
    /* 0x003C */ float m_fTrackEnd;
    /* 0x0040 */ float m_fVolume;
    /* 0x0044 */ float m_afLayerVolumes[3];
    /* 0x0050 */ float m_fBPM;
    /* 0x0054 */ int m_iBeatsPerBar;
    /* 0x0058 */ Asura_Dynamic_Music_TrackData::QUANTISATION m_eQuantiseTrackStart;
    /* 0x005C */ Asura_Dynamic_Music_TrackData::QUANTISATION m_eQuantiseTrackEnd;
    /* 0x0060 */ Asura_Dynamic_Music_TrackData::QUANTISATION m_eQuantiseBodyOffset;
    /* 0x0064 */ Asura_Dynamic_Music_TrackData::QUANTISATION m_eQuantiseOutroOffset;
    /* 0x0068 */ bool m_bMicroCrossFade;
    /* 0x006C */ unsigned int m_uMixerChannel;
    void SetDefaults();
    Asura_Dynamic_Music_TrackData &operator=(const Asura_Dynamic_Music_TrackData &);
    void ValidateQuantisation(int &iQuantisation);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    float GetBarDuration() const;
    float RoundTimeToBars(float fTime);
    float RoundTimeUpToBars(float fTime);
};

// guess: Asura_Dynamic_Music_ActiveTrack: out-of-line functions in Asura_Dynamic_Music_System.cpp (45)
// pdbx: 0x23E68, 72 bytes
class Asura_Dynamic_Music_ActiveTrack {
public:
    enum StartOffset {
        START_OFFSET_BODY = 0,
        START_OFFSET_OUTRO = 1,
        START_OFFSET_NONE = 2,
    };
    enum {
        ACTIVE_TRACK_LOADSAVE_STATE_VERSION = 1,
    };
    enum SeekState {
        SEEK_STATE_NONE = 0,
        SEEK_STATE_PREPARING = 1,
        SEEK_STATE_READY = 2,
    };
    Asura_Dynamic_Music_ActiveTrack();
    ~Asura_Dynamic_Music_ActiveTrack();
    void SetTrackData(Asura_Dynamic_Music_TrackData *pxTrackData);
    void BeginPlayback();
    void Update();
    void Clear();
    bool IsPreparing() const;
    void SetShouldLoop(const bool bLoop);
    void SetLayerVolume(const int iLayer, const float fVolume);
    void SetLayerMaxVolume(const int iLayer, const float fVolume);
    void SetLayerMinVolume(const int iLayer, const float fVolume);
    void SetAllLayerVolumes(const float fVolume);
    void SetAllLayerMaxVolume(const float fVolume);
    void SetStartOffset(Asura_Dynamic_Music_ActiveTrack::StartOffset eStartOffset);
    void PrepareToSeekToPosition(const float fSeekPosition);
    void ActivateSeek();
    bool IsSeekState_None();
    bool IsSeekState_Preparing();
    bool IsSeekState_Ready();
    bool IsSeekingToLoop();
    float GetPlayTime() const;
    float GetBodyTime() const;
    float GetOutroTime() const;
    float GetIntroDuration() const;
    float GetOutroDuration() const;
    float GetBodyDuration() const;
    float GetBarDuration() const;
    float GetNextBarBoundry() const;
    bool HitBarBoundary() const;
    bool IsPlaying() const;
    bool ShouldPlayAfterStateLoad() const;
    bool IsCompleted() const;
    void Pause();
    void Unpause();
    unsigned int GetNameHash() const;
    const char *GetName() const;
    void WriteStateToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadStateFromChunkStream(Asura_Chunk_Stream &xStream);
    void CreateVoicesPostStateLoad();
    void Debug_RenderInfo(Asura_Vector_2 xTopLeft, Asura_Vector_2 xBottomRight, const bool bReducedInfo);
private:
    Asura_Audio_Voice *GetLayerVoice(const int iLayer) const;
    Asura_Audio_Voice *GetLayerSeekVoice(const int iLayer) const;
    float CalculateFinalVolume(int iLayer) const;
    float GetMixerLevel() const;
    float GetMasterDSPWetDry() const;
    /* 0x0000 */ Asura_Dynamic_Music_TrackData *m_pxTrackData;
    /* 0x0004 */ int m_iLayerHandles[3];
    /* 0x0010 */ int m_iLayerSeekHandles[3];
    /* 0x001C */ bool m_bShouldLoop;
    /* 0x001D */ bool m_bPlaying;
    /* 0x001E */ bool m_bPlayingSavedState;
    /* 0x0020 */ float m_fLastBarBoundary;
    /* 0x0024 */ bool m_bHitBarBoundaryThisFrame;
    /* 0x0028 */ Asura_Dynamic_Music_ActiveTrack::SeekState m_eSeekState;
    /* 0x002C */ bool m_bPendingSeekIsLoop;
    /* 0x0030 */ float m_fSeekPos;
    /* 0x0034 */ float m_fLayerVolumes[3];
    /* 0x0040 */ Asura_Dynamic_Music_ActiveTrack::StartOffset m_eStartOffset;
    /* 0x0044 */ bool m_bCompleted;
};

// guess: Asura_Dynamic_Music_ActiveTrigger: out-of-line functions in Asura_Dynamic_Music_System.cpp (5)
// pdbx: 0x1C96E, 12 bytes
class Asura_Dynamic_Music_ActiveTrigger {
public:
    /* 0x0000 */ bool m_bTriggerActive;
    /* 0x0004 */ unsigned int m_uTriggerHash;
    /* 0x0008 */ float m_fTriggerTime;
    bool IsActivated();
    void Activate(const float fStartTime);
    void Clear();
    void WriteStateToChunkStream(Asura_Chunk_Stream &xStream);
    void ReadStateFromChunkStream(Asura_Chunk_Stream &xStream);
};

// guess: Asura_Dynamic_Music_System: out-of-line functions in Asura_Dynamic_Music_System.cpp (40)
// pdbx: 0x148CA, 1 bytes
class Asura_Dynamic_Music_System {
public:
    enum TrackParts {
        TRACK_PART_INTRO = 0,
        TRACK_PART_BODY = 1,
        TRACK_PART_OUTRO = 2,
    };
    enum {
        DYNAMIC_MUSIC_LOADSAVE_STATE_VERSION = 4,
    };
    enum ActiveTracks {
        ACTIVE_TRACK_PRIMARY = 0,
        ACTIVE_TRACK_SECONDARY = 1,
        NUM_ACTIVE_TRACKS = 2,
    };
    enum ResumeState {
        RESUME_STATE_NONE = 0,
        RESUME_STATE_LOADING = 1,
        RESUME_STATE_CREATING = 2,
        RESUME_STATE_PREPARING = 3,
    };
    Asura_Dynamic_Music_System();
    ~Asura_Dynamic_Music_System();
    static void Initialise();
    static void Update();
    static void Reset();
    static void Shutdown();
    static void Stop();
    static bool IsPlaying();
    static void Pause();
    static void Unpause();
    static bool IsPaused();
    static void HandleMessage(const Asura_Message *pxMessage);
    static char *GetLayerName(const int iIndex);
    static void SetLayerName(const int iIndex, Asura_String xString);
    static void WriteStateToChunkStream(Asura_Chunk_Stream &xStream);
    static void ReadStateFromChunkStream(Asura_Chunk_Stream &xStream);
    static bool IsRestoringState();
    static int GetNumberOfTracks();
    static Asura_Dynamic_Music_TrackData *GetTrackByIndex(const int iIndex);
    static Asura_Dynamic_Music_TrackData *GetTrackByHash(unsigned int uNameHash);
    static bool TrackExists(unsigned int uNameHash);
    static Asura_Dynamic_Music_TrackData *CreateNewTrack();
    static void DeleteTrack(unsigned int uNameHash);
    static bool TrackIsPlaying(unsigned int uNameHash);
    static float GetTrackPlayTime(unsigned int uNameHash);
    static bool ActivateTrigger(unsigned int uTriggerHash, const Asura_ServerEntity_DynamicMusicTrigger *pxTriggeringEntity);
    static bool IsTriggerActive(unsigned int uTriggerHash);
    static Asura_Dynamic_Music_Trigger_Data *CreateNewTriggerData();
    static int GetNumberOfTriggerData();
    static Asura_Dynamic_Music_Trigger_Data *GetTriggerDataByHash(const unsigned int uTriggerHash);
    static Asura_Dynamic_Music_Trigger_Data *GetTriggerDatabyIndex(const int iIndex);
    static void DeleteTriggerData(unsigned int uTriggerHash);
    static float GetMusicMixerVolume();
    static bool GetMusicMixerUsesMasterDSP();
    static void Debug_GetCompactInfo(char *const szTrackName, char *const szTriggerSummmary, unsigned int uSizeOfBuffers);
    static void Debug_RenderInfo(Asura_Vector_2 xTopLeft, Asura_Vector_2 xBottomRight);
private:
    static void Update_Resuming();
    static void Update_LayerTransTrigger(const Asura_Dynamic_Music_Layer_Transition_Trigger_Data *pxData);
    static void Update_PlayTrigger(const Asura_Dynamic_Music_Play_Trigger_Data *pxData);
    static void Update_StopTrigger(const Asura_Dynamic_Music_Stop_Trigger_Data *pxData);
    static void Update_JoinReleaseTrigger(const Asura_Dynamic_Music_JoinRelease_Trigger_Data *pxData);
    static void CheckQueueMixerPreset(const Asura_Dynamic_Music_Trigger_Data *pxData, const float fOldTriggerTime, const bool bIsPlayTrigger);
    static void FinishedWithCurrentTrigger();
    static void CheckForImmediateStopTrigger();
    static Asura_List<Asura_Dynamic_Music_TrackData> s_xTracks;
    static Asura_String s_axLayerNames[3];
    static Asura_List<Asura_Dynamic_Music_ActiveTrigger> s_xActiveTriggerList;
    static Asura_Dynamic_Music_ActiveTrigger *s_pxCurrentTrigger;
    static Asura_Dynamic_Music_ActiveTrack *s_pxActiveTracks[2];
    static Asura_List<Asura_Dynamic_Music_Trigger_Data> s_xTriggerDataList;
    static float s_fMusicMixerVolume;
    static volatile Asura_Dynamic_Music_System::ResumeState s_eResumeState;
    static int s_iPaused;
    static bool s_bInitialised;
};
