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








// data: 0x01A2C19C
static float dbg_fDefaultActorRagdollToAnimMaxDisplacementToFloor = 1.0f;






















// data: 0x01A3D9DC
Asura_Callback_Wrapper_1Arg<bool,unsigned int const > Asura_Animation::s_xAltSoundCallback;






// match: 0x00B6F6A0
Asura_Animation::Asura_Animation(unsigned int uHashSkin)
    : m_uMaterialOverrideMapID(0)
    , m_xUpdateTimersList(NULL)
    , m_xUpdateBoneDataList(NULL)
    , m_uSoundFrameStamp(0)
    , m_uLastRenderedFrameStamp(0)
    , m_pxFirstAttachment(NULL)
    , m_pProjectData(NULL)


{

    m_uSkinCount = 0;
    for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; i++)
    {
        m_apxSkins[i] = NULL;
    }
    m_xIgnoreBoneForLOSFlags.SetAllBits(false);
    m_xMergedBBValidFlags.SetAllBits(false);
    m_pxMergedSectionBB = NULL;

    InvalidateBonesUpdateFrameStamp();

    m_xControllerData.m_pxRootControllerGroup = new Asura_AnimationController_Group(0x3580E2, 0x20001, 0x4000, NULL);
    m_xControllerData.m_pxRootControllerGroup->SetAsuraAnimation(this);





    SetSkin(uHashSkin, 0);
    Initialise();
}

// match: 0x00B6FA50
Asura_Animation::Asura_Animation(const Asura_Animation *pxAnim)
    : m_uMaterialOverrideMapID(0)
    , m_xUpdateTimersList(NULL)
    , m_xUpdateBoneDataList(NULL)
    , m_uSoundFrameStamp(0)
    , m_uLastRenderedFrameStamp(0)
    , m_pxFirstAttachment(NULL)
    , m_pProjectData(NULL)


{

    m_uSkinCount = 0;
    for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; i++)
    {
        m_apxSkins[i] = NULL;
    }
    m_xIgnoreBoneForLOSFlags.SetAllBits(false);
    m_xMergedBBValidFlags.SetAllBits(false);
    m_pxMergedSectionBB = NULL;

    InvalidateBonesUpdateFrameStamp();

    m_xControllerData.m_pxRootControllerGroup = new Asura_AnimationController_Group(0x3580E2, 0x20001, 0x4000, NULL);

    m_xControllerData.m_pxRootControllerGroup->SetAsuraAnimation(this);





    for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; i++)
    {
        SetSkin(pxAnim->m_apxSkins[i] ? pxAnim->m_apxSkins[i]->GetHashID() : 0, i);
    }
    Initialise();
    Copy(pxAnim, false, false, true);
}

