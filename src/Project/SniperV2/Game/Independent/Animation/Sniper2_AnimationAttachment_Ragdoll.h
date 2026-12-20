#pragma once

#include "Animation/Asura_AnimationAttachment.h"

// 0x15FAC: 124 bytes, unique name VSniper2_AnimationAttachment_Ragdoll@@, property 0x0226
class Sniper2_AnimationAttachment_Ragdoll : public Asura_AnimationAttachment {
public:
    Sniper2_AnimationAttachment_Ragdoll(int, const unsigned int);
    virtual ~Sniper2_AnimationAttachment_Ragdoll();
    int GetRagdollWrapperHandle();
    virtual void Update(float, bool);
    virtual bool NeedsDeleting() const;
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
private:
    virtual Asura_AnimationAttachment *Clone(Asura_Animation *);
    /* 0x0064 */ int m_iRagdollWrapperHandle;
    /* 0x0068 */ unsigned int m_uBoneID;
    /* 0x006C */ Asura_Vector_3 m_xOldPos;
    /* 0x0078 */ bool m_bNeedsDeleting;
};
