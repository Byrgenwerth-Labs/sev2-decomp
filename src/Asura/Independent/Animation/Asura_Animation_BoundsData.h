#pragma once
#include "Animation/Asura_Animation_MarkerPointData.h"
#include "Animation/Asura_Animation_ModelSpaceTransforms.h"
#include "Collections/Asura_Collection_BitSet.h"
#include "Animation/Asura_TextureAnimation.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
class Asura_Animation;
class Asura_Bounding_Box;
class Asura_Vector_3;
// pdbx: 0x616A, 60 bytes
class Asura_Animation_BoundsData {
public:
    Asura_Animation_BoundsData();
    void UpdateCoarseBoundingSphere(const Asura_Animation *pxAnim);
    void UpdateTightBoundingSphere(const Asura_Animation *pxAnim);
    void UpdateBoundingBox(const Asura_Animation *pxAnim);
    // match: 0x00B72770
    const Asura_Vector_3 &GetBoundingSphereCentre() const { return m_xBSCentre; }
    // match: 0x00B727B0
    float GetTightBoundingSphereRadius() const { return m_fTightBSRadius; }
    // match: 0x00B727F0
    float GetCoarseBoundingSphereRadius() const { return m_fCoarseBSRadius; }
    // match: 0x00B72830
    const Asura_Bounding_Box &GetBoundingBox() const { return m_xObjectSpaceBB; }
protected: friend class Asura_Physics_Ragdoll; friend class Asura_Animation;
    /* 0x0000 */ Asura_Vector_3 m_xBSCentre;
    /* 0x000C */ float m_fTightBSRadius;
    /* 0x0010 */ float m_fCoarseBSRadius;
    /* 0x0014 */ Asura_Bounding_Box m_xObjectSpaceBB;
    /* 0x002C */ unsigned int m_uBoundingBoxUpdateStamp;
    /* 0x0030 */ unsigned int m_uCoarseBoundingSphereBBUpdateStamp;
    /* 0x0034 */ unsigned int m_uCoarseBoundingSpherePosnUpdateStamp;
    /* 0x0038 */ unsigned int m_uTightBoundingSphereUpdateStamp;
};
// guess: Asura_Animation_Flag_Interval: read by 2 modules; narrowest common header (363 readers)
// pdbx: 0x669C, 16 bytes
class Asura_Animation_Flag_Interval {
public:
    /* 0x0000 */ int Flag;
    /* 0x0004 */ float StartTime;
    /* 0x0008 */ float EndTime;
    /* 0x000C */ unsigned int m_uFlags;
};