// match: 0x00B6FDB0
void Asura_Animation::Copy(const Asura_Animation *pxSrcAnim, bool bCopySkin, bool bCopyOneShotAnims, bool bCopyAttachments)
{

    UnlinkAllAnimations(false);

    for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; i++)
    {
        if (m_apxSkins[i] != pxSrcAnim->m_apxSkins[i])
        {
            if (bCopySkin)
            {
                SetSkin(pxSrcAnim->m_apxSkins[i] ? pxSrcAnim->m_apxSkins[i]->GetHashID() : 0, 0);
            }
            else
            {
                ASURA_ASSERT(m_apxSkins[i] == NULL || pxSrcAnim->m_apxSkins[i] == NULL || m_apxSkins[i]->NumberOfBones == pxSrcAnim->m_apxSkins[i]->NumberOfBones, "");
            }
        }
    }


    m_uFrameNumberStamp = pxSrcAnim->m_uFrameNumberStamp;
    m_xRGBA = pxSrcAnim->m_xRGBA;
    m_xTextureAnimController = pxSrcAnim->m_xTextureAnimController;
    m_xPosition = pxSrcAnim->m_xPosition;
    m_xOrientation = pxSrcAnim->m_xOrientation;
    m_xOrientQuat = pxSrcAnim->m_xOrientQuat;
    m_usAllBitFlags = pxSrcAnim->m_usAllBitFlags;

    m_uMaterialOverrideMapID = pxSrcAnim->m_uMaterialOverrideMapID;

    m_xControllerData.m_uTimerUpdateStamp = pxSrcAnim->m_xControllerData.m_uTimerUpdateStamp;
    m_xControllerData.m_uBonesUpdateStamp = pxSrcAnim->m_xControllerData.m_uBonesUpdateStamp;
    m_xControllerData.m_uAnimFlagUpdateStamp = pxSrcAnim->m_xControllerData.m_uAnimFlagUpdateStamp;
    m_xControllerData.m_uBoneZeroUpdateStamp = pxSrcAnim->m_xControllerData.m_uBoneZeroUpdateStamp;
    m_uPositionUpdateStamp = pxSrcAnim->m_uPositionUpdateStamp;
    m_xModelSpaceTransforms.m_uModelSpaceUpdateStamp = pxSrcAnim->m_xModelSpaceTransforms.m_uModelSpaceUpdateStamp;
    m_xControllerData.m_uVelocityUpdateStamp = pxSrcAnim->m_xControllerData.m_uVelocityUpdateStamp;

    m_xBoundsData = pxSrcAnim->m_xBoundsData;
    m_xModelSpaceTransforms = pxSrcAnim->m_xModelSpaceTransforms;

    m_xControllerData.m_iLastAnimFlagQueryData = pxSrcAnim->m_xControllerData.m_iLastAnimFlagQueryData;


    DestroyAllControllers();
    m_xControllerData.m_pxRootControllerGroup = static_cast<Asura_AnimationController_Group *>(pxSrcAnim->m_xControllerData.m_pxRootControllerGroup->Duplicate(this));


    if (bCopyAttachments)
    {
        CopyAttachments(pxSrcAnim);
    }






    if (pxSrcAnim->GetNumSkinElements() > 0)
    {
        if (m_pabSkinElementVisible)
        {
            delete[] m_pabSkinElementVisible;
        }

        m_pabSkinElementVisible = new bool[pxSrcAnim->GetNumSkinElements()];
        for (int i = 0; i < pxSrcAnim->GetNumSkinElements(); i++)
        {
            m_pabSkinElementVisible[i] = pxSrcAnim->GetSkinElementVisibility(i);
        }
    }



    if (m_pafBoneDamage)
    {
        delete[] m_pafBoneDamage;
    }

    m_bIsUsingDamageMap = pxSrcAnim->m_bIsUsingDamageMap;
    m_iDamageMapBoneCount = pxSrcAnim->m_iDamageMapBoneCount;
    m_pafBoneDamage = new float[m_iDamageMapBoneCount];
    for (int i = 0; i < m_iDamageMapBoneCount; i++)
    {
        m_pafBoneDamage[i] = pxSrcAnim->m_pafBoneDamage[i];
    }

    m_xIgnoreBoneForLOSFlags = pxSrcAnim->m_xIgnoreBoneForLOSFlags;
}

// match: 0x00B70600
void Asura_Animation::CopyAttachments(const Asura_Animation *pxSrcAnim)
{
    if (pxSrcAnim->m_pxFirstAttachment)
    {
        m_pxFirstAttachment = pxSrcAnim->m_pxFirstAttachment->Clone(this);


        Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;

        do
        {
            pxAttachment->m_uDeleteAttachedObjectWithParent = true;
            pxAttachment->m_uDeleteWhenUnlinked = true;
            pxAttachment = pxAttachment->m_pxNextAttachment;
        }
        while (pxAttachment);
    }
}

