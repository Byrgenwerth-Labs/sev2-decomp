#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23902, 8 bytes
class Sniper2_Message_SetSquadRoleLimit : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;

    // match: 0x01632310
    int GetRole() const { return m_iSquadRole; }
    // match: 0x01632350
    int GetLimit() const { return m_iLimit; }






    // match: 0x01517C40
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }
private:
    /* 0x0000 */ int m_iSquadRole;
    /* 0x0004 */ int m_iLimit;
public:
};
