#pragma once

#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_String.h"
#include "Core/Asura_ModificationInfo.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Sound/Asura_Audio_Graph.h"
#define ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS 3

class Asura_Chunk_Stream;
class Asura_Dynamic_Music_ActiveTrack;
class Asura_Dynamic_Music_ActiveTrigger;
class Asura_Dynamic_Music_JoinRelease_Trigger_Data;
class Asura_Dynamic_Music_Layer_Transition_Trigger_Data;
class Asura_Dynamic_Music_Play_Trigger_Data;
class Asura_Dynamic_Music_Stop_Trigger_Data;
class Asura_Dynamic_Music_Trigger_Data;
class Asura_Message;
class Asura_ServerEntity_DynamicMusicTrigger;
class Asura_Vector_2;

// pdbx: 0x148E1
enum Asura_Dynamic_Music_TriggerTypes {
    DYNAMIC_MUSIC_TRIGGER_TRANSITION = 0,
    DYNAMIC_MUSIC_TRIGGER_PLAY = 1,
    DYNAMIC_MUSIC_TRIGGER_STOP = 2,
    DYNAMIC_MUSIC_TRIGGER_JOINRELEASE = 3,
    DYNAMIC_MUSIC_NUM_TRIGGER_TYPES = 4,
};

// pdbx: 0x1C98F, 8 bytes
class Asura_MsgData_DynamicMusic_Trigger {
public:
    /* 0x0000 */ unsigned int m_uTriggerHash;
    /* 0x0004 */ bool m_bHaltAutomation;
};

// pdbx: 0x1C991, 4 bytes
class Asura_MsgData_DynamicMusic_Automation {
public:
    /* 0x0000 */ unsigned int m_uAutomationPreset;
};

// pdbx: 0x148DD, 112 bytes
class Asura_Dynamic_Music_TrackData {
public:
    enum { CURRENT_DATA_VERSION = 11 };
    enum QUANTISATION {
        QUANTISATION_BARS = 0,
        QUANTISATION_BEATS = 1,
        QUANTISATION_TIME = 2,
    };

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
    Asura_Dynamic_Music_TrackData &operator=(const Asura_Dynamic_Music_TrackData &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;


































































































































































    // match: 0x011A6550
    Asura_Dynamic_Music_TrackData() { SetDefaults(); }
    ~Asura_Dynamic_Music_TrackData() {} // match: 0x011A4A50





























    // match: 0x011A65D0
    void SetDefaults()
    {
        m_xName = "";
        for (int i = 0; i < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; i++) {

            m_axLayerFiles[i] = "";
            m_afLayerVolumes[i] = 1.0f;




        }

        m_fBodyOffset = 0.0f;
        m_fOutroOffset = 0.0f;

        m_fTrackStart = 0.0f;
        m_fTrackEnd = 0.0f;

        m_fVolume = 1.0f;
        m_fBPM = 60.0f;
        m_iBeatsPerBar = 4;

        m_eQuantiseTrackStart = QUANTISATION_BARS;
        m_eQuantiseTrackEnd = QUANTISATION_BARS;
        m_eQuantiseBodyOffset = QUANTISATION_BARS;
        m_eQuantiseOutroOffset = QUANTISATION_BARS;

        m_bMicroCrossFade = true;

        m_uMixerChannel = 0xB39A6962u;
    }




































    // match: 0x00C24220
    void ValidateQuantisation(int &iQuantisation)
    {
        if (iQuantisation != QUANTISATION_BARS && iQuantisation != QUANTISATION_BEATS && iQuantisation != QUANTISATION_TIME) {
            iQuantisation = QUANTISATION_BARS;
        }
    }

    // match: 0x00C23D90
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream)
    {
        Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
        xHelper.ReadAndCheckVersion(11u);
        xHelper.Read(0u, m_xName);

        int iNumLayers = 0;
        xHelper.Read(0u, iNumLayers);

        ASURA_ASSERT(iNumLayers == ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS, "DMS num layers mismatch");

        for (int i = 0; i < iNumLayers; i++) {
            xHelper.Read(0u, m_axLayerFiles[i]);
        }

        xHelper.Read(0u, m_fBodyOffset);
        xHelper.Read(0u, m_fOutroOffset);
        xHelper.Read(0u, m_fVolume);
        xHelper.SkipOld(0u, 9u, 4u);
        xHelper.Read(9u, m_fBPM);
        xHelper.Read(0u, m_iBeatsPerBar);
        xHelper.SkipOld(2u, 8u, 1u);

        bool bLoopRegionSnapToBars;
        if (xHelper.ReadOld(3u, 6u, bLoopRegionSnapToBars)) {
            m_eQuantiseBodyOffset = QUANTISATION_BARS;
            m_eQuantiseOutroOffset = QUANTISATION_BARS;
        } else {
            m_eQuantiseBodyOffset = QUANTISATION_TIME;
            m_eQuantiseOutroOffset = QUANTISATION_TIME;
        }

        if (xHelper.GetVersion() >= 4u) {
            Asura_ModificationInfo::SkipInChunkStream(xStream);
        }

        xHelper.Read(5u, m_fTrackStart);
        xHelper.Read(5u, m_fTrackEnd);

        bool bTrackRegionSnapToBars;
        if (xHelper.ReadOld(5u, 6u, bTrackRegionSnapToBars)) {
            m_eQuantiseTrackStart = QUANTISATION_BARS;
            m_eQuantiseTrackEnd = QUANTISATION_BARS;
        } else {
            m_eQuantiseTrackStart = QUANTISATION_TIME;
            m_eQuantiseTrackEnd = QUANTISATION_TIME;
        }

        int iTemp;
        xHelper.Read(6u, iTemp);
        ValidateQuantisation(iTemp);
        m_eQuantiseBodyOffset = static_cast<QUANTISATION>(iTemp);

        xHelper.Read(6u, iTemp);
        ValidateQuantisation(iTemp);
        m_eQuantiseOutroOffset = static_cast<QUANTISATION>(iTemp);

        xHelper.Read(6u, iTemp);
        ValidateQuantisation(iTemp);
        m_eQuantiseTrackStart = static_cast<QUANTISATION>(iTemp);

        xHelper.Read(6u, iTemp);
        ValidateQuantisation(iTemp);
        m_eQuantiseTrackEnd = static_cast<QUANTISATION>(iTemp);

        xHelper.Read(7u, m_bMicroCrossFade, true);
        xHelper.Read(10u, m_uMixerChannel, 0xB39A6962u);

        for (int i = 0; i < iNumLayers; i++) {
            xHelper.Read(11u, m_afLayerVolumes[i], 1.0f);
        }
    }




























































