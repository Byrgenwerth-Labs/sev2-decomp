#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;















class Sniper2_Message_StopVehicle : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;

public:
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    // match: 0x01517720
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }
    // match: 0x014797B0
    bool GetWasSentFromCode() const { return m_bWasSentFromCode; }
    // match: 0x01584580
    void SetWasSentFromCode(bool bVal) { m_bWasSentFromCode = bVal; }

private:
    bool m_bWasSentFromCode;

    enum {
        CURRENT_VERSION = 2
    };
};
