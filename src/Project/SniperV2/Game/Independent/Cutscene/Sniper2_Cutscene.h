#pragma once

#include "Cutscene/Asura_Cutscene.h"
// vtable: 0x019DB4C8
// vtable 0x019DB4C8 matches; unclaimed due to target Sniper2_Cutscene.obj having no .rtc contributions
class Sniper2_Cutscene : public Asura_Cutscene {
public:
    Sniper2_Cutscene(const Asura_String &xName);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Cutscene *pxChunk);

    enum {
        INVALID_CHUNK_VERSION = 0,
        PRE_SNIPER2_VERSION = 21,
        CURRENT_CHUNK_VERSION = 22
    };

    typedef Asura_Cutscene PARENT;
};