// match: 0x00B706E0
void Asura_Animation::Initialise()
{
    ASURA_ASSERT(m_apxSkins[0], "Asura_Animation::Initialise() called with no skin.");

    m_uFrameNumberStamp = static_cast<unsigned int>(uINITIAL_FRAMESTAMP);

    m_pxFirstAttachment = NULL;


    m_xControllerData.m_uTimerUpdateStamp = 1;
    InvalidateBonesUpdateFrameStamp();

    m_uParentEntityGuid = ASURA_GUID_UNREGISTERED;

    m_xRGBA.m_fA = 1.0f;


    m_pxIKSolver = NULL;
    m_uIKUpdateStamp = 0;
    m_bDoIKUpdates = true;


    m_pxParent = NULL;

    m_xPosition.Zero();
    m_xOrientation.Identity();
    m_xOrientQuat = Asura_Maths::IdentityQuat;

    m_usAllBitFlags = 0;


    m_bRespectMaterialOverrides = false;




    m_pxLightingSolution = NULL;







    m_pabSkinElementVisible = NULL;
    m_iNumSkinElements = Asura_Project_Skin_Elements::AllocateDefaultVisibilityFlags(this, &m_pabSkinElementVisible);



    m_pafBoneDamage = NULL;
    m_iDamageMapBoneCount = 0;
    m_bIsUsingDamageMap = false;


    m_pxFirstSoundInstance = NULL;





    m_xControllerData.m_iLastAnimFlagQueryData = 0;

    if (s_pfnProjectInitialiseCallback)
    {
        s_pfnProjectInitialiseCallback(this);
    }


    UpdateTimers(0.0f, true);
    m_xControllerData.UpdateBones(this, Asura_Animation_ControllerData::ASURA_ANIMATION_USE_NORMAL_LOD);
    m_xModelSpaceTransforms.Update(this);
    m_xControllerData.UpdateVelocities(this);
    m_xBoundsData.UpdateCoarseBoundingSphere(this);
    m_uFrameNumberStamp = static_cast<unsigned int>(uINITIAL_FRAMESTAMP);

    InvalidateBonesUpdateFrameStamp();
}
// match: 0x00B70AE0
Asura_Animation::~Asura_Animation()
{
    if (s_pfnProjectShutdownCallback)
    {
        s_pfnProjectShutdownCallback(this);
    }









    if (m_pxParent)
    {


        m_pxParent->UnlinkAnimation(this);
    }




    delete m_pxLightingSolution;
    DestroyAllAttachments();


    if (m_pabSkinElementVisible)
    {
        delete[] m_pabSkinElementVisible;
    }



    if (m_pafBoneDamage)
    {
        delete[] m_pafBoneDamage;
    }



    StopLoopedSounds();


    for (BoneDataModifierCollection::Iterator xItr = m_xUpdateBoneDataList.GetBegin();
         xItr != m_xUpdateBoneDataList.GetEnd(); xItr.Next())
    {
        xItr.GetData()->OnAnimationDestruction();
    }
    for (BoneDataModifierCollection::Iterator xItr = m_xUpdateTimersList.GetBegin();
         xItr != m_xUpdateTimersList.GetEnd(); xItr.Next())
    {
        xItr.GetData()->OnAnimationDestruction();
    }






















    delete m_xControllerData.m_pxRootControllerGroup;
    m_xControllerData.m_pxRootControllerGroup = NULL;

    delete[] m_pxMergedSectionBB;
    m_pxMergedSectionBB = NULL;
}

