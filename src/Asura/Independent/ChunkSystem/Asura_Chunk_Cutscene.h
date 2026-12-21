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
