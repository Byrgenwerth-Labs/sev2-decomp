#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;
const unsigned int uASURA_PLAYPFXONENTITY_FLAG_ATTACH = 1u; // guess: the PDB's constant, placed with the message whose flags it sets

class Asura_Message_PlayPFXOnEntity : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);



private:
    /* 0x0000 */ unsigned int m_uPFXEffectHash;
    /* 0x0004 */ unsigned int m_uMarkerHash;
    /* 0x0008 */ unsigned int m_uPlayPFXFlags;
    /* 0x000C */ char m_xMarkerString[16];
public:
















































    // match: 0x00E13540
    unsigned int GetPFXHash() const { return m_uPFXEffectHash; }
    // match: 0x00E13580
    unsigned int GetMarkerHash() const { return m_uMarkerHash; }
    // match: 0x00E135C0
    unsigned int GetPlayPFXFlags() const { return m_uPlayPFXFlags; }
};

// guess: Asura_MsgData_Attach_BoneRelative_PFX: read by 1 modules; narrowest common header (3 readers)
// pdbx: 0x1F8C7, 32 bytes
class Asura_MsgData_Attach_BoneRelative_PFX {
public:
    /* 0x0000 */ unsigned int m_uPFXTemplate;
    /* 0x0004 */ unsigned int m_uBoneIndex;
    /* 0x0008 */ Asura_Vector_3 m_xPosition;
    /* 0x0014 */ Asura_Vector_3 m_xDirection;
};
