#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;

class Sniper2_Message_AddAnchor : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;

public:
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }

    unsigned int GetAnchorGuid() const { return m_uAnchorGuid; }

    enum {
        CURRENT_VERSION = 0
    };

private:
    unsigned int m_uAnchorGuid;
    static Sniper2_Message_AddAnchor *s_pxCurrentMsgData;
};
