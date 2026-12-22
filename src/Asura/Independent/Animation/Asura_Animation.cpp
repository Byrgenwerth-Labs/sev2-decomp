#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Animation_BoneDataModifier.h"
#include "Animation/Asura_Animation_SoundInstance.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/asura_hierarchy_tween.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Light/Asura_GI_Solution.h"
#include "Light/Asura_Lighting_Solution.h"
#include "Physics/Asura_Physics.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_SortedRender.h"
#include "Rendering/Asura_Viewport.h"
#include "Rendering/Asura_Project_Skin_Elements.h"
#include "Shadows/Asura_Shadow_System.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Dialogue_System.h"
#include "animation/Asura_PlatformHierarchy.h"

extern unsigned int dvs_uRenderDebugInfoGuid;
extern int dvs_uRenderDebugInfoMarkerIndex;
extern bool dvs_bRenderFullAnimDebugInfo;
extern bool dvs_bRenderAnimControllerDebugInfo;
extern wchar_t dvs_wszRenderMarkerPointName[256];
extern float dvs_fRenderDebugInfoScreenOffset;
extern float dvs_fInterpolatedDebugInfoOffset;
extern bool dvs_bRenderBoundingSpheres;
extern bool dvs_bRenderAllBoundingSpheres;
extern bool dvs_bRenderMarkerPoints;
































// data: 0x01A3D9DC
Asura_Callback_Wrapper_1Arg<bool,unsigned int const > Asura_Animation::s_xAltSoundCallback; // dynamic initializer 0x018BB670



















































































// pdbx: overlap: the first line entry of Asura_Animation::Copy is line 159, but line 158 is the first free one



























































































































































































// pdbx: overlap: the first line entry of Asura_Animation::~Asura_Animation is line 349, but line 346 is the first free one





















































































// pdbx: overlap: the first line entry of Asura_Animation::SetSkin is line 435, but line 432 is the first free one































































































































































































// pdbx: overlap: the first line entry of Asura_Animation::InvalidateBonesUpdateFrameStamp is line 627, but line 624 is the first free one





















// pdbx: overlap: the first line entry of Asura_Animation::Update is line 649, but line 646 is the first free one



































// pdbx: overlap: the first line entry of Asura_Animation::Render is line 685, but line 682 is the first free one






















































































































// pdbx: overlap: the first line entry of Asura_Animation::SetPositionAndOrientation is line 799, but line 801 is the first free one













// pdbx: overlap: the first line entry of Asura_Animation::RegisterShadow is line 812, but line 815 is the first free one






// pdbx: overlap: the first line entry of Asura_Animation::PlaySoundsForLastFrame_Traverse is line 825, but line 822 is the first free one










































































































































































































































































































































// pdbx: overlap: the first line entry of Asura_Animation::PlayLoopedSound is line 1156, but line 1153 is the first free one


































































































// pdbx: overlap: the first line entry of Asura_Animation::PlayDialogue is line 1248, but line 1252 is the first free one






































// pdbx: overlap: the first line entry of Asura_Animation::StopLoopedSounds is line 1291, but line 1291 is the first free one












// pdbx: overlap: the first line entry of Asura_Animation::UpdateTimers is line 1305, but line 1304 is the first free one














































































// pdbx: overlap: the first line entry of Asura_Animation::GetMarkerLocation is line 1385, but line 1383 is the first free one






















// pdbx: overlap: the first line entry of Asura_Animation::GetMarkerLocationFromHash is line 1406, but line 1406 is the first free one
























































































































































// pdbx: overlap: the first line entry of Asura_Animation::GetMarkerVelocityFromHash is line 1560, but line 1559 is the first free one














































































































































// pdbx: overlap: the first line entry of Asura_Animation::GetBoneBB is line 1703, but line 1702 is the first free one






























// pdbx: overlap: the first line entry of Asura_Animation::GetManualBoneBB is line 1731, but line 1733 is the first free one































// pdbx: overlap: the first line entry of Asura_Animation::HasMarker is line 1762, but line 1765 is the first free one



























// pdbx: overlap: the first line entry of Asura_Animation::LinkAnimation is line 1787, but line 1793 is the first free one














// pdbx: overlap: the first line entry of Asura_Animation::GetSoundPropertiesFromAnimSoundID is line 1808, but line 1808 is the first free one























// pdbx: overlap: the first line entry of Asura_Animation::GetSoundPropertiesFromAnimSoundID is line 1832, but line 1832 is the first free one











// pdbx: overlap: the first line entry of Asura_Animation::AddToUpdateTimersList is line 1843, but line 1844 is the first free one











