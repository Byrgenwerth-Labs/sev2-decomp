#pragma once

#include "Animation/Asura_Animation_BoundsData.h"
#include "Animation/Asura_Animation_ControllerData.h"
#include "Animation/Asura_Animation_MarkerPointData.h"
#include "Animation/Asura_Animation_ModelSpaceTransforms.h"
#include "Animation/Asura_TextureAnimation.h"
#include "Collections/Asura_Collection_BitSet.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_Callback.h"
#include "Rendering/Asura_Colour.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_AnimationController_Animation.h"
#ifdef PlaySound
#undef PlaySound
#endif
class Asura_AnimationAttachment;
class Asura_AnimationBlend;
class Asura_AnimationController_Animation;
class Asura_AnimationController_Group;
class Asura_AnimationController_RuntimeGeneratedAnimation;
class Asura_AnimationFromPose_RootPosAndOriFunctor;
class Asura_Animation_BoneDataModifier;
class Asura_Animation_IK_Solver;
class Asura_Animation_SoundInstance;
class Asura_Bounding_Box;
class Asura_Hierarchy_Anim;
class Asura_Hierarchy_Skin;
class Asura_Hierarchy_Sound;
class Asura_Hierarchy_Tween;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Lighting_Solution;
class Asura_Matrix_3x3;
class Asura_Quat;
class Asura_Vector_3;

#define ASURA_ANIMATION_SKIN_COUNT 3

// pdbx: 0x669A, 72 bytes
class Asura_Cached_KeyFrame {
public:




































    // match: 0x00BA8530
    Asura_Cached_KeyFrame() : m_fTime1(-1.0f), m_fTime2(-1.0f), m_fTime3(-1.0f), m_iIndex1(-1) {}
    /* 0x0000 */ Asura_Quat m_xQuat1;
    /* 0x0010 */ Asura_Quat m_xQuat2;
    /* 0x0020 */ Asura_Vector_3 m_xPos1;
    /* 0x002C */ Asura_Vector_3 m_xPos2;
    /* 0x0038 */ float m_fTime1;
    /* 0x003C */ float m_fTime2;
    /* 0x0040 */ float m_fTime3;
    /* 0x0044 */ int m_iIndex1;
};
// vtable: 0x0191D0B8
class Asura_Animation {
public:
    enum {
        uINITIAL_FRAMESTAMP = -1,
    };
    Asura_Animation(unsigned int uHashSkin);
protected:
    Asura_Animation(const Asura_Animation *pxAnim);
private:
    Asura_Animation(const Asura_Animation &);
public:
    virtual ~Asura_Animation(); // vtable +0x00
    virtual void Copy(const Asura_Animation *pxSrcAnim, bool bCopySkin, bool bCopyOneShotAnims, bool bCopyAttachments); // vtable +0x04
    void CopyAttachments(const Asura_Animation *pxSrcAnim);
    void SetPositionAndOrientation(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void Update(float fTime, bool bPlaySounds);
    void Render(unsigned int uRenderFlags, unsigned int uCamVisFlags);
    bool LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput);
    void SetIgnoreBoneForLOS(const unsigned int, bool);



















































    // match: 0x01533FF0
    bool GetIgnoreBoneForLOS(const unsigned int uBone) { return m_xIgnoreBoneForLOSFlags[uBone]; }
    float GetCachedTightBoundingSphereRadius() const;




    // match: 0x00B7C3F0
    float GetCachedCoarseBoundingSphereRadius() const { return m_xBoundsData.GetCoarseBoundingSphereRadius(); }
    // match: 0x00B7C450
    const Asura_Vector_3 &GetCachedBoundingSphereCentre() const { return m_xBoundsData.GetBoundingSphereCentre(); }
    const Asura_Bounding_Box &GetCachedObjectSpaceAABB() const;
    void GetCachedCoarseBoundingBox(Asura_Bounding_Box &xAABB) const;
    void GetCachedVelocity(Asura_Vector_3 *) const;
    void GetCachedAngularVelocity(Asura_Vector_3 *, float *) const;
    void GetCachedMovementOffset(Asura_Vector_3 *, Asura_Quat *) const;
    int GetCachedFlagsForAllAnimsLastFrame() const;

