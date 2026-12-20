#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;
class Asura_String;

// guess: Asura_Message_ApplyForce_Linear: out-of-line functions in Asura_Message_ApplyForce_Linear.cpp (2)
// pdbx: 0x23F2B, 28 bytes
class Asura_Message_ApplyForce_Linear : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 1,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    /* 0x0000 */ Asura_Vector_3 m_xOffsetFromCentreOfMass;
    /* 0x000C */ unsigned int m_uSourcePosObjectGuid;
    /* 0x0010 */ unsigned int m_uExtraInfoBPHash;
    /* 0x0014 */ float m_fHorizontalAngle;
    /* 0x0018 */ float m_fVerticalAngle;
    static Asura_Message_ApplyForce_Linear *s_pxApplyLinearForceMessage;
    static Asura_String s_xObjectNameString;
};
