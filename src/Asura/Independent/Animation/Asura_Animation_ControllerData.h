#pragma once

#include "Collections/Asura_Collection_HashTable.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Hierarchy_Tween.h"
class Asura_Animation;
class Asura_AnimationBlend;
class Asura_AnimationController_Animation;
class Asura_AnimationController_RuntimeGeneratedAnimation;
class Asura_AnimationFromPose_RootPosAndOriFunctor;
class Asura_Hierarchy_Tween;
class Asura_Quat;
class Asura_Vector_3;

// pdbx: 0x2462D, 68 bytes
class Asura_Animation_ControllerData {
public:
    enum Asura_AnimationLODLevel {
        ASURA_ANIMATION_USE_NORMAL_LOD = 0,
        ASURA_ANIMATION_USE_NO_LOD = 1,
        ASURA_ANIMATION_USE_LOWEST_LOD = 2,
    };
    typedef Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> > ControllerAnimationContainer;
    typedef Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Group *,Asura_Default_Hash<unsigned int> > ControllerGroupContainer;
    Asura_Animation_ControllerData();
    ~Asura_Animation_ControllerData();
    void UpdateTimers(const Asura_Animation *pxAnim, float fTime, bool bIgnoreTimerFrameStamp);
    void UpdateBones(const Asura_Animation *pxAnim, Asura_Animation_ControllerData::Asura_AnimationLODLevel eLOD);
    void UpdateZerothBone(const Asura_Animation *pxAnim);
    void UpdateVelocities(const Asura_Animation *pxAnim);
    void UpdateAnimFlags(const Asura_Animation *pxAnim);
    // match: 0x00EA3900
    unsigned int GetTimerUpdateStamp() const { return m_uTimerUpdateStamp; }
    unsigned int GetBonesUpdateStamp() const;
    unsigned int GetBoneZeroUpdateStamp() const;
    unsigned int GetVelocityUpdateStamp() const;
    unsigned int GetAnimFlagUpdateStamp() const;
    // match: 0x00B73D90
    Asura_AnimationController_Group &GetRootControllerGroup() { return *m_pxRootControllerGroup; }
    // match: 0x00B75B30
    const Asura_AnimationController_Group &GetRootControllerGroup() const { return *m_pxRootControllerGroup; }





























    // match: 0x00BA31E0
    Asura_AnimationController_Group *GetControllerGroupFromHash(const unsigned int uHash)
    {
        Asura_AnimationController_Group **ppxGroup = m_xControllerGroupContainer.Find(uHash);
        return (ppxGroup != NULL) ? *ppxGroup : NULL;
    }
    const Asura_AnimationController_Group *GetControllerGroupFromHash(const unsigned int) const;





    // match: 0x00B83940
    Asura_AnimationController_Animation *GetControllerAnimationFromHash(const unsigned int uHash) {
        Asura_AnimationController_Animation **ppxAnim = m_xControllerAnimationContainer.Find(uHash);
        return ppxAnim ? *ppxAnim : NULL;
    }
    const Asura_AnimationController_Animation *GetControllerAnimationFromHash(const unsigned int) const;
    // match: 0x00B768B0
    Asura_Hierarchy_Tween *GetTweenStore() { return &GetRootControllerGroup().GetTweenStore(); }
    const Asura_Hierarchy_Tween *GetTweenStore() const;
    // match: 0x00B75AD0
    bool GetVelocity(Asura_Vector_3 *pxOutput) const { return GetRootControllerGroup().GetVelocity(*pxOutput); }
    // match: 0x00E2A4C0
    bool GetAngularVelocity(Asura_Vector_3 *pxOutputAxis, float *pfOutputAngle) const { return GetRootControllerGroup().GetAngularVelocity(*pxOutputAxis, *pfOutputAngle); }
    // match: 0x00B968B0
    bool GetMovementOffset(Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat) const { return GetRootControllerGroup().GetMovementOffset(pxOutputPos, pxOutputQuat); }




    // match: 0x00BCEE70
    int GetAnimFlagsForLastFrame() const { return m_iLastAnimFlagQueryData; }
    Asura_AnimationController_Group *CreateControllerGroup(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup, Asura_Animation *pxParentAnim);
    Asura_AnimationController_Animation *CreateControllerAnimation(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, const unsigned int uAnimationHash, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup, Asura_Animation *pxParentAnim);
    Asura_AnimationController_Animation *CreateControllerAnimation(const unsigned int uInitialFlags, const unsigned int uPriority, const unsigned int uAnimationHash, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup, Asura_Animation *pxParentAnim);
    Asura_AnimationController_RuntimeGeneratedAnimation *CreateControllerAnimationFromCurrentPose(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, Asura_AnimationBlend *pxBlend, Asura_Animation &xParentAnim, Asura_Vector_3 *pxCompassPositionOut, Asura_Quat *pxCompassOrientationOut, const Asura_AnimationFromPose_RootPosAndOriFunctor *pxPosAndOriFunctor, Asura_AnimationController_Group *pxParentGroup);
    bool DestroyController(const unsigned int uControllerHash);
    bool SetControllerAnimationID(const unsigned int uOldID, const unsigned int uNewID);
    void TraverseControllerAnimations(bool (__cdecl *pfnTraverse)(unsigned int, Asura_AnimationController_Animation *, void *), void *pUserData);
    void TraverseControllerGroups(bool (__cdecl *pfnTraverse)(unsigned int, Asura_AnimationController_Group *, void *), void *pUserData);
protected:
    friend class Asura_AnimationController_Group; friend class Asura_AnimationController_Animation; friend class Asura_Physics_Ragdoll; friend class Asura_Animation;
    bool UpdateBoneData(const Asura_Animation *pxAnim, const unsigned int uFirstBone, const unsigned int uLastBone, Asura_Animation_ControllerData::Asura_AnimationLODLevel eLOD);
    static bool GetFlagsForLastFrame_Traverse(unsigned int uHash, const Asura_AnimationController_Animation *pxAnimation, void *pvCulmulativeFlags);
    /* 0x0000 */ Asura_AnimationController_Group *m_pxRootControllerGroup;
    /* 0x0004 */ Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Group *,Asura_Default_Hash<unsigned int> > m_xControllerGroupContainer;
    /* 0x0018 */ Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> > m_xControllerAnimationContainer;
    /* 0x002C */ int m_iLastAnimFlagQueryData;
    /* 0x0030 */ unsigned int m_uTimerUpdateStamp;
    /* 0x0034 */ unsigned int m_uBoneZeroUpdateStamp;
    /* 0x0038 */ unsigned int m_uBonesUpdateStamp;
    /* 0x003C */ unsigned int m_uVelocityUpdateStamp;
    /* 0x0040 */ unsigned int m_uAnimFlagUpdateStamp;
};
// match: 0x00B81A80
inline unsigned int Asura_Animation_ControllerData::GetBonesUpdateStamp() const { return m_uBonesUpdateStamp; }
// match: 0x00B81ED0
inline unsigned int Asura_Animation_ControllerData::GetBoneZeroUpdateStamp() const { return m_uBoneZeroUpdateStamp; }