    // match: 0x01534060
    const Asura_Animation_BoundsData &GetCachedBoundsData() const { return m_xBoundsData; }
    // match: 0x00B87A60
    const Asura_Animation_ControllerData &GetCachedControllerData() const { return m_xControllerData; }
    // match: 0x015340A0
    const Asura_Animation_ModelSpaceTransforms &GetCachedModelSpaceTransforms() const { return m_xModelSpaceTransforms; }
    // match: 0x00B974E0
    float GetTightBoundingSphereRadius() const { m_xBoundsData.UpdateTightBoundingSphere(this); return m_xBoundsData.GetTightBoundingSphereRadius(); }
    // match: 0x00B97670
    float GetCoarseBoundingSphereRadius() const { m_xBoundsData.UpdateCoarseBoundingSphere(this); return m_xBoundsData.GetCoarseBoundingSphereRadius(); }
    // match: 0x00B97550
    const Asura_Vector_3 &GetBoundingSphereCentre() const { m_xBoundsData.UpdateCoarseBoundingSphere(this); return m_xBoundsData.GetBoundingSphereCentre(); }
    // match: 0x0154A320
    const Asura_Bounding_Box &GetObjectSpaceAABB() const { m_xBoundsData.UpdateBoundingBox(this); return m_xBoundsData.GetBoundingBox(); }
    void GetCoarseBoundingBox(Asura_Bounding_Box &xAABB);
    const Asura_Animation_ModelSpaceTransforms &GetModelSpaceTransforms() const;
    // match: 0x00B75A50
    bool GetVelocity(Asura_Vector_3 *pxOutput) const { m_xControllerData.UpdateVelocities(this); return m_xControllerData.GetVelocity(pxOutput); }
    // match: 0x00E2A440
    bool GetAngularVelocity(Asura_Vector_3 *pxOutputAxis, float *pfOutputAngle) const { m_xControllerData.UpdateVelocities(this); return m_xControllerData.GetAngularVelocity(pxOutputAxis, pfOutputAngle); }
    // match: 0x00B96830
    bool GetMovementOffset(Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat) const { m_xControllerData.UpdateVelocities(this); return m_xControllerData.GetMovementOffset(pxOutputPos, pxOutputQuat); }
    // match: 0x00BCEE00
    int GetFlagsForAllAnimsLastFrame() const { m_xControllerData.UpdateAnimFlags(this); return m_xControllerData.GetAnimFlagsForLastFrame(); }
    // match: 0x00B72F20
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x00B72F60
    const Asura_Matrix_3x3 &GetOrientation() const { return m_xOrientation; }
    // match: 0x00B75B70
    const Asura_Quat &GetOrientQuat() const { return m_xOrientQuat; }
    // match: 0x00B808E0
    unsigned int GetPositionUpdateStamp() const { return m_uPositionUpdateStamp; }
    // match: 0x00E153F0
    unsigned int GetLastRenderedFrameStamp() const { return m_uLastRenderedFrameStamp; }
    // match: 0x00B72870
    const Asura_Hierarchy_Skin *GetSkin(unsigned int uSkin = 0) const { return m_apxSkins[uSkin]; }
    // match: 0x00B75BB0
    unsigned int GetSkinHashID(unsigned int uSkin) const { return m_apxSkins[uSkin] ? m_apxSkins[uSkin]->GetHashID() : 0; }
    // match: 0x01534160
    unsigned int GetSkinCount() const { return m_uSkinCount; }
    // match: 0x015340E0
    unsigned int GetRenderSkinCount() const { return GetSkinCount() > 1 ? 3 : GetSkinCount(); }
    // match: 0x01535110
    const Asura_Animation *GetParent() const { return m_pxParent; }
    Asura_Animation *GetParent() { return m_pxParent; } // match: 0x00ED2430
    // match: 0x00B728C0
    unsigned int GetParentEntityGUID() const { return m_uParentEntityGuid; }
    unsigned int GetRootParentEntityGUID() const;
    // match: 0x00B73D30
    const Asura_AnimationController_Group &GetRootControllerGroup() const { return m_xControllerData.GetRootControllerGroup(); }
    // match: 0x014DEC90
    const Asura_AnimationController_Group *GetControllerGroupFromHash(const unsigned int uHash) const { return const_cast<Asura_Animation_ControllerData &>(m_xControllerData).GetControllerGroupFromHash(uHash); }
    const Asura_AnimationController_Animation *GetControllerAnimationFromHash(const unsigned int uHash) const { return m_xControllerData.GetControllerAnimationFromHash(uHash); } // match: 0x00F2E020
    // match: 0x00B76850
    const Asura_Hierarchy_Tween *GetTweenStore() const { return m_xControllerData.GetTweenStore(); }
    // match: 0x00BA3120
    Asura_AnimationController_Group &GetRootControllerGroup() { return m_xControllerData.GetRootControllerGroup(); }
    // match: 0x00BA3180
    Asura_AnimationController_Group *GetControllerGroupFromHash(const unsigned int uHash) { return m_xControllerData.GetControllerGroupFromHash(uHash); }