    // match: 0x0119F6D0
    float GetBarDuration() const
    {
        if (m_fBPM == 0.0f) {

            return 0.0f;
        }
        return (60.0f / m_fBPM) * m_iBeatsPerBar;
    }
    // match: 0x0119F900
    float RoundTimeToBars(float fTime)
    {


        const float fBarDuration = GetBarDuration();



        const float fOffsetBase = -m_fBodyOffset + (fBarDuration * 1000.0f);

        fTime += fOffsetBase;
        fTime += fBarDuration * 0.5f;

        const int iNumBars = (int)(fTime / fBarDuration);
        const float fRemainder = fTime - (iNumBars * fBarDuration);
        fTime -= fRemainder;

        return fTime - fOffsetBase;
    }
    // match: 0x011A0BD0
    float RoundTimeUpToBars(float fTime)
    {


        return RoundTimeToBars(fTime + (GetBarDuration() * 0.5f));
    }
};

// pdbx: 0x148CA, 1 bytes
class Asura_Dynamic_Music_System {
    friend class Asura_Chunk_DynamicMusic;
    friend class Asura_Chunk_DynamicMusic_Common;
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
    static void HandleMessage(const Asura_Message *);
    static char *GetLayerName(const int);
    static void SetLayerName(const int, Asura_String);
    static void WriteStateToChunkStream(Asura_Chunk_Stream &);
    static void ReadStateFromChunkStream(Asura_Chunk_Stream &);
    static bool IsRestoringState();
    static int GetNumberOfTracks();
    static Asura_Dynamic_Music_TrackData *GetTrackByIndex(int);
    static Asura_Dynamic_Music_TrackData *GetTrackByHash(unsigned int);
    static bool TrackExists(unsigned int);
    static Asura_Dynamic_Music_TrackData *CreateNewTrack();
    static void DeleteTrack(unsigned int);
    static bool TrackIsPlaying(unsigned int);
    static float GetTrackPlayTime(unsigned int);
    static bool ActivateTrigger(unsigned int, const Asura_ServerEntity_DynamicMusicTrigger *);
    static bool IsTriggerActive(unsigned int);
    static Asura_Dynamic_Music_Trigger_Data *CreateNewTriggerData();
    static int GetNumberOfTriggerData();
    static Asura_Dynamic_Music_Trigger_Data *GetTriggerDataByHash(const unsigned int);
    static Asura_Dynamic_Music_Trigger_Data *GetTriggerDatabyIndex(const int);
    static void DeleteTriggerData(unsigned int);
    static float GetMusicMixerVolume();
    static bool GetMusicMixerUsesMasterDSP();
    static void Debug_GetCompactInfo(char *const, char *const, unsigned int);
    static void Debug_RenderInfo(const Asura_Vector_2, const Asura_Vector_2);
private:
    static void Update_Resuming();
    static void Update_LayerTransTrigger(const Asura_Dynamic_Music_Layer_Transition_Trigger_Data *);
    static void Update_PlayTrigger(const Asura_Dynamic_Music_Play_Trigger_Data *);
    static void Update_StopTrigger(const Asura_Dynamic_Music_Stop_Trigger_Data *);
    static void Update_JoinReleaseTrigger(const Asura_Dynamic_Music_JoinRelease_Trigger_Data *);
    static void CheckQueueMixerPreset(const Asura_Dynamic_Music_Trigger_Data *, const float, const bool);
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
