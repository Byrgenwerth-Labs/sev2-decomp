#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_Animation.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
class Asura_AVector3;
class Asura_Animation;
class Asura_AnimationController_Animation;
class Asura_Hierarchy_Anim;
class Asura_Quat;
class Sniper2_ClientEntity_Actor;

#define SNIPER2_MOVEDATA_MAX_BLEND_REGIONS 4 // guess: name from the assert strings; value from the PDB's bound of m_auNumAnims
#define SNIPER2_MOVEDATA_MAX_ANIMS_PER_REGION 10 // guess: name from the assert strings; value from the PDB's bounds of m_aauAnimHash






































// vtable: 0x019E2528
class Sniper2_MoveData_Animation : public Asura_MoveData_Animation {
public:
    Sniper2_MoveData_Animation(Sniper2_ClientEntity_Actor &xOwner, const unsigned int uAnimHash, const unsigned int uFlags, const unsigned int uPriority, const unsigned int uControllerGroupHash);
    virtual void Reset();
    virtual bool Start(const bool bLoopAtEnd, Asura_Animation &xAnimation);
    virtual bool Update(const float fTimeStep);
    virtual void StopLoopedAnims();
    float GetParametricStartTime();
    // match: 0x0159D350
    float GetParametricEndTime() { return m_fParametricEndTime; }
    // match: 0x0159D670
    bool AlwaysReCalculateFinalMovementOffset() const { return m_bAlwaysReCalculateFinalMovementOffset; }
    void SetPlayInMovementGroup(bool bSet) { m_bPlayInMovementGroup = bSet; } // match: 0x015A0420
    // match: 0x0159F160
    bool GetPlayInMovementGroup() const { return m_bPlayInMovementGroup; }
    void SetHoldStateOverride(Sniper2_MovementSpeed eSpeed, Sniper2_AimingState eAimingState, Sniper2_MovementState eMovementState, unsigned int uRegion, unsigned int uAnimIndex);
    void ClearHoldStateOverride();
    const Sniper2_Actor_AnimStateData *GetCurrentAnimStateOverride() const;
    virtual void UpdateTweenData();

protected:
    /* 0x003C */ Sniper2_ClientEntity_Actor &m_xOwnerActor;







    struct HoldStateOverrideData {
        // match: 0x01597150
        HoldStateOverrideData() : m_bUseOverride(false) {}
        /* 0x0000 */ Sniper2_MovementSpeed m_eMovementSpeed;
        /* 0x0004 */ Sniper2_AimingState m_eAimingState;
        /* 0x0008 */ Sniper2_MovementState m_eMovementState;
        /* 0x000C */ unsigned int m_uRegion;
        /* 0x0010 */ unsigned int m_uAnimIndex;
        /* 0x0014 */ bool m_bUseOverride;
    };
    /* 0x0040 */ Sniper2_MoveData_Animation::HoldStateOverrideData m_xHoldStateOverrideData;
    /* 0x0058 */ bool m_bAlwaysReCalculateFinalMovementOffset;
    /* 0x0059 */ bool m_bPlayInMovementGroup;
    /* 0x005C */ unsigned int m_uRelaxedAnimController;
    /* 0x0060 */ float m_fRelaxedFlagStartParametric;
    /* 0x0064 */ float m_fRelaxedFlagEndParametric;
public:
    typedef Asura_MoveData_Animation PARENT;
};

























// vtable: 0x019E26A8
class Sniper2_MoveData_BlendedAnimation : public Sniper2_MoveData_Animation {
public:
    Sniper2_MoveData_BlendedAnimation(Sniper2_ClientEntity_Actor &xOwner, const Asura_Blueprint &xAnimBlendTemplateBlueprint, const unsigned int uFlags, const unsigned int uPriority, const unsigned int uControllerGroupHash);
    void SetBlendAngle(float);
    virtual void Reset();
    virtual bool Start(const bool bLoopAtEnd, Asura_Animation &xAnimation);
    virtual bool Update(const float fTimeStep);
    virtual void StopLoopedAnims();
    virtual bool CalculateMovementOffset(const float fParametricTimer, Asura_AVector3 *pxPosition, Asura_Quat *pxOrientation) const;
    virtual bool CalculateVelocity(const float fParametricTimer, Asura_AVector3 &xVelocity) const;
    virtual bool CalculateAngularVelocity(const float fParametricTimer, Asura_AVector3 &xAxis, float &fAngle) const;
    // match: 0x01598960
    virtual unsigned int GetAnimationControllerHash() const { return m_auMoveAnimAACAHash[0]; }