    // match: 0x014F9A20
    Asura_Animation_ControllerData &GetControllerData() { return m_xControllerData; }
    // match: 0x00BAF030
    Asura_AnimationController_Animation *GetControllerAnimationFromHash(const unsigned int uHash) { return m_xControllerData.GetControllerAnimationFromHash(uHash); }
    // match: 0x00B78190
    Asura_Hierarchy_Tween *GetTweenStore() { return m_xControllerData.GetTweenStore(); }
    void SetSkin(unsigned int uHashSkin, unsigned int uSkinIndex);







    // match: 0x0116D330
    void SetParent(Asura_Animation *pxParentAnimation) { m_pxParent = pxParentAnimation; }
    // match: 0x00E14EB0
    void SetParentEntity(unsigned int uGUID) { m_uParentEntityGuid = uGUID; }

    // match: 0x00EA0790
    bool GetRespectMaterialOverrides() const { return m_bRespectMaterialOverrides; }
    void SetRespectMaterialOverrides(bool bRespectMaterialOverrides, bool bPropagateToAttachments);
    // match: 0x014E6330
    static void SetProjectAltSoundCallback(const Asura_Callback_Base_1Arg<bool,unsigned int const > &xAltSoundCallback)
    {
        s_xAltSoundCallback.SetCallback(&xAltSoundCallback);
    }


















    // match: 0x00BB9250
    Asura_AnimationController_Group *CreateControllerGroup(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup)
    {
        return m_xControllerData.CreateControllerGroup(uControllerHash, uInitialFlags, uPriority, pxBlend, pxParentGroup, this);
    }





    // match: 0x00BB2AE0
    Asura_AnimationController_Animation *CreateControllerAnimation(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, const unsigned int uAnimationHash, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup)
    {
        return m_xControllerData.CreateControllerAnimation(uControllerHash, uInitialFlags, uPriority, uAnimationHash, pxBlend, pxParentGroup, this);
    }





    // match: 0x00D2FFF0
    Asura_AnimationController_Animation *CreateControllerAnimation(const unsigned int uInitialFlags, const unsigned int uPriority, const unsigned int uAnimationHash, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup)
    {
        return m_xControllerData.CreateControllerAnimation(uInitialFlags, uPriority, uAnimationHash, pxBlend, pxParentGroup, this);
    }