// pdbx: overlap: the first line entry of Asura_Animation::AddToUpdateBoneDataList is line 1856, but line 1856 is the first free one











// pdbx: overlap: the first line entry of Asura_Animation::RemoveFromUpdateTimersList is line 1869, but line 1868 is the first free one






// pdbx: overlap: the first line entry of Asura_Animation::RemoveFromUpdateBoneDataList is line 1874, but line 1875 is the first free one






// pdbx: overlap: the first line entry of Asura_Animation::LinkAnimation_BoneRelativeObjectSpace is line 1885, but line 1882 is the first free one









































































// data: 0x01A3D9E0
Asura_Vector_3 g_xBonePositionWorkspace[128]; // dynamic initializer 0x018BB6D0
// data: 0x01A3DFE0
Asura_Matrix_3x3 g_xBoneOrientationWorkspace[128]; // dynamic initializer 0x018BB730















































































































































































































































































































































































// pdbx: overlap: the first line entry of Asura_Animation::GetOffsetFromCompassPoint is line 2327, but line 2327 is the first free one


























































// pdbx: overlap: the first line entry of Asura_Animation::UpdateAttachmentLocations is line 2389, but line 2386 is the first free one





















































































// pdbx: overlap: the first line entry of Asura_Animation::UpdateLighting is line 2450, but line 2472 is the first free one





























































// pdbx: overlap: the first line entry of Asura_Animation::UpdateLighting is line 2528, but line 2534 is the first free one
























































































































































































































































