#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;

class Sniper2_Message_CommanderUnemerge : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;

public:
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;

    // match: 0x01518DB0
    // Sniper2_Message_CommanderUnemerge::GetDataSize
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }

    enum {
        CURRENT_VERSION = 0
    };
};