    // match: 0x0155AB50
    Asura_AnimationController_RuntimeGeneratedAnimation *CreateControllerAnimationFromCurrentPose(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, Asura_AnimationBlend *pxBlend, Asura_Vector_3 *pxCompassPositionOut, Asura_Quat *pxCompassOrientationOut, const Asura_AnimationFromPose_RootPosAndOriFunctor *pxPosAndOriFunctor, Asura_AnimationController_Group *pxParentGroup) { return m_xControllerData.CreateControllerAnimationFromCurrentPose(uControllerHash, uInitialFlags, uPriority, pxBlend, *this, pxCompassPositionOut, pxCompassOrientationOut, pxPosAndOriFunctor, pxParentGroup); }





    // match: 0x00BB4F70
    bool DestroyController(const unsigned int uControllerHash) { return m_xControllerData.DestroyController(uControllerHash); }
    bool SetControllerAnimationID(const unsigned int, const unsigned int);

    // match: 0x016BA7C0
    void TraverseControllerAnimations(bool (__cdecl *pfnTraverse)(unsigned int, Asura_AnimationController_Animation *, void *), void *pUserData) { m_xControllerData.TraverseControllerAnimations(pfnTraverse, pUserData); }
    void TraverseControllerGroups(bool (__cdecl *)(unsigned int, Asura_AnimationController_Group *, void *), void *);
    void PrintDebugInfo(unsigned int &uCol, unsigned int &uRow, const bool bRenderControllerInfo, const char *szLogfile) const;
    void DebugRenderMarkerPoints(unsigned int uMarkerHash);
    void PlaySoundsForLastFrame() const;
    virtual void PlaySound(const int iSoundID, const Asura_Hierarchy_Anim &xAnimation, const Asura_Vector_3 &xPosition, unsigned int uSoundMarkerFlags) const; // vtable +0x08
    void PlayLoopedSound(int iAnimSoundID, const Asura_Hierarchy_Anim &xAnimation, unsigned int uSoundMarkerFlags) const;
    void PlayDialogue(int iAnimSoundID, const Asura_Hierarchy_Anim &xAnimation, unsigned int uDialogueEvent, unsigned int uSoundMarkerFlags) const;
    void StopLoopedSounds();
    const Asura_Hierarchy_Sound *GetSoundPropertiesFromAnimSoundID(int iAnimSoundID) const;
    const Asura_Hierarchy_Sound *GetSoundPropertiesFromAnimSoundID(int iAnimSoundID, const Asura_Hierarchy_Anim &xAnimation) const;
    bool GetMarkerLocation(int iMarkerIndex, int iSkinIndex, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix, bool bWorldSpace) const;
    bool GetMarkerLocationFromHash(unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix, bool bWorldSpace, int iAttachID) const;
    bool GetCachedMarkerLocationFromHash(unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix, bool bWorldSpace, int iAttachID) const;
    bool GetMarkerVelocityFromHash(unsigned int uMarkerHash, Asura_Vector_3 &xOutputVelocity, bool bWorldSpace, int iAttachID) const;
    bool GetBoneLocation(int iBoneIndex, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix, bool bWorldSpace) const;
    const Asura_Bounding_Box *GetBoneBB(int iBoneIdx) const;
    int GetClosestBone(const Asura_Vector_3 &vPosition);
    const Asura_Bounding_Box *GetManualBoneBB(int iBoneIdx) const;
    bool HasMarker(unsigned int uMarkerNameHash) const;
    bool LinkAnimation(Asura_Animation *pxChildAnimation, unsigned int uMarkerHash, bool bDeleteWithParent, int iID);
    bool LinkAnimation_BoneRelativeObjectSpace(Asura_Animation *pxChildAnimation, const Asura_Vector_3 &xObjectSpacePos, const Asura_Quat &xObjectSpaceOri, int iBoneID, bool bDeleteWithParent, int iID);
    bool LinkAnimation_BoneRelativeBoneSpace(Asura_Animation *pxChildAnimation, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, int iBoneID, bool bDeleteWithParent, int iID);
    bool UnlinkAnimation(Asura_Animation *pxChildAnimation);
    void UnlinkAllAnimations(bool bDeleteOnUnlink);
    Asura_AnimationAttachment *GetAttachmentFromMarkerIndex(int iMarkerIndex);
    const Asura_AnimationAttachment *GetAttachmentFromMarkerIndex(int iMarkerIndex) const;
    Asura_AnimationAttachment *GetAttachmentByID(int iID);
    const Asura_AnimationAttachment *GetAttachmentByID(int iID) const;










































































