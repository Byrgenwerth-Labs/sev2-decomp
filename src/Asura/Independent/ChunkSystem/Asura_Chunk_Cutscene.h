#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Core/Asura_Maths.h"

class Asura_String;
class Asura_Cutscene;
class Asura_Cutscene_Actor;
class Asura_Cutscene_Attachment;
class Asura_Cutscene_Event;
class Asura_Cutscene_Track;

#define ASURA_CHUNK_CUTSCENE_VERSION 24
#define ASURA_CHUNK_ACTOR_VERSION 27
#define ASURA_CHUNK_CUTSCENETRACK_VERSION 7
#define ASURA_CHUNK_CUTSCENEATTACHMENT_VERSION 4
#define ASURA_CHUNK_CUTSCENEEVENT_VERSION 16

// guess: the event chunk version limits the asserts name; the PDB records no constant for them
#define uASURA_CUTSCENE_EVENT_MATERIALRESPONSEOVERRIDE_VERSION 0
#define uASURA_CUTSCENE_EVENT_SKINELEMENTVISIBILITY_VERSION 0
#define uASURA_CUTSCENE_EVENT_FSFX_VERSION 0

class Asura_Chunk_Cutscene : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);

    int NumberOfActors;
    int NumberOfEvents;
    Asura_Vector_3 Position;

    static Asura_Cutscene_Actor *&GetNextActor();
    static Asura_Cutscene_Event *&GetNextEvent();
    static Asura_Cutscene_Actor *GetActor(const Asura_String &name);

    static Asura_Cutscene *CurrentCutscene;
    static int NextActorIndex;
    static int NextEventIndex;
};

class Asura_Chunk_Actor : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);

    int Type;
    int NumberOfTracks;

    static Asura_Cutscene_Track *&GetNextTrack();
    static Asura_Cutscene_Attachment *&GetNextAttachment();

    static Asura_Cutscene_Actor *CurrentActor;
    static int NextTrackIndex;
};

class Asura_Chunk_CutsceneTrack : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);

    int NumberOfPoints;

    enum ChunkFlags {
        ChunkFlag_HasDurationArray = 1,
    };
};

class Asura_Chunk_CutsceneAttachment : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);

    int m_iType;
};

class Asura_Chunk_CutsceneEvent : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle);

    int Type;
    float TriggerTime;
};