// match: 0x00B70FD0
void Asura_Animation::SetSkin(unsigned int uHashSkin, unsigned int uSkinIndex)
{
    if (uSkinIndex != 0 && m_apxSkins[0] == NULL)
    {
        ASURA_ASSERT(false, "You must set skin 0 on an animation before setting any others");
        return;
    }

    Asura_Hierarchy_Skin *pxNewSkin = uHashSkin ? Asura_Animation_System::GetSkinByHash(uHashSkin) : NULL;




    ASURA_ASSERT(uSkinIndex == 0 || !pxNewSkin || m_apxSkins[0]->NumberOfBones == pxNewSkin->NumberOfBones, "All Skins on animation must contain the same number of bones");

    if (uSkinIndex != 0 && pxNewSkin && m_apxSkins[0]->NumberOfBones != pxNewSkin->NumberOfBones)
    {

        return;
    }


    if (!pxNewSkin)
    {
        if (m_apxSkins[uSkinIndex])
        {
            m_uSkinCount--;
        }
        m_apxSkins[uSkinIndex] = NULL;



        if (uHashSkin != ASURA_HASH_ID_UNSET)
        {
            const char *szSkinName = Asura_HashedFilename_System::GetFilename(uHashSkin, false);
            if (!szSkinName)
            {

                szSkinName = Asura_Universal_HashLookup::GetName(uHashSkin, false);
            }
            ASURA_ASSERTF(m_apxSkins[uSkinIndex], "Skin '%s' (0x%08x) not found", szSkinName ? szSkinName : "unknown", uHashSkin);
        }

    }
    else
    {
        const Asura_Hierarchy_Skin *pxOldSkin = m_apxSkins[uSkinIndex];
        m_apxSkins[uSkinIndex] = pxNewSkin;

        if (m_apxSkins[uSkinIndex] && !pxOldSkin)
        {
            m_uSkinCount++;
        }



        if (pxOldSkin && m_apxSkins[uSkinIndex])
        {
            Asura_AnimationAttachment *pxCurrentAttachment = m_pxFirstAttachment;
            while (pxCurrentAttachment)
            {
                const int iOldMarkerIndex = pxCurrentAttachment->GetMarkerPointIndex();
                const unsigned int uOldMarkerSkinIndex = pxCurrentAttachment->GetMarkerPointSkinIndex();

                if (iOldMarkerIndex >= 0)
                {

                    if (uOldMarkerSkinIndex >= uSkinIndex)
                    {
                        unsigned int uMarkerHash;
                        if (uOldMarkerSkinIndex == uSkinIndex)
                        {
                            uMarkerHash = pxOldSkin->GetMarkerPointHashID(iOldMarkerIndex);
                        }
                        else
                        {
                            uMarkerHash = m_apxSkins[uSkinIndex] ? m_apxSkins[uSkinIndex]->GetMarkerPointHashID(iOldMarkerIndex) : 0;
                        }
                        int iNewMarkerIndex = -1;

                        for (unsigned int u = uSkinIndex; u < ASURA_ANIMATION_SKIN_COUNT; u++)
                        {
                            if (m_apxSkins[u] && m_apxSkins[u]->GetMarkerPointIndex(uMarkerHash, iNewMarkerIndex))
                            {
                                pxCurrentAttachment->SetMarkerPointIndex(iNewMarkerIndex);
                                pxCurrentAttachment->SetMarkerPointSkinIndex(u);
                                break;
                            }
                        }

                        ASURA_ASSERTF(iNewMarkerIndex != -1, "ERROR in SetSkin: New skin ('%s') doesn't have a marker point with hash ID '%x'.\n\nAttachment ID '%d''s marker point is no longer valid.", m_apxSkins[uSkinIndex]->Name.GetString(), uMarkerHash, pxCurrentAttachment->GetID());
                    } }

                pxCurrentAttachment = pxCurrentAttachment->m_pxNextAttachment;
            }
        }



        ASURA_ASSERT(uSkinIndex == 0 || !pxNewSkin || m_apxSkins[0]->NumberOfBones == pxNewSkin->NumberOfBones, "All Skins on animation must contain the same number of bones");









        if (uSkinIndex == 0 && pxOldSkin)
        {
            UpdateTimers(0.0f, true);
        }
    }


    m_xMarkerPointData.Clear();

    if (m_uSkinCount > 1)
    {
        delete[] m_pxMergedSectionBB;
        m_pxMergedSectionBB = new Asura_Bounding_Box[m_apxSkins[0]->NumberOfBones];













        for (int iBoneIndex = 0; iBoneIndex < m_apxSkins[0]->NumberOfBones; iBoneIndex++)
        {
            m_pxMergedSectionBB[iBoneIndex].Reset();
            for (int iSkinIndex = 0; iSkinIndex < ASURA_ANIMATION_SKIN_COUNT; iSkinIndex++)
            {
                const Asura_Hierarchy_Skin *pxSkin = m_apxSkins[iSkinIndex];

                if (pxSkin)
                {
                    if (iBoneIndex < m_apxSkins[0]->NumberOfBones)
                    {
                        if (pxSkin->SectionData && pxSkin->SectionData[iBoneIndex].m_pxLOSMesh)
                        {
                            m_pxMergedSectionBB[iBoneIndex].Set(pxSkin->SectionData[iBoneIndex].m_pxLOSMesh->GetBoundingBox());
                            m_xMergedBBValidFlags[iBoneIndex] = true;
                        }
                        else if (pxSkin->m_pxSectionBoundingBoxData && pxSkin->m_pxSectionBoundingBoxData[iBoneIndex].m_uValid)
                        {
                            m_pxMergedSectionBB[iBoneIndex].Set(pxSkin->m_pxSectionBoundingBoxData[iBoneIndex].m_xBB);
                            m_xMergedBBValidFlags[iBoneIndex] = true;
                        }
                    }
                }




            }
        }

    }
    else
    {
        delete[] m_pxMergedSectionBB;
        m_pxMergedSectionBB = NULL;
    }
}

// match: 0x00B71C30
void Asura_Animation::SetRespectMaterialOverrides(bool bRespectMaterialOverrides, bool bPropagateToAttachments)
{
    m_bRespectMaterialOverrides = bRespectMaterialOverrides;

    if (bPropagateToAttachments)
    {
        for (Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment; pxAttachment != NULL; pxAttachment = pxAttachment->m_pxNextAttachment)
        {
            Asura_Animation *pxAttachmentAnim = pxAttachment->GetAttachedAnimation();
            if (pxAttachmentAnim)
            {
                pxAttachmentAnim->SetRespectMaterialOverrides(bRespectMaterialOverrides, bPropagateToAttachments);
            }
        }
    }
}

