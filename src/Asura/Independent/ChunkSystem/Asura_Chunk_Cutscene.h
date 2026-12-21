#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Core/Asura_Maths.h"

class Asura_String;
class Asura_Cutscene;
class Asura_Cutscene_Actor;
class Asura_Cutscene_Event;

class Asura_Chunk_Cutscene : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);

    int NumberOfActors;
    int NumberOfEvents;
    Asura_Vector_3 Position;

    static Asura_Cutscene_Actor *&GetNextActor();
    static Asura_Cutscene_Event *&GetNextEvent();
    static Asura_Cutscene_Actor *GetActor(const Asura_String &xName);

    static Asura_Cutscene *CurrentCutscene;
    static int NextActorIndex;
    static int NextEventIndex;
};

// guess: the chunk version limits the assertions in the cutscene chunk readers name
#define ASURA_CHUNK_CUTSCENE_VERSION 24
#define ASURA_CHUNK_ACTOR_VERSION 27
#define ASURA_CHUNK_CUTSCENETRACK_VERSION 7
#define ASURA_CHUNK_CUTSCENEATTACHMENT_VERSION 4
#define ASURA_CHUNK_CUTSCENEEVENT_VERSION 16
#define uASURA_CUTSCENE_EVENT_MATERIALRESPONSEOVERRIDE_VERSION 0
#define uASURA_CUTSCENE_EVENT_SKINELEMENTVISIBILITY_VERSION 0
#define uASURA_CUTSCENE_EVENT_FSFX_VERSION 0

class Asura_Cutscene_Track;
class Asura_Cutscene_Attachment;

// pdbx: 0x2040A, 24 bytes
class Asura_Chunk_Actor : public Asura_Chunk_Header {
public:
    bool Process(int fileHandle);

    /* 0x0010 */ int Type;
    /* 0x0014 */ int NumberOfTracks;

    static Asura_Cutscene_Track *&GetNextTrack();
    static Asura_Cutscene_Attachment *&GetNextAttachment();

    static Asura_Cutscene_Actor *CurrentActor;
    static int NextTrackIndex;
};

// pdbx: 0x22336, 20 bytes
class Asura_Chunk_CutsceneTrack : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);

    /* 0x0010 */ int NumberOfPoints;

    enum ChunkFlags {
        ChunkFlag_HasDurationArray = 1,
    };
};

// pdbx: 0x2233B, 20 bytes
class Asura_Chunk_CutsceneAttachment : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);

    /* 0x0010 */ int m_iType;
};

// pdbx: 0x20401, 24 bytes
class Asura_Chunk_CutsceneEvent : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);

    /* 0x0010 */ int Type;
    /* 0x0014 */ float TriggerTime;
};
