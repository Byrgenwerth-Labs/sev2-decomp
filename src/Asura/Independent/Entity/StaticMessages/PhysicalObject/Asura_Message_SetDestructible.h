#pragma once

#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;













































// pdbx: 0x23F22, 1 bytes
class Asura_Message_SetDestructible : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 1,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetDestructible(bool);
    // match: 0x00E33540
    bool GetDestructible() const { return m_bDestructible; }
private:
    /* 0x0000 */ bool m_bDestructible;
public:
};


// guess: Asura_PhysicalObjectCustomEvent: read by 1 modules; narrowest common header (3 readers)
// pdbx: 0x6F58, 8 bytes
struct Asura_PhysicalObjectCustomEvent {
    /* 0x0000 */ unsigned int m_uNameHash;
    /* 0x0004 */ Asura_Entity_StaticMessageBlock m_xMessageBlock;
};