// match: 0x00B71D20
void Asura_Animation::InvalidateBonesUpdateFrameStamp()
{
    m_xControllerData.m_uBonesUpdateStamp = 0;
    m_xBoundsData.m_uBoundingBoxUpdateStamp = 0;
    m_xControllerData.m_uAnimFlagUpdateStamp = 0;
    m_xControllerData.m_uBoneZeroUpdateStamp = 0;
    m_xModelSpaceTransforms.m_uModelSpaceUpdateStamp = 0;
    m_uPositionUpdateStamp = 0;
    m_xControllerData.m_uVelocityUpdateStamp = 0;
    m_xBoundsData.m_uCoarseBoundingSphereBBUpdateStamp = 0;
    m_xBoundsData.m_uCoarseBoundingSpherePosnUpdateStamp = 0;
    m_xBoundsData.m_uTightBoundingSphereUpdateStamp = 0;
    Asura_AnimationAttachment *pxAttachment = GetFirstAttachment();
    while (pxAttachment)
    {
        pxAttachment->InvalidateFrameStamp();
        pxAttachment = pxAttachment->GetNextAttachment();
    }
}


// match: 0x00B71EC0
void Asura_Animation::Update(float fTime, bool bPlaySounds)
{




    UpdateTimers(fTime, true);



    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender())
    {
        Asura_CPUProfile_Renderer::SetName(35, "Entity Render - Play Sounds For Last Frame");



        Asura_CPUProfile_Renderer::StartProfile(35);
    }



    if (m_uSoundFrameStamp != Asura_Timers::GetFrameNumber())
    {
        if (bPlaySounds)
        {
            PlaySoundsForLastFrame();
        }

        m_uSoundFrameStamp = Asura_Timers::GetFrameNumber();
    }
    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender())
    {
        Asura_CPUProfile_Renderer::StopProfile(35);
    }
}


















































































































// match: 0x00B72D80
void Asura_Animation::SetPositionAndOrientation(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{

    if (!xPosition.ApproximatelyEquals(GetPosition(), 0.000001f) || !xOrientation.ApproximatelyEquals(GetOrientation(), 0.000001f))
    {
        m_uPositionUpdateStamp++;

        m_xPosition = xPosition;
        m_xOrientation = xOrientation;
        m_xOrientQuat.FromMatrix(xOrientation);
    }
}
// match: 0x00B72FA0
void Asura_Animation::RegisterShadow(unsigned int uRenderFlags)
{
    Asura_Shadow_System::RegisterShadowCaster(this, uRenderFlags);
}








// match: 0x00B73000
void Asura_Animation::PlaySoundsForLastFrame_Traverse(unsigned int uHash, const Asura_AnimationController_Animation *pxControllerAnimation)
{
    if (pxControllerAnimation && pxControllerAnimation->IsActive())
    {

        pxControllerAnimation->PlaySoundsForLastFrame();
    }
}









































































































































































































































































































































































































































































// match: 0x00B742A0
void Asura_Animation::StopLoopedSounds()
{
    while (m_pxFirstSoundInstance)
    {
        Asura_Animation_SoundInstance *pxInstance = m_pxFirstSoundInstance;
        m_pxFirstSoundInstance = m_pxFirstSoundInstance->m_pxNext;

        pxInstance->StopSound();
        Asura_Animation_System::DeallocateSoundInstance(pxInstance);

    }
}










































































































































































































































































































































































































































































// match: 0x00B76C00
bool Asura_Animation::HasMarker(unsigned int uMarkerNameHash) const
{
    int iIgnored;

    for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; i++)
    {
        if (m_apxSkins[i] && m_apxSkins[i]->GetMarkerPointIndex(uMarkerNameHash, iIgnored))
        {
            return true;
        }
    }

    for (const Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment; pxAttachment != NULL; pxAttachment = pxAttachment->m_pxNextAttachment)
    {
        const Asura_Animation *pxAttachmentAnim = pxAttachment->GetAttachedAnimation();
        if (pxAttachmentAnim && pxAttachmentAnim->HasMarker(uMarkerNameHash))
        {
            return true;
        }
    }

    return false;
}

// match: 0x00B76D50
bool Asura_Animation::LinkAnimation(Asura_Animation *pxChildAnimation, unsigned int uMarkerHash, bool bDeleteWithParent, int iID)
{
    ASURA_ASSERT(uMarkerHash != ASURA_HASH_ID_UNSET, "");
    ASURA_ASSERT(pxChildAnimation, "");

    if (pxChildAnimation)
    {

        Asura_AnimationAttachment_Animation *pxAttachment = new Asura_AnimationAttachment_Animation(pxChildAnimation, bDeleteWithParent);
        pxAttachment->SetID(iID);


        return pxAttachment->LinkAttachment(this, uMarkerHash, true);
    }
    else
    {
        return false;
    }
}