    // match: 0x00B71E80
    Asura_AnimationAttachment *GetFirstAttachment() { return m_pxFirstAttachment; }
    // match: 0x00B77000
    const Asura_AnimationAttachment *GetFirstAttachment() const { return m_pxFirstAttachment; }
    void DestroyAllAttachments();
    void UpdateAttachmentLocations() const;
    typedef void __cdecl ProjectInitialiseCallback(Asura_Animation *);
    typedef void __cdecl ProjectShutdownCallback(Asura_Animation *);
    static void SetProjectInitialiseCallback(void (__cdecl *)(Asura_Animation *));
    static void SetProjectShutdownCallback(void (__cdecl *)(Asura_Animation *));
    void SetProjectData(void *);
    void *GetProjectData();
    const void *GetProjectData() const;
















    // match: 0x00D32160
    void SetTextureAnimSequence(unsigned int uSeq) { m_xTextureAnimController.SetSequence(uSeq); }
    unsigned int GetTextureAnimSequence() const;



    // match: 0x00D321C0
    void SetTextureAnimSpeed(float fSpeed) { m_xTextureAnimController.SetSpeed(fSpeed); }
    float GetTextureAnimSpeed() const;
    const Asura_TextureAnimationController *GetTextureAnimController() const;
    bool GetSkinElementVisibility(int iElement) const;
    void SetSkinElementVisibility(int iElement, bool bVisible);






    // match: 0x00B704D0
    int GetNumSkinElements() const { return m_iNumSkinElements; }
    bool IsUsingDamageMap() const;
    float GetBoneDamageMapValue(int iBone) const;
    void SetBoneDamageMapValue(int iBone, float fValue);
    void ResetDamageMapValues();
    void RegisterShadow(unsigned int uRenderFlags);
    bool GetOffsetFromCompassPoint(Asura_Vector_3 &xPos) const;
    void SetAlpha(const float fAlpha, bool bSetAttachments);




















    // match: 0x00D30810
    float GetAlpha() const { return m_xRGBA.m_fA; }
    void SetRGB(float fR, float fG, float fB, bool bPropogateToAttachments);


    // match: 0x00EA3C90
    void SetSelfIllumination(float fContribution, float fColourise, const Asura_RGBA &xColour) { m_xTextureAnimController.SetSelfIllumination(fContribution, fColourise, xColour); }


    // match: 0x00EA3D00
    void SetSelfIlluminationEnable(bool bEnable) { m_xTextureAnimController.SetSelfIlluminationEnable(bEnable); }
    unsigned int GetMaterialOverrideMapID() const;
    void SetMaterialOverrideMapID(const unsigned int);
    bool GetBoneRelativePositionAndOrientation(const Asura_Vector_3 &xObjectSpacePos, const Asura_Quat &xObjectSpaceOri, int iBoneID, Asura_Vector_3 &xBoneRelativePos, Asura_Quat &xBoneRelativeOri) const;






