#pragma once

#include "Animation/IK/Asura_Animation_IK_Chain.h"

class Asura_Hierarchy_Bone_RestFrame;

// pdbx: 0x22A53, 304 bytes, vtable 0x01922FBC
class Asura_Animation_IK_Chain_Tail : public Asura_Animation_IK_Chain {
public:
    Asura_Animation_IK_Chain_Tail(const int *piBoneIDs, const int *piTwistBoneIDs);
    virtual ~Asura_Animation_IK_Chain_Tail();
    // match: 0x00BDF580
    // Asura_Animation_IK_Chain_Tail::SetAnimAttraction
    void SetAnimAttraction(const float fAnimAttraction) { m_fAnimAttraction = fAnimAttraction; }
    // match: 0x00BDF5D0
    // Asura_Animation_IK_Chain_Tail::SetDrag
    void SetDrag(const float fDrag) { m_fDrag = fDrag; }
    // match: 0x00BDF620
    // Asura_Animation_IK_Chain_Tail::SetGravity
    void SetGravity(const float fGravity) { m_fGravity = fGravity; }
    // match: 0x00BDF670
    // Asura_Animation_IK_Chain_Tail::SetSpringBack
    void SetSpringBack(const float fSpringBack) { m_fSpringBack = fSpringBack; }
    // match: 0x00BDF6C0
    // Asura_Animation_IK_Chain_Tail::SetSpringShare
    void SetSpringShare(const float fSpringShare) { m_fSpringShare = fSpringShare; }
    // match: 0x00BD7980
    // Asura_Animation_IK_Chain_Tail::SetAxesFromRestPose
    virtual void SetAxesFromRestPose(Asura_Hierarchy_Bone_RestFrame *pxRestPose) {}
protected:
    virtual bool CalculateTarget();
    virtual bool SolveLoopFunction();
    virtual bool SolveEndFunction();
    // match: 0x00BD79C0
    // Asura_Animation_IK_Chain_Tail::SolveChain
    virtual bool SolveChain() { return false; }
public:
    typedef Asura_Animation_IK_Chain PARENT;
private:
    /* 0x0110 */ float m_fAnimAttraction;
    /* 0x0114 */ float m_fDrag;
    /* 0x0118 */ float m_fGravity;
    /* 0x011C */ float m_fSpringBack;
    /* 0x0120 */ float m_fSpringShare;
};
