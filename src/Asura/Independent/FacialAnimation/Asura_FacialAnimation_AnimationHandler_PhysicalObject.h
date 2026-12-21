#pragma once

#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"

// guess: Asura_FacialAnimation_AnimationHandler_PhysicalObject: out-of-line functions in Asura_FacialAnimation_AnimationHandler_PhysicalObject.cpp (3)
// vtable: 0x019BB5B8
// pdbx: 0x115A4, 112 bytes
class Asura_FacialAnimation_AnimationHandler_PhysicalObject : public Asura_FacialAnimation_AnimationHandler {
public:
    Asura_FacialAnimation_AnimationHandler_PhysicalObject(const unsigned int uOwnerGuid, const unsigned int uFaceHash, const char *szAnimationGroupName, const unsigned int uAnimationGroupPriority, const unsigned int uParentAnimationGroupHash);
private:
    Asura_FacialAnimation_AnimationHandler_PhysicalObject();
    Asura_FacialAnimation_AnimationHandler_PhysicalObject(const Asura_FacialAnimation_AnimationHandler_PhysicalObject &);
public:
    virtual ~Asura_FacialAnimation_AnimationHandler_PhysicalObject();
    virtual void Update(const float fTimeStep);
    typedef Asura_FacialAnimation_AnimationHandler PARENT;
private:
    /* 0x006C */ unsigned int m_uOwnerGuid;
    Asura_FacialAnimation_AnimationHandler_PhysicalObject &operator=(const Asura_FacialAnimation_AnimationHandler_PhysicalObject &);
};