    // match: 0x00D30070
    void SetIKSolver(Asura_Animation_IK_Solver *pxIKSolver) { m_pxIKSolver = pxIKSolver; }
    void SetIKUpdates(bool);
    void InvalidateNumTimerUpdatesAtLastIKUpdate();
    void AddToUpdateTimersList(Asura_Animation_BoneDataModifier *pxModifier);
    void AddToUpdateBoneDataList(Asura_Animation_BoneDataModifier *pxModifier);
    void RemoveFromUpdateTimersList(Asura_Animation_BoneDataModifier *pxModifier);
    void RemoveFromUpdateBoneDataList(Asura_Animation_BoneDataModifier *pxModifier);
    void UpdateLighting(unsigned int uRenderFlags) const;
    virtual void UpdateLighting(const Asura_Vector_3 &xLightingPosition) const; // vtable +0x0C























    // match: 0x014E1380
    unsigned int GetNumTimerUpdates() const { return m_xControllerData.GetTimerUpdateStamp(); }
protected:
    void Initialise();
    void UpdateBoneWorkspace(const Asura_Hierarchy_Tween &xTweenStore, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation) const;
    void UpdateTimers(float fTime, bool bIgnoreTimerFrameStamp);
    void InvalidateBonesUpdateFrameStamp();



















    // match: 0x011100D0
    void IncrementNumTimerUpdates() { ++m_xControllerData.m_uTimerUpdateStamp; }
    // match: 0x00B96500
    unsigned int GetNumTimerUpdatesAtLastBoneUpdate() const { return m_xControllerData.GetBonesUpdateStamp(); }
    // match: 0x00B72900
    void SetLastRenderedFrameStamp(unsigned int uFrame) { m_uLastRenderedFrameStamp = uFrame; }
    void DestroyAllControllers();
    static void PlaySoundsForLastFrame_Traverse(unsigned int uHash, const Asura_AnimationController_Animation *pxControllerAnimation);
    /* 0x0004 */ unsigned int m_uMaterialOverrideMapID;
    friend class Asura_Animation_ControllerData; friend class Asura_Physics_Ragdoll;
    /* 0x0008 */ Asura_Animation_IK_Solver *m_pxIKSolver;
    /* 0x000C */ mutable unsigned int m_uIKUpdateStamp;
    /* 0x0010 */ bool m_bDoIKUpdates;
public:
    typedef Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *> BoneDataModifierCollection;
protected:
    /* 0x0014 */ Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *> m_xUpdateTimersList;
    /* 0x0034 */ Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *> m_xUpdateBoneDataList;
    /* 0x0054 */ unsigned int m_uSkinCount;
    /* 0x0058 */ Asura_Hierarchy_Skin *m_apxSkins[3];
    /* 0x0064 */ Asura_Bounding_Box *m_pxMergedSectionBB;
    /* 0x0068 */ Asura_Collection_BitSet<128> m_xMergedBBValidFlags;
    /* 0x007C */ Asura_Collection_BitSet<128> m_xIgnoreBoneForLOSFlags;
    /* 0x0090 */ unsigned int m_uFrameNumberStamp;
    /* 0x0094 */ unsigned int m_uSoundFrameStamp;
    /* 0x0098 */ unsigned int m_uLastRenderedFrameStamp;
    /* 0x009C */ unsigned int m_uPositionUpdateStamp;
    /* 0x00A0 */ Asura_AnimationAttachment *m_pxFirstAttachment;
    /* 0x00A4 */ unsigned int m_uParentEntityGuid;
    /* 0x00A8 */ Asura_RGBA m_xRGBA;
    /* 0x00B8 */ void *m_pProjectData;
    /* 0x00BC */ Asura_TextureAnimationController m_xTextureAnimController;
    /* 0x00D0 */ Asura_Vector_3 m_xPosition;
    /* 0x00DC */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x0100 */ Asura_Quat m_xOrientQuat;
    union {
        /* 0x0110 */ unsigned short m_usAllBitFlags;
        /* 0x0110:0 */ unsigned short m_bRespectMaterialOverrides : 1;
    };
    /* 0x0114 */ Asura_Animation *m_pxParent;
    /* 0x0118 */ int m_iNumSkinElements;
    /* 0x011C */ bool *m_pabSkinElementVisible;
    /* 0x0120 */ float *m_pafBoneDamage;
    /* 0x0124 */ int m_iDamageMapBoneCount;
    /* 0x0128 */ bool m_bIsUsingDamageMap;
    /* 0x012C */ mutable Asura_Animation_SoundInstance *m_pxFirstSoundInstance;
    /* 0x0130 */ mutable Asura_Lighting_Solution *m_pxLightingSolution;
    /* 0x0134 */ mutable Asura_Animation_BoundsData m_xBoundsData;
    /* 0x0170 */ mutable Asura_Animation_ControllerData m_xControllerData;
    /* 0x01B4 */ mutable Asura_Animation_MarkerPointData m_xMarkerPointData;
    static void (__cdecl *s_pfnProjectInitialiseCallback)(Asura_Animation *);
    static void (__cdecl *s_pfnProjectShutdownCallback)(Asura_Animation *);
    static Asura_Callback_Wrapper_1Arg<bool,unsigned int const > s_xAltSoundCallback;
private:
    friend class Asura_Animation_BoundsData;
    friend class Asura_Animation_ModelSpaceTransforms;
    friend class Asura_Animation_MarkerPointData;
    friend class Asura_AnimationController_Group; friend class Asura_AnimationController_Animation; friend class Asura_AnimationAttachment; friend class Asura_AnimationAttachment_Animation; friend class Asura_AnimationAttachment_BoneRelativeAnimation; friend class Asura_AnimationAttachment_BoneRelative;
    /* 0x01C8 */ mutable Asura_Animation_ModelSpaceTransforms m_xModelSpaceTransforms;
};
// vtable: 0x0191DCB8
class Asura_AnimationFromPose_RootPosAndOriFunctor {
public:






















































































