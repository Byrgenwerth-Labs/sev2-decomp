#pragma once

#include "Sound/Asura_Audio_Graph.h"
#include "Sound/Asura_Dynamic_Music_System.h"

class Asura_Chunk_Stream;

// pdbx: 0x1481C, 60 bytes
class Asura_Dynamic_Music_Layer_Transition_Trigger_Data {
public:
    enum {
        CURRENT_DATA_VERSION = 4,
    };
    enum Track {
        TRACK_PREVIOUS = 0,
        TRACK_NEXT = 1,
    };
    Asura_Dynamic_Music_Layer_Transition_Trigger_Data();
    // match: 0x011AD070
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
    ~Asura_Dynamic_Music_Layer_Transition_Trigger_Data() {}
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    float GetVolumeAtTime(const float fTime, Asura_Dynamic_Music_Layer_Transition_Trigger_Data::Track eTrack) const;
    float GetFinishTime(const bool bNextTrackHasIntro, const bool bPrimaryTrackIsPlaying) const;
    bool NeedToPlayOutro() const;
    Asura_Dynamic_Music_Layer_Transition_Trigger_Data &operator=(const Asura_Dynamic_Music_Layer_Transition_Trigger_Data &xRhs);
    /* 0x0000 */ unsigned int m_uTrack;
    /* 0x0004 */ float m_fPrevOutroStartOffset;
    /* 0x0008 */ float m_fPrevOutroEndOffset;
    /* 0x000C */ float m_fNextIntroStartOffset;
    /* 0x0010 */ float m_fNextIntroEndOffset;
    /* 0x0014 */ bool m_bUseIntro;
    /* 0x0015 */ bool m_bLoop;
    /* 0x0016 */ bool m_bMuteLayers[3];
    /* 0x001C */ Asura_Audio_Graph m_xPrevTrackAmplitude;
    /* 0x002C */ Asura_Audio_Graph m_xNewTrackAmplitude;
};

// guess: Asura_Dynamic_Music_JoinRelease_Trigger_Data: out-of-line functions in Asura_Dynamic_Music_System_Triggers.cpp (7)
// pdbx: 0x14933, 64 bytes
class Asura_Dynamic_Music_JoinRelease_Trigger_Data {
public:
    enum {
        CURRENT_DATA_VERSION = 2,
    };
    enum Actions {
        ACTION_NONE = 0,
        ACTION_ENABLE = 1,
        ACTION_DISABLE = 2,
    };
    struct LayerChange {
        /* 0x0000 */ Asura_Dynamic_Music_JoinRelease_Trigger_Data::Actions m_eAction;
        /* 0x0004 */ Asura_Audio_Graph m_xAmplitude;
    };
    Asura_Dynamic_Music_JoinRelease_Trigger_Data();
    ~Asura_Dynamic_Music_JoinRelease_Trigger_Data();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    float GetVolumeAtTime(const int iLayer, const float fTime) const;
    float GetFinishTime() const;
    Asura_Dynamic_Music_JoinRelease_Trigger_Data &operator=(const Asura_Dynamic_Music_JoinRelease_Trigger_Data &xRhs);
    /* 0x0000 */ Asura_Dynamic_Music_JoinRelease_Trigger_Data::LayerChange m_xLayerChanges[3];
    /* 0x003C */ bool m_bActivateOnBarBoundry;
};

// guess: Asura_Dynamic_Music_Play_Trigger_Data: out-of-line functions in Asura_Dynamic_Music_System_Triggers.cpp (5)
// pdbx: 0x14909, 12 bytes
class Asura_Dynamic_Music_Play_Trigger_Data {
public:
    enum {
        CURRENT_DATA_VERSION = 3,
    };
    Asura_Dynamic_Music_Play_Trigger_Data();
    ~Asura_Dynamic_Music_Play_Trigger_Data();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Dynamic_Music_Play_Trigger_Data &operator=(const Asura_Dynamic_Music_Play_Trigger_Data &xRhs);
    /* 0x0000 */ unsigned int m_uTrack;
    /* 0x0004 */ bool m_bMuteLayers[3];
    /* 0x0007 */ bool m_bUseIntro;
    /* 0x0008 */ bool m_bLoop;
};

// guess: Asura_Dynamic_Music_Stop_Trigger_Data: out-of-line functions in Asura_Dynamic_Music_System_Triggers.cpp (8)
// pdbx: 0x1491C, 24 bytes
class Asura_Dynamic_Music_Stop_Trigger_Data {
public:
    enum {
        CURRENT_DATA_VERSION = 4,
    };
    Asura_Dynamic_Music_Stop_Trigger_Data();
    ~Asura_Dynamic_Music_Stop_Trigger_Data();
    float GetVolumeAtTime(const float fTime) const;
    float GetFinishTime() const;
    bool NeedToPlayOutro() const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Dynamic_Music_Stop_Trigger_Data &operator=(const Asura_Dynamic_Music_Stop_Trigger_Data &xRhs);
    /* 0x0000 */ bool m_bActivateOnBarBoundry;
    /* 0x0001 */ bool m_bJustOutro;
    /* 0x0004 */ float m_fBodyEndTime;
    /* 0x0008 */ Asura_Audio_Graph m_xTrackAmplitude;
};

// guess: Asura_Dynamic_Music_Trigger_Data: out-of-line functions in Asura_Dynamic_Music_System_Triggers.cpp (7)
// pdbx: 0x148F4, 40 bytes
class Asura_Dynamic_Music_Trigger_Data {
public:
    enum {
        CURRENT_DATA_VERSION = 9,
    };
    union TriggerDataPointers {
        /* 0x0000 */ Asura_Dynamic_Music_Layer_Transition_Trigger_Data *m_pxLayerTransition;
        /* 0x0000 */ Asura_Dynamic_Music_Play_Trigger_Data *m_pxPlay;
        /* 0x0000 */ Asura_Dynamic_Music_Stop_Trigger_Data *m_pxStop;
        /* 0x0000 */ Asura_Dynamic_Music_JoinRelease_Trigger_Data *m_pxJoinRelease;
    };
    /* 0x0000 */ unsigned int m_uHash;
    /* 0x0004 */ Asura_Dynamic_Music_TriggerTypes m_eType;
    /* 0x0008 */ Asura_String m_xTriggerName;
    /* 0x0014 */ bool m_bQueue;
    /* 0x0018 */ unsigned int m_uMixerPresetToUnqueue;
    /* 0x001C */ unsigned int m_uMixerPresetToQueue;
    /* 0x0020 */ float m_fMixerQueueTime;
    /* 0x0024 */ Asura_Dynamic_Music_Trigger_Data::TriggerDataPointers TriggerData;
    Asura_Dynamic_Music_Trigger_Data();
    ~Asura_Dynamic_Music_Trigger_Data();
    void SetTriggerType(Asura_Dynamic_Music_TriggerTypes eNewType);
    void ReplaceTrackReferences(const unsigned int uOldHash, const unsigned int uNewHash);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Dynamic_Music_Trigger_Data &operator=(const Asura_Dynamic_Music_Trigger_Data &xRhs);
};