// pdbx: overlap: the first line entry of Asura_Animation::GetAttachmentFromMarkerIndex is line 2778, but line 2783 is the first free one
// match: 0x00B7A5C0
// Asura_Animation::GetAttachmentFromMarkerIndex
Asura_AnimationAttachment *Asura_Animation::GetAttachmentFromMarkerIndex(int iMarkerIndex)
{
    Asura_AnimationAttachment *pxAttachment;
    Asura_AnimationAttachment *pxChildAttachment;
    pxAttachment = m_pxFirstAttachment;
    while (pxAttachment != NULL) {
        if (pxAttachment->m_iMarkerPointIndex == iMarkerIndex) {
            return pxAttachment;
        }
        if (pxAttachment->GetAttachedAnimation()) {
            pxChildAttachment = pxAttachment->GetAttachedAnimation()->GetAttachmentFromMarkerIndex(iMarkerIndex);
            if (pxChildAttachment != NULL) {
                return pxChildAttachment;
            }
        }
        pxAttachment = pxAttachment->m_pxNextAttachment;
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 2799
// pdbx: overlap: the first line entry of Asura_Animation::GetAttachmentFromMarkerIndex is line 2803, but line 2805 is the first free one
// match: 0x00B7A6A0
// Asura_Animation::GetAttachmentFromMarkerIndex
const Asura_AnimationAttachment *Asura_Animation::GetAttachmentFromMarkerIndex(int iMarkerIndex) const
{
    Asura_AnimationAttachment *pxAttachment;
    Asura_AnimationAttachment *pxChildAttachment;
    pxAttachment = m_pxFirstAttachment;
    while (pxAttachment != NULL) {
        if (pxAttachment->m_iMarkerPointIndex == iMarkerIndex) {
            return pxAttachment;
        }
        if (pxAttachment->GetAttachedAnimation()) {
            pxChildAttachment = pxAttachment->GetAttachedAnimation()->GetAttachmentFromMarkerIndex(iMarkerIndex);
            if (pxChildAttachment != NULL) {
                return pxChildAttachment;
            }
        }
        pxAttachment = pxAttachment->m_pxNextAttachment;
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 2824







// match: 0x00B7A780
// Asura_Animation::GetAttachmentByID
Asura_AnimationAttachment *Asura_Animation::GetAttachmentByID(int iID)
{
    Asura_AnimationAttachment *pxAttachment;
    Asura_AnimationAttachment *pxChildAttachment;
    pxAttachment = m_pxFirstAttachment;
    for (; pxAttachment != NULL; pxAttachment = pxAttachment->m_pxNextAttachment) {
        if (pxAttachment->GetID() == iID) {
            return pxAttachment;
        }
        if (pxAttachment->GetAttachedAnimation()) {
            pxChildAttachment = pxAttachment->GetAttachedAnimation()->GetAttachmentByID(iID);
            if (pxChildAttachment != NULL) {
                return pxChildAttachment;
            }
        }
    }

    return NULL;
}










// match: 0x00B7A870
// Asura_Animation::GetAttachmentByID
const Asura_AnimationAttachment *Asura_Animation::GetAttachmentByID(int iID) const
{
    Asura_AnimationAttachment *pxAttachment;
    Asura_AnimationAttachment *pxChildAttachment;
    pxAttachment = m_pxFirstAttachment;
    for (; pxAttachment != NULL; pxAttachment = pxAttachment->m_pxNextAttachment) {
        if (pxAttachment->GetID() == iID) {
            return pxAttachment;
        }
        if (pxAttachment->GetAttachedAnimation()) {
            pxChildAttachment = pxAttachment->GetAttachedAnimation()->GetAttachmentByID(iID);
            if (pxChildAttachment != NULL) {
                return pxChildAttachment;
            }
        }
    }

    return NULL;
}





// match: 0x00B7A960
// Asura_Animation::DestroyAllAttachments
void Asura_Animation::DestroyAllAttachments()
{

    while (m_pxFirstAttachment != NULL) {

        m_pxFirstAttachment->OnParentDeletion();
        m_pxFirstAttachment->UnlinkAttachment();
    }
}



// match: 0x00B7AA10
// Asura_Animation::UnlinkAllAnimations
void Asura_Animation::UnlinkAllAnimations(bool bDeleteOnUnlink)
{
    while (m_pxFirstAttachment != NULL) {

        m_pxFirstAttachment->UnlinkAttachment(bDeleteOnUnlink);
    }
}








// match: 0x00B7AA80
// Asura_Animation::DestroyAllControllers
void Asura_Animation::DestroyAllControllers()
{

    if (m_xControllerData.m_pxRootControllerGroup != NULL) {
    } else {
    }
    m_xControllerData.m_pxRootControllerGroup = NULL;
} // pdbx: the closing brace's line entry is line 2930

// match: 0x00B7AB40
// Asura_Animation::GetSkinElementVisibility
bool Asura_Animation::GetSkinElementVisibility(int iElement) const
{
    if (m_pabSkinElementVisible != NULL) {

        if (iElement >= 0 && iElement < m_iNumSkinElements) {

            return m_pabSkinElementVisible[iElement];
        }
        ASURA_ASSERT(false, "Skin element out of range!");


        return true;

    }

    return true;

}
// pdbx: overlap: the first line entry of Asura_Animation::SetSkinElementVisibility is line 2956, but line 2953 is the first free one
// match: 0x00B7AC30
// Asura_Animation::SetSkinElementVisibility
void Asura_Animation::SetSkinElementVisibility(int iElement, bool bVisible)
{
    static unsigned char ucIgnore;
    if (m_pabSkinElementVisible != NULL) {
        if (iElement >= 0 && iElement < m_iNumSkinElements) {
            m_pabSkinElementVisible[iElement] = bVisible;
            return;
        }
        AsuraAssert_CheckForInitialise();
        if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
            if (Asura_AssertFired("c:\\sourcecode\\asura_root\\asura\\independent\\animation\\asura_animation.cpp", 2956 + 9, "false", "Skin element out of range!", &ucIgnore)) {
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2968
// match: 0x00B7AD20
// Asura_Animation::GetBoneDamageMapValue
float Asura_Animation::GetBoneDamageMapValue(int iBone) const
{
    if (iBone >= 0 && iBone < m_iDamageMapBoneCount) {

        return m_pafBoneDamage[iBone];

    }

    return 0.0f;

}
// pdbx: overlap: the first line entry of Asura_Animation::SetBoneDamageMapValue is line 2987, but line 2984 is the first free one



























// pdbx: overlap: the first line entry of Asura_Animation::ResetDamageMapValues is line 3015, but line 3012 is the first free one











// pdbx: overlap: the first line entry of Asura_Animation::PrintDebugInfo is line 3026, but line 3024 is the first free one
















































































































// match: 0x00B7C350
// Asura_Animation::GetCachedCoarseBoundingBox
void Asura_Animation::GetCachedCoarseBoundingBox(Asura_Bounding_Box &xAABB) const
{
    // pdbx: partial lift (7 of 20 instructions unrecognised)
    xAABB.Reset();
    xAABB.Set(GetCachedBoundingSphereCentre());
    // unrec +0x0046: fxch st(1)
    // unrec +0x0048: fcompi st(1)
    // unrec +0x004A: fstp st(0)
    // unrec +0x004C: jbe 0xb7c3b2
    // unrec +0x0056: push ecx
    // unrec +0x0057: fstp dword ptr [esp]
    // unrec +0x005D: call 0xb19cbe
} // pdbx: the closing brace's line entry is line 3148
// pdbx: overlap: the first line entry of Asura_Animation::GetCoarseBoundingBox is line 3151, but line 3152 is the first free one







// pdbx: overlap: the first line entry of Asura_Animation::GetModelSpaceTransforms is line 3157, but line 3160 is the first free one







// pdbx: overlap: the first line entry of Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor::Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor is line 3170, but line 3168 is the first free one








// pdbx: overlap: the first line entry of Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor::CalculatePosAndOri is line 3177, but line 3177 is the first free one




























































// pdbx: globals the PDB places in Asura_Animation.obj (their lines are not recorded):
//   0x0191CFCC  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x0191CFD0  const float LargeFloat;
//   0x0191CFD4  const float Pi;
//   0x0191CFD8  const float fSQRT_2;
//   0x01A2C14C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A2C150  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A2C154  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A2C158  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A2C15C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A2C160  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A2C164  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A2C168  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A2C16C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A2C170  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A2C174  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A2C178  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A2C17C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A2C180  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A2C184  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A2C188  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A2C18C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A2C190  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A2C194  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A2C198  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A2C19C  float dbg_fDefaultActorRagdollToAnimMaxDisplacementToFloor;
//   0x01A3D9A8  void (__cdecl *Asura_Animation::s_pfnProjectInitialiseCallback)(Asura_Animation *);
//   0x01A3D9AC  void (__cdecl *Asura_Animation::s_pfnProjectShutdownCallback)(Asura_Animation *);
//   0x01A3D9D4  const float fONE_OVER_SQRT_2;
//   0x01A3D9D8  const float Deg90;

// pdbx: functions the PDB places in Asura_Animation.obj whose lines are in other files (or that have none):
//   0x00B7C3F0  Asura_Animation::GetCachedCoarseBoundingSphereRadius  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:170
//   0x00B7C450  Asura_Animation::GetCachedBoundingSphereCentre  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:171
//   0x00B75A50  Asura_Animation::GetVelocity  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:196
//   0x00B72F20  Asura_Animation::GetPosition  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:205
//   0x00B72F60  Asura_Animation::GetOrientation  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:206
//   0x00B75B70  Asura_Animation::GetOrientQuat  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:207
//   0x00B72870  Asura_Animation::GetSkin  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:215
//   0x00B75BB0  Asura_Animation::GetSkinHashID  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:216
//   0x00B728C0  Asura_Animation::GetParentEntityGUID  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:225
//   0x00B73D30  Asura_Animation::GetRootControllerGroup  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:228
//   0x00B76850  Asura_Animation::GetTweenStore  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:231
//   0x00B78190  Asura_Animation::GetTweenStore  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:235
//   0x00B71E80  Asura_Animation::GetFirstAttachment  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:435
//   0x00B77000  Asura_Animation::GetFirstAttachment  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:436
//   0x00B704D0  Asura_Animation::GetNumSkinElements  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:481
//   0x00B72900  Asura_Animation::SetLastRenderedFrameStamp  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:593
//   0x00B7C620  Asura_AnimationFromPose_RootPosAndOriFunctor::Asura_AnimationFromPose_RootPosAndOriFunctor  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:739
//   0x00B7C6E0  Asura_AnimationFromPose_RootPosAndOriFunctor::~Asura_AnimationFromPose_RootPosAndOriFunctor  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:740
//   0x00B72770  Asura_Animation_BoundsData::GetBoundingSphereCentre  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_boundsdata.h:32
//   0x00B727B0  Asura_Animation_BoundsData::GetTightBoundingSphereRadius  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_boundsdata.h:33
//   0x00B727F0  Asura_Animation_BoundsData::GetCoarseBoundingSphereRadius  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_boundsdata.h:34
//   0x00B72830  Asura_Animation_BoundsData::GetBoundingBox  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_boundsdata.h:35
//   0x00B73D90  Asura_Animation_ControllerData::GetRootControllerGroup  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_controllerdata.h:67
//   0x00B75B30  Asura_Animation_ControllerData::GetRootControllerGroup  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_controllerdata.h:68
//   0x00B768B0  Asura_Animation_ControllerData::GetTweenStore  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_controllerdata.h:92
//   0x00B75AD0  Asura_Animation_ControllerData::GetVelocity  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_controllerdata.h:95
//   0x00B71B40  Asura_Animation_System::GetSkinByHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_system.h:210
//   0x00B718A0  Asura_AnimationAttachment::GetID  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:94
//   0x00B78C20  Asura_AnimationAttachment::CanBeTestedForLOS  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:99
//   0x00B71E40  Asura_AnimationAttachment::GetNextAttachment  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:135
//   0x00B7B630  Asura_AnimationAttachment::GetNextAttachment  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:136
//   0x00B718E0  Asura_AnimationAttachment::GetMarkerPointIndex  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:153
//   0x00B71920  Asura_AnimationAttachment::SetMarkerPointIndex  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:154
//   0x00B71970  Asura_AnimationAttachment::GetMarkerPointSkinIndex  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:155
//   0x00B719B0  Asura_AnimationAttachment::SetMarkerPointSkinIndex  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:156
//   0x00B6F950  Asura_AnimationController::SetAsuraAnimation  c:\sourcecode\asura_root\asura\independent\animation\asura_animationcontroller.h:140
//   0x00B73070  Asura_AnimationController::IsActive  c:\sourcecode\asura_root\asura\independent\animation\asura_animationcontroller.h:151
//   0x00B73CA0  Asura_AnimationController_Animation::IsPlaying  c:\sourcecode\asura_root\asura\independent\animation\asura_animationcontroller_animation.h:132
//   0x00B73CF0  Asura_AnimationController_Animation::GetAnimationHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationcontroller_animation.h:178
//   0x00B74700  Asura_AnimationController_Group::GetTweenStore  c:\sourcecode\asura_root\asura\independent\animation\asura_animationcontroller_group.h:121
//   0x00B6F5F0  Asura_Hierarchy_Bone_Anim::~Asura_Hierarchy_Bone_Anim  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy.h:156
//   0x00B7BEF0  Asura_Hierarchy_Skin::GetName  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy.h:330
//   0x00B6FD70  Asura_Hierarchy_Skin::GetHashID  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy.h:331
//   0x00B79A50  Asura_Hierarchy_Skin::GetBB  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy.h:404
//   0x00B71A40  Asura_Hierarchy_Skin::GetMarkerPointIndex  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy.h:522
//   0x00B71AD0  Asura_Hierarchy_Skin::GetMarkerPointHashID  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy.h:535
//   0x00B73550  Asura_Hierarchy_Anim::GetHashID  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy.h:656
//   0x00B76610  Asura_Hierarchy_TweenStore_BoneData::GetPosition  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy_tween.h:245
//   0x00B76670  Asura_Hierarchy_TweenStore_BoneData::GetOrientation  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy_tween.h:255
//   0x00B77B50  Asura_Hierarchy_TweenStore_BoneData::GetOrientation  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy_tween.h:265
//   0x00B746B0  Asura_Hierarchy_Tween::IsBlendError  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy_tween.h:383
//   0x00B77BB0  Asura_Hierarchy_Tween::HasBoneData  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy_tween.h:1231
//   0x00B766D0  Asura_Hierarchy_Tween::GetBoneData  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy_tween.h:1236
//   0x00B767B0  Asura_Hierarchy_Tween::IsPositionDataValid  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy_tween.h:1337
//   0x00B76800  Asura_Hierarchy_Tween::IsPositionDataInWorldspace  c:\sourcecode\asura_root\asura\independent\animation\asura_hierarchy_tween.h:1347
//   0x00B74740  Asura_TextureAnimationController::UpdateTimer  c:\sourcecode\asura_root\asura\independent\animation\asura_textureanimation.h:218
//   0x00B7D270  Asura_BitReference<Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> > >::Asura_BitReference<Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:61
//   0x00B7CEF0  Asura_BitReference<Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> > >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:66
//   0x00B7CF60  Asura_BitReference<Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> > >::operator bool  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:86
//   0x00B7CD80  Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:145
//   0x00B7E3F0  Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:152
//   0x00B7E440  Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:153
//   0x00B7E490  Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:159
//   0x00B7E520  Asura_BitSet_StaticMemoryPolicy<128>::GetStorage  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:275
//   0x00B7E560  Asura_BitSet_StaticMemoryPolicy<128>::GetStorage  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:276
//   0x00B7E6C0  Asura_BitSet_StaticMemoryPolicy<128>::GetCapacityImplementation  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:277
//   0x00B7E5A0  Asura_BitSet_StaticMemoryPolicy<128>::GetUnderlyingDataSizeInBits  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:278
//   0x00B7E5E0  Asura_BitSet_StaticMemoryPolicy<128>::GetStorageSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:279
//   0x00B7EE70  Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >::Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:461
//   0x00B7DB00  Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >::~Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:466
//   0x00B7EED0  Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:472
//   0x00B7DB50  Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >::GetBit  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:604
//   0x00B7DC80  Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >::SetBit  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:617
//   0x00B7DDC0  Asura_Collection_BitSet_Base<Asura_BitSet_StaticMemoryPolicy<128> >::SetAllBits  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:631
//   0x00B7F800  Asura_BitSet_StaticMemoryPolicy<128>::Asura_BitSet_StaticMemoryPolicy<128>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:665
//   0x00B7F890  Asura_BitSet_StaticMemoryPolicy<128>::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:675
//   0x00B7DF60  Asura_Collection_BitSet<128>::Asura_Collection_BitSet<128>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:689
//   0x00B7DFC0  Asura_Collection_BitSet<128>::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:694
//   0x00B7F000  Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:137
//   0x00B7CCC0  Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:152
//   0x00B7D420  Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *>::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:315
//   0x00B7D480  Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *>::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:323
//   0x00B7E680  Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *>::GetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:327
//   0x00B7FBC0  Asura_CollectionNode_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData>::GetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:327
//   0x00B7D7C0  Asura_Collection_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData,Asura_Default_Hash<unsigned int> >::~Asura_Collection_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData,Asura_Default_Hash<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:386
//   0x00B7D760  Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:453
//   0x00B7F370  Asura_Collection_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData,Asura_Default_Hash<unsigned int> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:591
//   0x00B7E7E0  Asura_Collection_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData,Asura_Default_Hash<unsigned int> >::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:607
//   0x00B7FC00  Asura_Collection_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData,Asura_Default_Hash<unsigned int> >::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:717
//   0x00B7F440  Asura_Collection_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData,Asura_Default_Hash<unsigned int> >::DeallocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:759
//   0x00B7F050  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:150
//   0x00B7CD20  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:163
//   0x00B7E370  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::GetBackSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:194
//   0x00B7F0A0  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::GetFrontSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:195
//   0x00B7F0E0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *>::SetPrevious  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:234
//   0x00B7F130  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:235
//   0x00B7D230  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *>::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:237
//   0x00B7D4E0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *>::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:240
//   0x00B7F180  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *>::GetPrevious  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:243
//   0x00B7E3B0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *>::GetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:246
//   0x00B7F1C0  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *>::IsSentinel  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:249
//   0x00B7ED20  Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *>::Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:301
//   0x00B7FFE0  Asura_CollectionNode_DoublyLinkedList<Asura_Animation_BoneDataModifier *>::Asura_CollectionNode_DoublyLinkedList<Asura_Animation_BoneDataModifier *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:307
//   0x00B7D820  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:320
//   0x00B7D8B0  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::~Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:345
//   0x00B7E840  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:381
//   0x00B7DA30  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:403
//   0x00B7DA90  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::GetEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:415
//   0x00B7E980  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::FindNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:476
//   0x00B7F630  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::InsertBetweenNodes  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:503
//   0x00B7E8F0  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::InsertReturningNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:527
//   0x00B7D910  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:550
//   0x00B7EA60  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::EraseNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:581
//   0x00B7D9B0  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::FindAndErase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:619
//   0x00B7FD20  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:649
//   0x00B7F4F0  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:676
//   0x00B7EB30  Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>::InitialiseSentinels  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:704
//   0x00B7F920  Asura_CollectionHelper_Algorithms::LowerBound<Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >,Asura_Animation_BoneDataModifier *,Asura_GeneralPurposeFunctors::LessThan<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:217
//   0x00B7EF90  Asura_CollectionHelper_Algorithms::LowerBound<Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >,Asura_Animation_BoneDataModifier *,Asura_GeneralPurposeFunctors::LessThan<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:296
//   0x00B7E240  Asura_CollectionHelper_Algorithms::LowerBound<Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:305
//   0x00B80050  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_DoublyLinkedList<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x00B7FE80  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_DoublyLinkedList<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x00B7FF60  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x00B7FCA0  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_CollectionNode_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData> *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00B7E770  Asura_CollectionIterator_Factory<Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> > >::Create<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00B7EE00  Asura_CollectionIterator_Factory<Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> > >::Create<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00B7ED80  Asura_CollectionIterator_Factory<Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> > >::Create<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00B7D0E0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> >::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:101
//   0x00B7D140  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:103
//   0x00B7D1E0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> >::IsDone  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:109
//   0x00B7F310  Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> >::Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:173
//   0x00B7FA20  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> >::Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:198
//   0x00B7E100  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> >::Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:226
//   0x00B7E170  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_AnimationController_Animation *,Asura_Default_Hash<unsigned int> >,Asura_AnimationController_Animation *,Asura_CollectionNode_HashTable<unsigned int,Asura_AnimationController_Animation *> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:303
//   0x00B7D3C0  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:65
//   0x00B7D080  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:67
//   0x00B7F2D0  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::GetCurrentNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:73
//   0x00B7FB10  Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:125
//   0x00B7E620  Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:128
//   0x00B7D020  Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:140
//   0x00B7F210  Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:148
//   0x00B7F270  Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::Asura_Iterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:151
//   0x00B7F790  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:175
//   0x00B7F740  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:204
//   0x00B7FF00  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:214
//   0x00B7EF30  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:222
//   0x00B7E020  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:237
//   0x00B7E080  Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Animation_BoneDataModifier *>,Asura_Animation_BoneDataModifier *,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Animation_BoneDataModifier *> >::operator!=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:299
//   0x00B7D5E0  Asura_Pair<unsigned int,Asura_AnimationController_Animation *>::GetValue1  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x00B7D620  Asura_Pair<unsigned int,Asura_AnimationController_Animation *>::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:85
//   0x00B7CFC0  Asura_TemplateHashTree<bool>::GetDataByHash  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:876
//   0x00B7E2C0  Asura_TemplateTree_DefaultCompareFunction::Compare<unsigned int>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:54
//   0x00B7D2C0  Asura_TemplateTree<unsigned int,bool,Asura_TemplateTree_DefaultCompareFunction>::GetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:285
//   0x00B7D520  Asura_TemplateTree<unsigned int,bool,Asura_TemplateTree_DefaultCompareFunction>::FindNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:748
//   0x00B800C0  Asura_Callback_Wrapper_1Arg<bool,unsigned int const >::Asura_Callback_Wrapper_1Arg<bool,unsigned int const >  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:762
//   0x00B80110  Asura_Callback_Wrapper_1Arg<bool,unsigned int const >::~Asura_Callback_Wrapper_1Arg<bool,unsigned int const >  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:792
//   0x00B7CDE0  Asura_Callback_Wrapper_1Arg<bool,unsigned int const >::IsValid  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:817
//   0x00B7CE80  Asura_Callback_Wrapper_1Arg<bool,unsigned int const >::Execute  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:830
//   0x00B7FB70  Asura_GeneralPurposeFunctors::LessThan<Asura_Animation_BoneDataModifier *>::operator()  c:\sourcecode\asura_root\asura\independent\core\asura_generalpurposefunctors.h:40
//   0x00B71B90  Asura_HashedFilename_System::GetFilename  c:\sourcecode\asura_root\asura\independent\core\asura_hash.h:118
//   0x00B71BC0  Asura_Universal_HashLookup::GetName  c:\sourcecode\asura_root\asura\independent\core\asura_hash.h:154
//   0x00B7CC20  Asura_LOS_InputData::Asura_LOS_InputData  c:\sourcecode\asura_root\asura\independent\core\asura_los.h:92
//   0x00B78E50  Asura_LOS_InputData::GetUpdateAnimationBoneData  c:\sourcecode\asura_root\asura\independent\core\asura_los.h:115
//   0x018BB5D0  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x00B725D0  Asura_Maths::Lerp  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:385
//   0x00B78E00  Asura_Vector_3::operator[]  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:766
//   0x00B7CBD0  Asura_Vector_3::SetY  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:774
//   0x00B70390  Asura_Matrix_3x3::operator=  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:856
//   0x00B75090  Asura_Matrix_3x3::Asura_Matrix_3x3  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:868
//   0x00B78C70  Asura_Bounding_Box::Scale  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1362
//   0x00B72C40  Asura_Bounding_Box::GetMax  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1454
//   0x00B72CC0  Asura_Bounding_Box::GetMin  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1455
//   0x00B79BE0  Asura_SphericalHarmonics_Order2_RGB::Zero  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:2269
//   0x00B71BF0  Asura_String::GetString  c:\sourcecode\asura_root\asura\independent\core\asura_string.h:291
//   0x00B73590  Asura_String::GetString  c:\sourcecode\asura_root\asura\independent\core\asura_string.h:295
//   0x00B71FA0  Asura_Timers::GetFrameNumber  c:\sourcecode\asura_root\asura\independent\core\asura_timers.h:82
//   0x00B7D710  Asura_ResourceSet<Asura_Hierarchy_Skin,unsigned int,10>::GetBucketFromKey  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:190
//   0x00B7E700  Asura_ResourceSet<Asura_Hierarchy_Skin,unsigned int,10>::LinearSearchForKeyPosition  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:226
//   0x00B7D660  Asura_ResourceSet<Asura_Hierarchy_Skin,unsigned int,10>::GetResource  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:263
//   0x00B71FE0  Asura_CPUProfile_Renderer::IsDetailedEntityRender  c:\sourcecode\asura_root\asura\independent\debugging\asura_cpuprofile_renderer.h:64
//   0x00B71A00  Asura_Collision_Object::GetBoundingBox  c:\sourcecode\asura_root\asura\independent\dynamics\asura_collision_object.h:54
//   0x00B6F9A0  Asura_RGBA::Asura_RGBA  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:34
//   0x00B7B8E0  Asura_RGBA::Asura_RGBA  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:35
//   0x00B7B790  Asura_RGBA::Asura_RGBA  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:36
//   0x00B7B670  Asura_RGBA::Asura_RGBA  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:38
//   0x00B70450  Asura_RGBA::operator=  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:41
//   0x00B7B6D0  Asura_RGBA::operator*  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:54
//   0x00B7B810  Asura_RGBA::operator+=  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:58
//   0x00B7B960  Asura_RGBA::operator*=  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:68
//   0x00B7BA20  Asura_RGBA::ToUIntARGB  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:149
//   0x00B7BD20  Asura_RGBA::FromUIntARGB  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:169
//   0x00B72950  Asura_Primitive_Render::SetRenderParams  c:\sourcecode\asura_root\asura\independent\rendering\asura_primitive_render.h:181
//   0x00B7C1F0  Asura_Primitive_Render::IsActive  c:\sourcecode\asura_root\asura\independent\rendering\asura_primitive_render.h:193
//   0x00B729B0  Asura_Primitive_Render::DrawSphereWorld  c:\sourcecode\asura_root\asura\independent\rendering\asura_primitive_render.h:199
//   0x00B72B60  Asura_Primitive_Render::DrawBoundingBoxWorld  c:\sourcecode\asura_root\asura\independent\rendering\asura_primitive_render.h:437
//   0x00B7C230  Asura_Primitive_Render::DrawAxisWorld  c:\sourcecode\asura_root\asura\independent\rendering\asura_primitive_render.h:532
//   0x00B79DD0  Asura_SortedRender::IsTransparentPass  c:\sourcecode\asura_root\asura\independent\rendering\asura_sortedrender.h:75
//   0x00B72D40  Asura_Viewport::GetHeight  c:\sourcecode\asura_root\asura\independent\rendering\asura_viewport.h:45
//   0x00B735D0  Asura_Sound_Event::GetName  c:\sourcecode\asura_root\asura\independent\sound\asura_sound_event.h:402
//   0x00B6F500  Asura_PlatformHierarchy_NeedIndependentSkinData  c:\sourcecode\asura_root\asura\pc\animation\asura_platformhierarchy.h:21
//   0x00B79B20  Asura_AVector4::GetX  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:1940
//   0x00B79B60  Asura_AVector4::GetY  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:1945
//   0x00B79BA0  Asura_AVector4::GetZ  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:1950
//   0x00B79A90  Asura_AMatrix4x4::GetTranslation  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:2115
//   0x00B72A80  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00B72AF0  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00B72E80  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x00B7BE10  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x00B76120  Asura_Matrix_3x3::Transpose  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:371
//   0x00B761F0  Asura_Matrix_3x3::ApplyTranspose  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:388
//   0x00B709F0  Asura_Matrix_3x3::Identity  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:395
//   0x00B74D40  Asura_Matrix_3x3::operator*  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:401
//   0x00B7BE90  Asura_Vector_2::Asura_Vector_2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:447
//   0x00B76330  Asura_Vector_3::operator-=  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:624
//   0x00B75990  Asura_Vector_3::operator/  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:663
//   0x00B76590  Asura_Quat::Asura_Quat  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:938
//   0x00B7A530  Asura_Quat::Invert  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:954
//   0x00B750F0  Asura_Quat::RotateVector  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1152
//   0x00B763C0  Asura_Quat::operator*  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1175
//   0x018BB620  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x00B6F530  Asura_Hierarchy_Bone_Anim::`vector deleting destructor'  (no line entries)
//   0x00B6F9E0  Asura_Animation::`scalar deleting destructor'  (no line entries)
//   0x00B70510  Asura_Animation_BoundsData::operator=  (no line entries)
//   0x00B70EC0  Asura_Collection_BitSet<128>::~Asura_Collection_BitSet<128>  (no line entries)
//   0x00B70F10  Asura_Animation_MarkerPointData::~Asura_Animation_MarkerPointData  (no line entries)
//   0x00B70F60  Asura_Lighting_Solution::`scalar deleting destructor'  (no line entries)
//   0x00B79630  Asura_Hierarchy_Bone_RestFrame::Asura_Hierarchy_Bone_RestFrame  (no line entries)
//   0x00B7C670  Asura_AnimationFromPose_RootPosAndOriFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B7C720  Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor::`scalar deleting destructor'  (no line entries)
//   0x00B7C790  Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor::~Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor  (no line entries)
//   0x00B7E320  Asura_BitSet_StaticMemoryPolicy<128>::~Asura_BitSet_StaticMemoryPolicy<128>  (no line entries)
//   0x018FAE20  `dynamic atexit destructor for 'Asura_Animation::s_xAltSoundCallback''  (no line entries)