// match: 0x00B76F10
const Asura_Hierarchy_Sound *Asura_Animation::GetSoundPropertiesFromAnimSoundID(int iAnimSoundID) const
{
    const Asura_Hierarchy_Sound *pxSoundProp = NULL;
    if (m_apxSkins[0])
    {
        pxSoundProp = m_apxSkins[0]->GetSoundPropertiesFromAnimSoundID(iAnimSoundID);
    }
    if (!pxSoundProp)
    {

        const Asura_AnimationAttachment *pxAttachment = GetFirstAttachment();
        while (pxAttachment && !pxSoundProp)
        {
            const Asura_Animation *pxAnimation = pxAttachment->GetAttachedAnimation();
            if (pxAnimation)
            {
                pxSoundProp = pxAnimation->GetSoundPropertiesFromAnimSoundID(iAnimSoundID);
            }
            pxAttachment = pxAttachment->m_pxNextAttachment;
        }
    }
    return pxSoundProp;
}
// match: 0x00B77040
const Asura_Hierarchy_Sound *Asura_Animation::GetSoundPropertiesFromAnimSoundID(int iAnimSoundID, const Asura_Hierarchy_Anim &xAnimation) const
{

    const Asura_Hierarchy_Sound *pxSoundProp = GetSoundPropertiesFromAnimSoundID(iAnimSoundID);
    if (pxSoundProp) { return pxSoundProp; }


    return xAnimation.GetSoundPropertiesFromAnimSoundID(iAnimSoundID);

}


























// match: 0x00B77300
void Asura_Animation::RemoveFromUpdateTimersList(Asura_Animation_BoneDataModifier *pxModifier)
{
    m_xUpdateTimersList.FindAndErase(pxModifier);
}
// match: 0x00B77360
void Asura_Animation::RemoveFromUpdateBoneDataList(Asura_Animation_BoneDataModifier *pxModifier)
{
    m_xUpdateBoneDataList.FindAndErase(pxModifier);
}






// match: 0x00B773C0
bool Asura_Animation::LinkAnimation_BoneRelativeObjectSpace(Asura_Animation *pxChildAnimation, const Asura_Vector_3 &xObjectSpacePos, const Asura_Quat &xObjectSpaceOri, int iBoneID, bool bDeleteWithParent, int iID)
{
    Asura_Vector_3 xBoneSpacePosition;
    Asura_Quat xBoneSpaceOri;

    if (!GetBoneRelativePositionAndOrientation(xObjectSpacePos, xObjectSpaceOri, iBoneID, xBoneSpacePosition, xBoneSpaceOri))
    {
        return false;
    }

    return LinkAnimation_BoneRelativeBoneSpace(pxChildAnimation, xBoneSpacePosition, xBoneSpaceOri, iBoneID, bDeleteWithParent, iID);
}

// match: 0x00B774E0
bool Asura_Animation::LinkAnimation_BoneRelativeBoneSpace(Asura_Animation *pxChildAnimation, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, int iBoneID, bool bDeleteWithParent, int iID)
{
    if (pxChildAnimation)
    {

        Asura_AnimationAttachment_BoneRelativeAnimation *pxAttachment = new Asura_AnimationAttachment_BoneRelativeAnimation(pxChildAnimation, bDeleteWithParent, false);
        pxAttachment->SetID(iID);

        return pxAttachment->LinkAttachment_BoneRelative(this, xBoneRelativePos, xBoneRelativeOri, iBoneID, true);

    } else {

        ASURA_ASSERT(false, "Null Child Animation");
        return false;
    }
}

// match: 0x00B77650
bool Asura_Animation::UnlinkAnimation(Asura_Animation *pxChildAnimation)
{
    if (!pxChildAnimation)
    {
        ASURA_ASSERT(pxChildAnimation, "");
        return false;
    }


    Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;
    while (pxAttachment)
    {
        Asura_Animation *pxAttachedAnim = pxAttachment->GetAttachedAnimation();
        if (pxAttachedAnim)
        {
            if (pxAttachedAnim == pxChildAnimation)
            {

                pxAttachment->UnlinkAttachment();
                return true;
            } else {

                if (pxAttachedAnim->UnlinkAnimation(pxChildAnimation))
                {
                    return true;
                }
            }
        }
        pxAttachment = pxAttachment->m_pxNextAttachment;
    }


    return false;
}







