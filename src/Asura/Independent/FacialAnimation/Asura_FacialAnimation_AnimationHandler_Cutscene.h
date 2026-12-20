#pragma once

#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"

class Asura_Cutscene_Actor_Hierarchy;

// guess: Asura_FacialAnimation_AnimationHandler_Cutscene: out-of-line functions in Asura_FacialAnimation_AnimationHandler_Cutscene.cpp (4)
// pdbx: 0x18754, 124 bytes, vtable 0x019BB4F0
class Asura_FacialAnimation_AnimationHandler_Cutscene : public Asura_FacialAnimation_AnimationHandler {
public:
    Asura_FacialAnimation_AnimationHandler_Cutscene(Asura_Cutscene_Actor_Hierarchy *pxActor, const unsigned int uFaceHash);
private:
    Asura_FacialAnimation_AnimationHandler_Cutscene();
    Asura_FacialAnimation_AnimationHandler_Cutscene(const Asura_FacialAnimation_AnimationHandler_Cutscene &);
public:
    virtual ~Asura_FacialAnimation_AnimationHandler_Cutscene();
    void Cutscene_PlayFacialAnimation(unsigned int uAnimHash, float fStartTime, bool bLooped);
    virtual void Update(const float fTimeStep);
    typedef Asura_FacialAnimation_AnimationHandler PARENT;
private:
    /* 0x006C */ Asura_Cutscene_Actor_Hierarchy *m_pxActor;
    /* 0x0070 */ float m_fLastCutsceneTime;
    /* 0x0074 */ float m_fAnimStartTime;
    /* 0x0078 */ unsigned int m_uAnimHash;
    Asura_FacialAnimation_AnimationHandler_Cutscene &operator=(const Asura_FacialAnimation_AnimationHandler_Cutscene &);
};
