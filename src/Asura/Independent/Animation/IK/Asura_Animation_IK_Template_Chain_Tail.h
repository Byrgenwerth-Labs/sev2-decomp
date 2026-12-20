#pragma once

#include "Animation/IK/Asura_Animation_IK_Template_Chain.h"

class Asura_Animation;
class Asura_Animation_IK_Chain;
class Asura_Chunk_Stream;

// pdbx: 0x22A42, 80 bytes, vtable 0x01923858
class Asura_Animation_IK_Template_Chain_Tail : public Asura_Animation_IK_Template_Chain {
public:
    typedef Asura_Animation_IK_Template_Chain PARENT;
    Asura_Animation_IK_Template_Chain_Tail();
    virtual Asura_Animation_IK_Chain *CreateChainFromTemplate(Asura_Animation *pxAnim) const;
    // match: 0x00BDF240
    // Asura_Animation_IK_Template_Chain_Tail::GetType
    virtual Asura_IKChain_Type GetType() const { return ASURA_IKCHAIN_TAIL; }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
private:
    /* 0x0034 */ float m_fAnimAttraction;
    /* 0x0038 */ float m_fDrag;
    /* 0x003C */ float m_fGravity;
    /* 0x0040 */ float m_fSpringBack;
    /* 0x0044 */ float m_fSpringShare;
    /* 0x0048 */ float m_fBoneRadius;
    /* 0x004C */ bool m_bDoCollisions;
};
