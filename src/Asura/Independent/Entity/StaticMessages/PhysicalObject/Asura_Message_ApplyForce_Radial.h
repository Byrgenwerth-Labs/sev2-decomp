#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;
class Asura_String;

// pdbx: 0x23F28, 8 bytes
class Asura_Message_ApplyForce_Radial : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetSourceGuid(unsigned int);
    // match: 0x00D89520
    unsigned int GetSourceGuid() const { return m_uSourcePosObjectGuid; }
    void SetExtraInfoBPHash(unsigned int);
    // match: 0x00D89560
    unsigned int GetExtraInfoBPHash() const { return m_uExtraInfoBPHash; }
private:
    /* 0x0000 */ unsigned int m_uSourcePosObjectGuid;
    /* 0x0004 */ unsigned int m_uExtraInfoBPHash;
    static Asura_Message_ApplyForce_Radial *s_pxApplyRadialForceMessage;
    static Asura_String s_xObjectNameString;
public:
};