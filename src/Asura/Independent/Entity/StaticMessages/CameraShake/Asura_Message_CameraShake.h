#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23E64, 8 bytes
class Asura_Message_CameraShake : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetShakeHash(unsigned int);
















































    // match: 0x013C1B30
    unsigned int GetShakeHash() const { return m_uShake; }
    void SetSourceGuid(unsigned int);
    // match: 0x013C1B70
    unsigned int GetSourceGuid() const { return m_uSourceGuid; }
private:
    /* 0x0000 */ unsigned int m_uShake;
    /* 0x0004 */ unsigned int m_uSourceGuid;
public:
};