    virtual const Asura_AnimationController_Animation *GetAnimationController() const;
    virtual Asura_AnimationController_Animation *GetAnimationController();
    virtual const Asura_Hierarchy_Anim *GetHierarchyAnim() const;
    // match: 0x015989A0
    virtual void SetAnimHash(const unsigned int uHash) { ASURA_ASSERT(false, "Not valid to call on this type of movedata, use Sniper2_Move::SetAnimBlendTemplateBlueprint to create the MoveData_Animation instead"); }
    // match: 0x01598A50
    virtual bool HasValidAnimation() const { return m_uNumBlendRegions > 0u && m_auNumAnims[0] > 0u && m_aauAnimHash[0][0] != ASURA_HASH_ID_UNSET; }
    typedef Sniper2_MoveData_Animation PARENT;
private:
    void InitialiseFromBlueprint(const Asura_Blueprint &xAnimBlendTemplateBlueprint);
    void UpdateBlends();
    void TweenToNewDirectionalAnimGroup(const unsigned int uAnimACW, const unsigned int uAnimCW, const float fTweenTime);
    /* 0x0068 */ unsigned int m_uNumBlendRegions;
    /* 0x006C */ unsigned int m_auNumAnims[SNIPER2_MOVEDATA_MAX_BLEND_REGIONS];
    /* 0x007C */ float m_afTweenAngleACW[SNIPER2_MOVEDATA_MAX_BLEND_REGIONS];
    /* 0x008C */ float m_afTweenAngleCW[SNIPER2_MOVEDATA_MAX_BLEND_REGIONS];
    /* 0x009C */ unsigned int m_aauTweenOnAnimFlags[SNIPER2_MOVEDATA_MAX_BLEND_REGIONS][SNIPER2_MOVEDATA_MAX_ANIMS_PER_REGION];
    /* 0x013C */ unsigned int m_aauAnimHash[SNIPER2_MOVEDATA_MAX_BLEND_REGIONS][SNIPER2_MOVEDATA_MAX_ANIMS_PER_REGION];
    /* 0x01DC */ float m_aafAngle[SNIPER2_MOVEDATA_MAX_BLEND_REGIONS][SNIPER2_MOVEDATA_MAX_ANIMS_PER_REGION];
    /* 0x027C */ float m_fBlendAngle;
    /* 0x0280 */ float m_fCurrentBlendDir;
    /* 0x0284 */ unsigned int m_uCurrentAnimBlendRegion;
    /* 0x0288 */ unsigned int m_uCurrentACWAnimIndex;
    /* 0x028C */ unsigned int m_uLastAnimBlendRegion;
    /* 0x0290 */ bool m_bLoopAtEnd;
    /* 0x0294 */ unsigned int m_auMoveAnimAACAHash[2];
};







// vtable: 0x019E29D8
class Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Region : public Asura_Blueprint_ParameterEnumerator {
public:
    // match: 0x0159A6A0
    Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Region(const Asura_Blueprint &xBP, float *pfTweenAngleACW, float *pfTweenAngleCW) : m_xBP(xBP), m_pfTweenAngleACW(pfTweenAngleACW), m_pfTweenAngleCW(pfTweenAngleCW) {}
    // match: 0x0159A730
    virtual ~Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Region() {}
    // match: 0x0159A790
    virtual void BeginEnumeration() {}
    // match: 0x0159A7D0
    virtual void EndEnumeration(const bool bSuccess) {}
    // match: 0x0159A810
    virtual const char *GetParameterFormat() const { return "%s%0*d.Anim.01"; }
    virtual bool Enumerate(const unsigned int uIndex, const char *const szName, const Asura_Value &xValue);
    typedef Asura_Blueprint_ParameterEnumerator PARENT;
private:
    /* 0x0004 */ const Asura_Blueprint &m_xBP;
    /* 0x0008 */ float *m_pfTweenAngleACW;
    /* 0x000C */ float *m_pfTweenAngleCW;
};
// vtable: 0x019E2A04
class Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Anim : public Asura_Blueprint_ParameterEnumerator {
public:
    // match: 0x0159A8C0
    Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Anim(const Asura_Blueprint &xBP, unsigned int uRegionIndex, unsigned int *puTweenOnAnimFlags, unsigned int *puAnimHash, float *pfAngle) : m_xBP(xBP), m_uRegionIndex(uRegionIndex), m_puTweenOnAnimFlags(puTweenOnAnimFlags), m_puAnimHash(puAnimHash), m_pfAngle(pfAngle) {}
    // match: 0x0159A960
    virtual ~Sniper2_Blueprint_ParameterEnumerator_MoveData_BlendedAnimation_Anim() {}
    // match: 0x0159A9C0
    virtual void BeginEnumeration() {}
    // match: 0x0159AA00
    virtual void EndEnumeration(const bool bSuccess) {}
    virtual bool Enumerate(const unsigned int uIndex, const char *const szName, const Asura_Value &xValue);
    virtual const char *GetParameterFormat() const;
    typedef Asura_Blueprint_ParameterEnumerator PARENT;
private:
    /* 0x0004 */ const Asura_Blueprint &m_xBP;
    /* 0x0008 */ unsigned int m_uRegionIndex;
    /* 0x000C */ unsigned int *m_puTweenOnAnimFlags;
    /* 0x0010 */ unsigned int *m_puAnimHash;
    /* 0x0014 */ float *m_pfAngle;
    /* 0x0018 */ mutable char m_szParameterFormat[20];
};
