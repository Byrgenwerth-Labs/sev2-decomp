#pragma once

#include "Animation/IK/Asura_Animation_IK_Template_Chain.h"

class Asura_Animation;
class Asura_Animation_IK_Chain;
class Asura_Chunk_Stream;
class Asura_Vector_3;

// vtable: 0x019236A0
// pdbx: 0x22A7B, 68 bytes, vtable 0x019236A0
class Asura_Animation_IK_Template_Chain_LOS : public Asura_Animation_IK_Template_Chain {
public:
    typedef Asura_Animation_IK_Template_Chain PARENT;
    Asura_Animation_IK_Template_Chain_LOS();
    virtual Asura_Animation_IK_Chain *CreateChainFromTemplate(Asura_Animation *pxAnim) const;
    // match: 0x00BDE4F0
    virtual Asura_IKChain_Type GetType() const { return ASURA_IKCHAIN_LOS; }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    Asura_Vector_3 &GetLocalLOSDirectionRef();
    int &GetLockTargetFlagRef();
private:
    /* 0x0034 */ Asura_Vector_3 m_xLocalLOSDirection;
    /* 0x0040 */ int m_iLockTargetFlag;
};