// data: 0x01A3D9E0
static Asura_Vector_3 g_xBonePositionWorkspace[128];
// data: 0x01A3DFE0
static Asura_Matrix_3x3 g_xBoneOrientationWorkspace[128];












































































































































































































































































































































































// match: 0x00B78EA0
bool Asura_Animation::GetOffsetFromCompassPoint(Asura_Vector_3 &xPos) const
{


    const Asura_Hierarchy_Tween *pxTweenStore = GetTweenStore();
    if (!pxTweenStore->IsPositionDataValid())
    {
        return false;
    }



    ASURA_ASSERT(!pxTweenStore->IsPositionDataInWorldspace(), "");

    pxTweenStore->GetBoneData(0).GetPosition(xPos);

    return true;
}











// match: 0x00B78FA0
void Asura_Animation::SetAlpha(const float fAlpha, bool bSetAttachments)
{
    m_xRGBA.m_fA = fAlpha;

    if (!bSetAttachments) { return; }

    Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;
    while (pxAttachment) {

        pxAttachment->SetAlpha(fAlpha, bSetAttachments);

        pxAttachment = pxAttachment->m_pxNextAttachment;
    }
}


// match: 0x00B79060
void Asura_Animation::SetRGB(float fR, float fG, float fB, bool bPropogateToAttachments)
{
    m_xRGBA.m_fR = fR;
    m_xRGBA.m_fG = fG;
    m_xRGBA.m_fB = fB;

    if (!bPropogateToAttachments) { return; }

    for (Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment; pxAttachment != NULL; pxAttachment = pxAttachment->m_pxNextAttachment) {

        pxAttachment->SetRGB(fR, fG, fB, bPropogateToAttachments);
    }

}











































































































































// match: 0x00B79C80
void Asura_Animation::UpdateLighting(const Asura_Vector_3 &xLightingPosition) const
{

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender())
    {
        Asura_CPUProfile_Renderer::SetName(29, "Entity Render - Update Lighting"); Asura_CPUProfile_Renderer::StartProfile(29);
    }


    if (!m_pxLightingSolution)
    {
        m_pxLightingSolution = new Asura_Lighting_Solution;
    }

    m_pxLightingSolution->SetPosition(xLightingPosition);

    const bool bIncludeDynamicLights = Asura_SortedRender::IsTransparentPass();

    m_pxLightingSolution->RecalculateLighting(true, bIncludeDynamicLights);

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender())
    {
        Asura_CPUProfile_Renderer::StopProfile(29);
    }

}































































































































































































































// match: 0x00B7A5C0
Asura_AnimationAttachment *Asura_Animation::GetAttachmentFromMarkerIndex(int iMarkerIndex)
{
    Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;

    while (pxAttachment)
    {
        if (pxAttachment->m_iMarkerPointIndex == iMarkerIndex) { return pxAttachment; }


        if (pxAttachment->GetAttachedAnimation())
        {
            Asura_AnimationAttachment *pxChildAttachment = pxAttachment->GetAttachedAnimation()->GetAttachmentFromMarkerIndex(iMarkerIndex);
            if (pxChildAttachment)
            {
                return pxChildAttachment;
            }
        }

        pxAttachment = pxAttachment->m_pxNextAttachment;
    }

    return NULL;
}

// match: 0x00B7A6A0
const Asura_AnimationAttachment *Asura_Animation::GetAttachmentFromMarkerIndex(int iMarkerIndex) const
{
    Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;

    while (pxAttachment)
    {
        if (pxAttachment->m_iMarkerPointIndex == iMarkerIndex) { return pxAttachment; }


        if (pxAttachment->GetAttachedAnimation())
        {
            Asura_AnimationAttachment *pxChildAttachment = pxAttachment->GetAttachedAnimation()->GetAttachmentFromMarkerIndex(iMarkerIndex);
            if (pxChildAttachment)
            {
                return pxChildAttachment;
            }
        }

        pxAttachment = pxAttachment->m_pxNextAttachment;
    }

    return NULL;
}











// match: 0x00B7A780
Asura_AnimationAttachment *Asura_Animation::GetAttachmentByID(int iID)
{
    for (Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment; pxAttachment != NULL; pxAttachment = pxAttachment->m_pxNextAttachment)
    {
        if (pxAttachment->GetID() == iID) { return pxAttachment; }


        if (pxAttachment->GetAttachedAnimation())
        {
            Asura_AnimationAttachment *pxChildAttachment = pxAttachment->GetAttachedAnimation()->GetAttachmentByID(iID);
            if (pxChildAttachment)
            {
                return pxChildAttachment;
            }
        }
    }

    return NULL;
}











