#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;

class Sniper2_Message_VehicleForceLinkToTake : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;

public:
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    // match: 0x0151AD60
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }
    // match: 0x01479770
    unsigned int GetLinkGuid() const { return m_uLinkGuid; }

    enum {
        CURRENT_VERSION = 0
    };

private:
    unsigned int m_uLinkGuid;
    static Sniper2_Message_VehicleForceLinkToTake *s_pxCurrentMsgData;
};
