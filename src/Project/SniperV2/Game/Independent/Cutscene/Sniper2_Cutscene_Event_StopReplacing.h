#pragma once

#include "Cutscene/Asura_Cutscene_Event.h"

class Asura_Chunk_CutsceneEvent;
class Asura_Chunk_Stream;
class Asura_Cutscene;

// guess: Sniper2_Cutscene_Event_StopReplacing: out-of-line functions in Sniper2_Cutscene_Event_StopReplacing.cpp (3)
// pdbx: 0x16512, 76 bytes, vtable 0x019DB54C
class Sniper2_Cutscene_Event_StopReplacing : public Asura_Cutscene_Event {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    Sniper2_Cutscene_Event_StopReplacing(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    void SetStop(bool);
private:
    /* 0x0048 */ bool m_bStop;
public:
    typedef Asura_Cutscene_Event PARENT;
};