// match: 0x00B7A870
const Asura_AnimationAttachment *Asura_Animation::GetAttachmentByID(int iID) const
{
    for (Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment; pxAttachment != NULL; pxAttachment = pxAttachment->m_pxNextAttachment)
    {
        if (pxAttachment->GetID() == iID) { return pxAttachment; }


        if (pxAttachment->GetAttachedAnimation())
        {
            Asura_AnimationAttachment *pxChildAttachment = pxAttachment->GetAttachedAnimation()->GetAttachmentByID(iID);
            if (pxChildAttachment)
            {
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
void Asura_Animation::DestroyAllControllers()
{

    delete m_xControllerData.m_pxRootControllerGroup;
    m_xControllerData.m_pxRootControllerGroup = NULL;
}




// match: 0x00B7AB40
bool Asura_Animation::GetSkinElementVisibility(int iElement) const
{
    if (m_pabSkinElementVisible)
    {
        if (iElement >= 0 && iElement < m_iNumSkinElements)
        {
            return m_pabSkinElementVisible[iElement];
        }
        ASURA_ASSERT(false, "Skin element out of range!");


        return true;
    }
    else
    {
        return true;
    }
}
// match: 0x00B7AC30
void Asura_Animation::SetSkinElementVisibility(int iElement, bool bVisible)
{
    if (m_pabSkinElementVisible)
    {
        if (iElement >= 0 && iElement < m_iNumSkinElements)
        {
            m_pabSkinElementVisible[iElement] = bVisible;
        }
        else
        {
            ASURA_ASSERT(false, "Skin element out of range!");
        }
    }
}




// match: 0x00B7AD20
float Asura_Animation::GetBoneDamageMapValue(int iBone) const
{
    if (iBone >= 0 && iBone < m_iDamageMapBoneCount)
    {
        return m_pafBoneDamage[iBone];
    }
    else
    {
        return 0.0f;
    }
}
// match: 0x00B7AD90
void Asura_Animation::SetBoneDamageMapValue(int iBone, float fValue)
{
    if (m_apxSkins[0])
    {

        if (m_apxSkins[0]->NumberOfBones != m_iDamageMapBoneCount)
        {
            if (m_pafBoneDamage)
            {
                delete[] m_pafBoneDamage;
            }

            m_iDamageMapBoneCount = m_apxSkins[0]->NumberOfBones;
            m_pafBoneDamage = new float[m_iDamageMapBoneCount];
            for (int i = 0; i < m_iDamageMapBoneCount; i++)
            {
                m_pafBoneDamage[i] = 0.0f;
            }
        }
    }

    if (iBone >= 0 && iBone < m_iDamageMapBoneCount)
    {
        m_pafBoneDamage[iBone] = Asura_Maths::ClampToRange(fValue, 0.0f, 1.0f);
        m_bIsUsingDamageMap = true;
    }
}
// match: 0x00B7AF80
void Asura_Animation::ResetDamageMapValues()
{
    for (int i = 0; i < m_iDamageMapBoneCount; i++)
    {
        m_pafBoneDamage[i] = 0.0f;
    }
    m_bIsUsingDamageMap = false;
}





















































































































// match: 0x00B7C350
void Asura_Animation::GetCachedCoarseBoundingBox(Asura_Bounding_Box &xAABB) const
{
    xAABB.Reset();
    xAABB.Set(GetCachedBoundingSphereCentre());
    if (GetCachedCoarseBoundingSphereRadius() > 0.0f)
    {
        xAABB.Grow(GetCachedCoarseBoundingSphereRadius());
    }
}
// match: 0x00B7C4B0
void Asura_Animation::GetCoarseBoundingBox(Asura_Bounding_Box &xAABB)
{
    m_xBoundsData.UpdateCoarseBoundingSphere(this);
    GetCachedCoarseBoundingBox(xAABB);
}
// match: 0x00B7C520
const Asura_Animation_ModelSpaceTransforms &Asura_Animation::GetModelSpaceTransforms() const
{
    m_xModelSpaceTransforms.Update(this);
    return m_xModelSpaceTransforms;
}







// match: 0x00B7C590
Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor::Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor()
    : m_fMaxDistanceToFloor(dbg_fDefaultActorRagdollToAnimMaxDisplacementToFloor), m_bOrientToRootBoneUp(false), m_bReverseOriWhenFaceDown(false) {
}











































































































































































































































































































