    // match: 0x00B7C620
    Asura_AnimationFromPose_RootPosAndOriFunctor() { }
    // match: 0x00B7C6E0
    virtual ~Asura_AnimationFromPose_RootPosAndOriFunctor() { } // vtable +0x00
    virtual bool CalculatePosAndOri(Asura_Vector_3 &, Asura_Quat &, const Asura_Hierarchy_Tween &, const Asura_Animation &) const = 0; // vtable +0x04
};
// vtable: 0x019E33C0
class Asura_AnimationFromPose_RootPosAndOriFunctor_FixedLocation : public Asura_AnimationFromPose_RootPosAndOriFunctor {
public:





    // match: 0x015A2A60
    Asura_AnimationFromPose_RootPosAndOriFunctor_FixedLocation(const Asura_Vector_3 &xPos, const Asura_Quat &xOri)
        : m_xPosition(xPos), m_xOrientation(xOri)
    {}

    // match: 0x015A2B00
    virtual bool CalculatePosAndOri(Asura_Vector_3 &xPos, Asura_Quat &xOri, const Asura_Hierarchy_Tween &xPose, const Asura_Animation &xParentAnim) const
    {
        xPos = m_xPosition;
        xOri = m_xOrientation;
        return true;
    }
private:
    /* 0x0004 */ const Asura_Vector_3 m_xPosition;
    /* 0x0010 */ const Asura_Quat m_xOrientation;
};
// guess: Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor: out-of-line functions in Asura_Animation.cpp (2)
// vtable: 0x0191DCAC
class Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor : public Asura_AnimationFromPose_RootPosAndOriFunctor {
public:
    Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor();
    void SetMaxDistanceToFloor(float);
    void SetOrientToRootBoneUp(bool);
    void SetReverseOriWhenFaceDown(bool);
    virtual bool CalculatePosAndOri(Asura_Vector_3 &xPos, Asura_Quat &xOri, const Asura_Hierarchy_Tween &xPose, const Asura_Animation &xParentAnim) const;
private:
    /* 0x0004 */ float m_fMaxDistanceToFloor;
    /* 0x0008 */ bool m_bOrientToRootBoneUp;
    /* 0x0009 */ bool m_bReverseOriWhenFaceDown;
};
