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








// data: 0x01A3D9A8
Asura_Animation::ProjectInitialiseCallback *Asura_Animation::s_pfnProjectInitialiseCallback;
// data: 0x01A3D9AC
Asura_Animation::ProjectShutdownCallback *Asura_Animation::s_pfnProjectShutdownCallback;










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
// match: 0x00B72020
void Asura_Animation::Render(unsigned int uRenderFlags, unsigned int uCamVisFlags)
{

    const Asura_Hierarchy_Skin *pxPrimarySkin = GetSkin(0);






    if (pxPrimarySkin)
    {






        ASURA_ASSERT(pxPrimarySkin->m_pxSectionBoundingBoxData, "");






        m_xBoundsData.UpdateTightBoundingSphere(this);




        if (!(uRenderFlags & 0x2000000))
        {
            SetLastRenderedFrameStamp(Asura_Timers::GetFrameNumber());
            Asura_Hierarchy_System::Render(this, uCamVisFlags, uRenderFlags);
        }
    }


    Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;

    while (pxAttachment)
    {
        uRenderFlags &= ~0x8000000;
        pxAttachment->Render(uRenderFlags);


        pxAttachment = pxAttachment->m_pxNextAttachment;
    }




    if (uRenderFlags & 0x2000000) { return; }


    const bool bPrintDebugInfo = dvs_uRenderDebugInfoGuid != ASURA_GUID_UNREGISTERED && dvs_uRenderDebugInfoGuid == GetParentEntityGUID();

    if ((bPrintDebugInfo && dvs_bRenderBoundingSpheres) || dvs_bRenderAllBoundingSpheres)
    {
        Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);
        Asura_Primitive_Render::DrawBoundingBoxWorld(m_xBoundsData.GetBoundingBox(), m_xPosition, m_xOrientQuat, 0x80FFFFFF);
        Asura_Primitive_Render::DrawSphereWorld(m_xBoundsData.GetBoundingSphereCentre(), m_xBoundsData.GetTightBoundingSphereRadius(), 0x80FF8080, 16, 8);
        Asura_Primitive_Render::DrawSphereWorld(m_xBoundsData.GetBoundingSphereCentre(), m_xBoundsData.GetCoarseBoundingSphereRadius(), 0x8080FF80, 15, 7);
    }

    if (bPrintDebugInfo)
    {

        unsigned int uCol = 2;
        unsigned int uRow = 2;
        if (dvs_uRenderDebugInfoMarkerIndex == -1)
        {
            PrintDebugInfo(uCol, uRow, dvs_bRenderAnimControllerDebugInfo, NULL);

        }
        else {
            const Asura_AnimationAttachment *pxAttach = GetAttachmentFromMarkerIndex(dvs_uRenderDebugInfoMarkerIndex);

            if (pxAttach && pxAttach->GetAttachedAnimation())
            {
                pxAttach->GetAttachedAnimation()->PrintDebugInfo(uCol, uRow, dvs_bRenderAnimControllerDebugInfo, NULL);
            }
        }



        float fNumScreenUsed = uRow * Asura_Primitive_Render::GetDebugFontHeight() / Asura_Viewport::GetHeight();
        fNumScreenUsed = Asura_Maths::Max<float>(fNumScreenUsed - 1.0f, 0.0f);

        dvs_fRenderDebugInfoScreenOffset = Asura_Maths::ClampToRange<float>(dvs_fRenderDebugInfoScreenOffset, 0.0f, fNumScreenUsed);


        dvs_fInterpolatedDebugInfoOffset = Asura_Maths::Lerp(dvs_fInterpolatedDebugInfoOffset, dvs_fRenderDebugInfoScreenOffset, 0.25f);



        if (dvs_bRenderMarkerPoints || dvs_wszRenderMarkerPointName[0])
        {

            unsigned int uMarkerHash = 0;
            if (!dvs_bRenderMarkerPoints)
            {
                char szTemp[256];
                Asura_PrintfToBfr(szTemp, "%S", 256, true, dvs_wszRenderMarkerPointName);
                uMarkerHash = Asura_GetHashID(szTemp);
            }

            DebugRenderMarkerPoints(uMarkerHash);
        }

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












// match: 0x00B730C0
void Asura_Animation::PlaySound(const int iSoundID, const Asura_Hierarchy_Anim &xAnimation, const Asura_Vector_3 &xPosition, unsigned int uSoundMarkerFlags) const
{
    const Asura_Hierarchy_Sound *pxSoundProp = GetSoundPropertiesFromAnimSoundID(iSoundID);


    if (!pxSoundProp)
    {

        pxSoundProp = xAnimation.GetSoundPropertiesFromAnimSoundID(iSoundID);
    }

    if (pxSoundProp)
    {
        unsigned int uSoundEvent = pxSoundProp->m_uSoundEvent;

        if (pxSoundProp->m_uAltSoundEvent)
        {
            if (s_xAltSoundCallback.IsValid())
            {

                if (s_xAltSoundCallback.Execute(GetParentEntityGUID()))
                {
                    uSoundEvent = pxSoundProp->m_uAltSoundEvent;
                }
            }
        }

        if (uSoundEvent)
        {
            const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEvent);
            if (pxEvent)
            {
                if (pxEvent->IsEndlessPlayback())
                {


                    ASURA_ASSERTF(0, "Sound event %s used by animation %s is looping.\nThe sound marker must be set up as looping for such sound events to be used.", pxEvent->GetName(), xAnimation.Name.GetString());




                }

                else if (uSoundMarkerFlags & 9)
                {


                    Asura_Animation_SoundInstance *pxInstance = Asura_Animation_System::AllocateSoundInstance();
                    if (pxInstance)
                    {

                        pxInstance->m_iAnimSoundID = iSoundID;
                        pxInstance->m_uEventHash = uSoundEvent;
                        pxInstance->m_uAnimHash = xAnimation.GetHashID();
                        pxInstance->m_pxNext = m_pxFirstSoundInstance;
                        pxInstance->m_bFollowSkin = (uSoundMarkerFlags & 1) ? true : false;
                        pxInstance->m_bStopIfAnimStops = (uSoundMarkerFlags & 8) ? true : false;
                        m_pxFirstSoundInstance = pxInstance;

                        Asura_Sound_Event_System::PlayEvent(pxEvent, &pxInstance->m_iHandle, &xPosition, 1.0f, GetParentEntityGUID(), 1.0f);
                    }

                }
                else {
                    Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, &xPosition, 1.0f, GetParentEntityGUID(), 1.0f);
                }
            }
        }



        if (pxSoundProp->m_uDialogueEvent)
        {
            PlayDialogue(iSoundID, xAnimation, pxSoundProp->m_uDialogueEvent, uSoundMarkerFlags);
        }



        unsigned int uSoundHash = pxSoundProp->m_uSoundHash;
        if (uSoundHash)
        {

            ASURA_ASSERT(false, "Animations should use sound events for audio. If this is a legitimate reason for \t\t\t\t\t\t\t\t playing sounds in this way please tell Tom Young because this code will be removed soon");
            int xSoundHandle = Asura_Audio_System::CreateVoice(uSoundHash, false, false, 0);
            Asura_Audio_Voice *pxVoice = Asura_Audio_System::GetVoice(xSoundHandle);

            ASURA_ASSERT(pxVoice, "Failed to create audio voice");
            if (pxVoice)
            {
                pxVoice->SetVolume(pxSoundProp->m_fVolume);
                pxVoice->SetRadii(pxSoundProp->m_fInnerRadius, pxSoundProp->m_fOuterRadius);
                pxVoice->SetPitch(pxSoundProp->m_fPitch);
                pxVoice->SetPos(xPosition);
                pxVoice->Start();
            }
        }
    }
}



// match: 0x00B73630
void Asura_Animation::PlaySoundsForLastFrame() const
{


    for (Asura_Animation_SoundInstance *pxInstance = m_pxFirstSoundInstance; pxInstance; pxInstance = pxInstance->m_pxNext)
    {
        pxInstance->m_bUpdatedThisFrame = false;
    }


    if (m_apxSkins[0])
    {
        if (GetRootControllerGroup().IsActive())
        {
            Asura_Animation_ControllerData::ControllerAnimationContainer::ConstIterator xIt = m_xControllerData.m_xControllerAnimationContainer.BeginIteration();
            while (!xIt.IsDone())
            {
                PlaySoundsForLastFrame_Traverse(xIt.GetKey(), xIt.GetData());
                xIt.Next();
            }
        }
    }


    if (m_pxFirstSoundInstance)
    {

        Asura_Vector_3 xBoneZeroPosition;
        if (!GetBoneLocation(0, &xBoneZeroPosition, NULL, true))
        {

            xBoneZeroPosition = GetPosition();
        }

        Asura_Animation_SoundInstance **ppxInstance = &m_pxFirstSoundInstance;

        while (*ppxInstance)
        {
            Asura_Animation_SoundInstance *pxInstance = *ppxInstance;
            bool bDelete = false;


            Asura_Vector_3 xSoundPosition = xBoneZeroPosition;
            if (pxInstance->m_uMarkerPosHash)
            {
                GetCachedMarkerLocationFromHash(pxInstance->m_uMarkerPosHash, &xSoundPosition, NULL, true, -1);
            }

            if (pxInstance->m_bStopIfAnimStops)
            {

                bool bFoundAnim = false;
                if (GetRootControllerGroup().IsActive())
                {
                    for (Asura_Animation_ControllerData::ControllerAnimationContainer::ConstIterator xIt = m_xControllerData.m_xControllerAnimationContainer.BeginIteration();
                         !xIt.IsDone(); xIt.Next())
                    {
                        const Asura_AnimationController_Animation *pxControllerAnimation = xIt.GetData();



                        if (pxControllerAnimation && pxControllerAnimation->IsActive() && pxControllerAnimation->IsPlaying() && pxControllerAnimation->GetAnimationHash() == pxInstance->m_uAnimHash)
                        {
                            bFoundAnim = true;
                            break;
                        }
                    }
                }
                if (!bFoundAnim)
                {
                    bDelete = true;
                }
            }


            if (!bDelete)
            {
                if (pxInstance->m_bDialogue)
                {

                    if (pxInstance->m_iHandle == -1)
                    {

                        const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_System::FindEvent(pxInstance->m_uEventHash);
                        if (pxEvent)
                        {

                            Asura_Dialogue_System::PlayEvent(pxEvent, xSoundPosition, GetParentEntityGUID(), &pxInstance->m_iHandle);

                            if (pxInstance->m_iHandle == -1)
                            {

                                bDelete = true;
                            }

                        }
                        else {
                            bDelete = true;
                        } }

                    else if (Asura_Dialogue_System::IsPlaying(pxInstance->m_iHandle))
                    {

                        Asura_Dialogue_System::UpdatePosition(pxInstance->m_iHandle, xSoundPosition);

                    }
                    else
                    {
                        bDelete = true;
                    } }




                else if (pxInstance->m_bLoopedSound)
                {
                    if (pxInstance->m_bUpdatedThisFrame)
                    {

                        if (pxInstance->m_iHandle != -1)
                        {
                            if (!Asura_Sound_Event_System::IsPlaying(pxInstance->m_iHandle))
                            {

                                Asura_Sound_Event_System::Stop(pxInstance->m_iHandle, -1.0f, true);
                            }
                        }

                        if (pxInstance->m_iHandle == -1)
                        {

                            if (pxInstance->m_uEventHash)
                            {
                                const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(pxInstance->m_uEventHash);
                                if (pxEvent)
                                {
                                    Asura_Sound_Event_System::PlayEvent(pxEvent, &pxInstance->m_iHandle, &xSoundPosition, 1.0f, GetParentEntityGUID(), 1.0f);
                                }
                            }

                        }
                        else
                        {
                            Asura_Sound_Event_System::UpdatePosition(pxInstance->m_iHandle, xSoundPosition);
                        }

                    }
                    else
                    {
                        bDelete = true;
                    }

                }
                else
                {

                    if (Asura_Sound_Event_System::IsPlaying(pxInstance->m_iHandle))
                    {
                        if (pxInstance->m_bFollowSkin)
                        {
                            Asura_Sound_Event_System::UpdatePosition(pxInstance->m_iHandle, xSoundPosition);
                        }

                    }
                    else {
                        Asura_Sound_Event_System::Stop(pxInstance->m_iHandle, -1.0f, true);
                    }

                    if (pxInstance->m_iHandle == -1)
                    {

                        bDelete = true;
                    }
                }
            }


            if (bDelete)
            {
                *ppxInstance = pxInstance->m_pxNext;

                pxInstance->StopSound();
                Asura_Animation_System::DeallocateSoundInstance(pxInstance);

            }
            else {
                ppxInstance = &pxInstance->m_pxNext;
            }
        }
    }



    const Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;

    while (pxAttachment)
    {
        const Asura_Animation *pxAnim = pxAttachment->GetAttachedAnimation();
        if (pxAnim)
        {
            pxAnim->PlaySoundsForLastFrame();
        }


        pxAttachment = pxAttachment->m_pxNextAttachment; }

}
// match: 0x00B73DD0
void Asura_Animation::PlayLoopedSound(int iAnimSoundID, const Asura_Hierarchy_Anim &xAnimation, unsigned int uSoundMarkerFlags) const
{
    unsigned int uAnimHash = xAnimation.GetHashID();


    for (Asura_Animation_SoundInstance *pxInstance = m_pxFirstSoundInstance; pxInstance; pxInstance = pxInstance->m_pxNext)
    {
        if (pxInstance->m_iAnimSoundID == iAnimSoundID)
        {
            if (!pxInstance->m_bUpdatedThisFrame && uAnimHash != pxInstance->m_uAnimHash && pxInstance->m_bLoopedSound)
            {


                const Asura_Hierarchy_Sound *pxSoundProp = GetSoundPropertiesFromAnimSoundID(iAnimSoundID, xAnimation);

                if (pxSoundProp)
                {

                    if (pxSoundProp->m_uDialogueEvent)
                    {

                        PlayDialogue(iAnimSoundID, xAnimation, pxSoundProp->m_uDialogueEvent, uSoundMarkerFlags);
                        return;
                    }


                    unsigned int uSoundEvent = pxSoundProp->m_uSoundEvent;

                    if (pxSoundProp->m_uAltSoundEvent)
                    {
                        if (s_xAltSoundCallback.IsValid())
                        {

                            if (s_xAltSoundCallback.Execute(GetParentEntityGUID()))
                            {
                                uSoundEvent = pxSoundProp->m_uAltSoundEvent;
                            }
                        }
                    }
                    if (uSoundEvent != pxInstance->m_uEventHash)
                    {

                        Asura_Sound_Event_System::Stop(pxInstance->m_iHandle, -1.0f, true);
                        pxInstance->m_uEventHash = uSoundEvent;
                    }

                }
                else
                {
                    Asura_Sound_Event_System::Stop(pxInstance->m_iHandle, -1.0f, true);
                    pxInstance->m_uEventHash = 0;
                }
                pxInstance->m_uAnimHash = uAnimHash;
            }


            pxInstance->m_bUpdatedThisFrame = true;
            return;
        }
    }

    const Asura_Hierarchy_Sound *pxSoundProp = GetSoundPropertiesFromAnimSoundID(iAnimSoundID, xAnimation);
    if (pxSoundProp)
    {

        if (pxSoundProp->m_uDialogueEvent)
        {

            PlayDialogue(iAnimSoundID, xAnimation, pxSoundProp->m_uDialogueEvent, uSoundMarkerFlags);
            return;
        }




        Asura_Animation_SoundInstance *pxInstance = Asura_Animation_System::AllocateSoundInstance();
        if (pxInstance)
        {

            pxInstance->m_iAnimSoundID = iAnimSoundID;
            pxInstance->m_uEventHash = pxSoundProp ? pxSoundProp->m_uSoundEvent : 0;
            pxInstance->m_uAnimHash = uAnimHash;
            pxInstance->m_bUpdatedThisFrame = true;
            pxInstance->m_bLoopedSound = true;
            pxInstance->m_bStopIfAnimStops = (uSoundMarkerFlags & 8) ? true : false;
            pxInstance->m_pxNext = m_pxFirstSoundInstance;
            m_pxFirstSoundInstance = pxInstance;
        }
    }
}

// match: 0x00B74110
void Asura_Animation::PlayDialogue(int iAnimSoundID, const Asura_Hierarchy_Anim &xAnimation, unsigned int uDialogueEvent, unsigned int uSoundMarkerFlags) const
{
    unsigned int uAnimHash = xAnimation.GetHashID();


    for (Asura_Animation_SoundInstance *pxInstance = m_pxFirstSoundInstance; pxInstance; pxInstance = pxInstance->m_pxNext)
    {
        if (pxInstance->m_iAnimSoundID == iAnimSoundID)
        {


            if (!pxInstance->m_bDialogue)
            {
                pxInstance->StopSound();
                pxInstance->m_uEventHash = uDialogueEvent;
                pxInstance->m_uAnimHash = uAnimHash;
                pxInstance->m_bDialogue = true;
            }

            pxInstance->m_bUpdatedThisFrame = true;
            return;
        }
    }



    Asura_Animation_SoundInstance *pxInstance = Asura_Animation_System::AllocateSoundInstance();
    if (pxInstance)
    {

        pxInstance->m_iAnimSoundID = iAnimSoundID;
        pxInstance->m_uEventHash = uDialogueEvent;
        pxInstance->m_uAnimHash = uAnimHash;
        pxInstance->m_bUpdatedThisFrame = true;
        pxInstance->m_bDialogue = true;
        pxInstance->m_bStopIfAnimStops = (uSoundMarkerFlags & 8) ? true : false;
        pxInstance->m_pxNext = m_pxFirstSoundInstance;
        m_pxFirstSoundInstance = pxInstance;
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

// match: 0x00B74340
void Asura_Animation::UpdateTimers(float fTime, bool bIgnoreTimerFrameStamp)
{


    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender())
    {
        Asura_CPUProfile_Renderer::SetName(32, "Entity Render - Update Timers"); Asura_CPUProfile_Renderer::StartProfile(32);
    }


    if (fTime == -1.0f)
    {
        fTime = Asura_Timers::GetGameTimeSlice();
    }
    ASURA_ASSERT(fTime>=0, "");



    if (bIgnoreTimerFrameStamp || Asura_Timers::GetFrameNumber() != m_uFrameNumberStamp)
    {













        ASURA_ASSERTF(!m_xControllerData.m_pxRootControllerGroup || !m_xControllerData.m_pxRootControllerGroup->GetTweenStore().IsBlendError(), "Entity %d has blend errors. Please try reproducing this in Tools for a full error log.", GetParentEntityGUID());


        m_uFrameNumberStamp = Asura_Timers::GetFrameNumber();

        m_xTextureAnimController.UpdateTimer(fTime);

        m_xControllerData.UpdateTimers(this, fTime, bIgnoreTimerFrameStamp);


        for (BoneDataModifierCollection::Iterator xIterator = m_xUpdateTimersList.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
        {
            Asura_Animation_BoneDataModifier *pxModifier = xIterator.GetData();

            if (pxModifier)
            {
                pxModifier->UpdateTimers(fTime);
            }
        }
    }


    Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;

    while (pxAttachment)
    {
        Asura_AnimationAttachment *pxNextAttachment = pxAttachment->m_pxNextAttachment;

        pxAttachment->Update(fTime, bIgnoreTimerFrameStamp);

        if (pxAttachment->NeedsDeleting())
        {
            pxAttachment->UnlinkAttachment(true);
        }


        pxAttachment = pxNextAttachment;
    }


    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender())
    {
        Asura_CPUProfile_Renderer::StopProfile(32);
    }

}
// match: 0x00B747A0
bool Asura_Animation::GetMarkerLocation(int iMarkerIndex, int iSkinIndex, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix, bool bWorldSpace) const
{
    ASURA_ASSERT(iSkinIndex >= 0 && iSkinIndex < ASURA_ANIMATION_SKIN_COUNT, "");
    if (!m_apxSkins[iSkinIndex]) return false;
    ASURA_ASSERT(iMarkerIndex >= 0 && iMarkerIndex < m_apxSkins[iSkinIndex]->NumberOfMarkerPoints, "");



    if (iMarkerIndex < 0 || iMarkerIndex >= m_apxSkins[iSkinIndex]->NumberOfMarkerPoints)
    {
        return false;
    }


    Asura_Hierarchy_Marker_Point *pxMarker = &m_apxSkins[iSkinIndex]->MarkerPoint[iMarkerIndex];
    unsigned int uMarkerHash = pxMarker->uNameHash;

    m_xMarkerPointData.UpdateMarkerPoint(this, uMarkerHash);
    return m_xMarkerPointData.GetMarkerLocation(uMarkerHash, pxOutputPosition, pxOutputMatrix, this, bWorldSpace);
}
// match: 0x00B74970
bool Asura_Animation::GetMarkerLocationFromHash(unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix, bool bWorldSpace, int iAttachID) const
{
    if (!m_apxSkins[0]) return false;

    m_xControllerData.UpdateBones(this, Asura_Animation_ControllerData::ASURA_ANIMATION_USE_NORMAL_LOD);


    int iMarkerIndex = -1;
    if (iAttachID == -1)
    {
        for (int iSkinIndex = 0; iSkinIndex < ASURA_ANIMATION_SKIN_COUNT; iSkinIndex++)
        {
            if (m_apxSkins[iSkinIndex] && m_apxSkins[iSkinIndex]->GetMarkerPointIndex(uMarkerHash, iMarkerIndex))
            {
                return GetMarkerLocation(iMarkerIndex, iSkinIndex, pxOutputPosition, pxOutputMatrix, bWorldSpace);
            }
        }
    }


    Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;
    while (pxAttachment)
    {

        if (iAttachID == -1 || pxAttachment->GetID() == iAttachID)
        {
            Asura_Animation *pxChildAnimation = pxAttachment->GetAttachedAnimation();
            if (pxChildAnimation)
            {

                Asura_Vector_3 xMarkerPos;
                Asura_Matrix_3x3 xMarkerMat;
                if (pxChildAnimation->GetMarkerLocationFromHash(uMarkerHash, &xMarkerPos, &xMarkerMat, false, -1))
                {
                    Asura_Vector_3 xParentMarkerPos;
                    Asura_Matrix_3x3 xParentMarkerMat;
                    if (pxAttachment->GetParentRelativePosition(&xParentMarkerPos, &xParentMarkerMat))
                    {
                        if (pxOutputPosition)
                        {
                            *pxOutputPosition = xMarkerPos * xParentMarkerMat + xParentMarkerPos;
                        }
                        if (pxOutputMatrix)
                        {
                            *pxOutputMatrix = xParentMarkerMat * xMarkerMat;
                        }


                        if (bWorldSpace)
                        {
                            if (pxOutputPosition)
                            {

                                *pxOutputPosition = m_xOrientQuat.RotateVector(*pxOutputPosition);

                                *pxOutputPosition += m_xPosition;
                            }
                            if (pxOutputMatrix)
                            {

                                *pxOutputMatrix = m_xOrientation * *pxOutputMatrix;
                            }
                        }
                        return true;
                    }
                }
            }
        }


        pxAttachment = pxAttachment->m_pxNextAttachment;
    }


    return false;
}







// match: 0x00B75290
bool Asura_Animation::GetCachedMarkerLocationFromHash(unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix, bool bWorldSpace, int iAttachID) const
{
    if (!m_apxSkins[0]) return false;

    if (iAttachID == -1)
    {
        if (m_xMarkerPointData.GetMarkerLocation(uMarkerHash, pxOutputPosition, pxOutputMatrix, this, bWorldSpace))
        {
            return true;
        }
    }


    Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;
    while (pxAttachment)
    {

        if (iAttachID == -1 || pxAttachment->GetID() == iAttachID)
        {
            Asura_Animation *pxChildAnimation = pxAttachment->GetAttachedAnimation();
            if (pxChildAnimation)
            {

                Asura_Vector_3 xMarkerPos;
                Asura_Matrix_3x3 xMarkerMat;
                if (pxChildAnimation->GetCachedMarkerLocationFromHash(uMarkerHash, &xMarkerPos, &xMarkerMat, false, -1))
                {
                    Asura_Vector_3 xParentMarkerPos;
                    Asura_Matrix_3x3 xParentMarkerMat;
                    if (pxAttachment->GetParentRelativePosition(&xParentMarkerPos, &xParentMarkerMat))
                    {
                        if (pxOutputPosition)
                        {
                            *pxOutputPosition = xMarkerPos * xParentMarkerMat + xParentMarkerPos;
                        }
                        if (pxOutputMatrix)
                        {
                            *pxOutputMatrix = xParentMarkerMat * xMarkerMat;
                        }


                        if (bWorldSpace)
                        {
                            if (pxOutputPosition)
                            {

                                *pxOutputPosition = m_xOrientQuat.RotateVector(*pxOutputPosition);

                                *pxOutputPosition += m_xPosition;
                            }
                            if (pxOutputMatrix)
                            {

                                *pxOutputMatrix = m_xOrientation * *pxOutputMatrix;
                            }
                        }
                        return true;
                    }
                }
            }
        }


        pxAttachment = pxAttachment->m_pxNextAttachment;
    }


    return false;
}
// match: 0x00B755D0
bool Asura_Animation::GetMarkerVelocityFromHash(unsigned int uMarkerHash, Asura_Vector_3 &xOutputVelocity, bool bWorldSpace, int iAttachID) const
{
    Asura_Vector_3 xCurrentMarkerPos = Asura_Maths::ZeroVector3;
    if (!GetMarkerLocationFromHash(uMarkerHash, &xCurrentMarkerPos, NULL, bWorldSpace, iAttachID))
    {
        return false;
    }

    m_xControllerData.UpdateBones(this, Asura_Animation_ControllerData::ASURA_ANIMATION_USE_NORMAL_LOD);

    Asura_Matrix_3x3 xOrient;
    GetOrientQuat().ToMatrix(xOrient);

    const float fTimeStep = Asura_Physics_System::GetTimeStep();


    Asura_Vector_3 xNewMarkerPos = xCurrentMarkerPos;


    xOutputVelocity.Zero();

    Asura_Vector_3 xUpdatePos = GetPosition();
    if (GetVelocity(&xOutputVelocity))
    {
        if (bWorldSpace)
        {
            xOutputVelocity = xOutputVelocity * xOrient;
        }

        xUpdatePos += xOutputVelocity * fTimeStep;
    }


    Asura_Animation *pxCopy = new Asura_Animation(GetSkinHashID(0));
    pxCopy->Copy(this, true, true, true);
    pxCopy->InvalidateBonesUpdateFrameStamp();
    pxCopy->SetPositionAndOrientation(xUpdatePos, xOrient);
    pxCopy->Update(fTimeStep, true);
    pxCopy->GetMarkerLocationFromHash(uMarkerHash, &xNewMarkerPos, NULL, bWorldSpace, iAttachID);
    delete pxCopy;


    xOutputVelocity = (xNewMarkerPos - xCurrentMarkerPos) / fTimeStep;





    return true;
}


// match: 0x00B75C40
bool Asura_Animation::GetBoneLocation(int iBoneIndex, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix, bool bWorldSpace) const
{
    if (!m_apxSkins[0]) return false;
    ASURA_ASSERT(iBoneIndex >= 0, "Invalid bone requested");
    ASURA_ASSERT(m_apxSkins[0]->NumberOfBones > iBoneIndex, "Invalid bone requested");

    if (iBoneIndex < 0 || iBoneIndex >= m_apxSkins[0]->NumberOfBones)
    {
        return false; }

    const Asura_Hierarchy_Tween *pxTweenStore = GetTweenStore();
    if (!pxTweenStore->IsPositionDataValid())
    {
        return false;
    }

    Asura_Vector_3 xPosition;
    Asura_Quat xQuat;

    pxTweenStore->GetBoneData(iBoneIndex).GetPosition(xPosition);
    pxTweenStore->GetBoneData(iBoneIndex).GetOrientation(xQuat);

    if (!pxTweenStore->IsPositionDataInWorldspace())
    {

        while (iBoneIndex > 0)
        {
            Asura_Vector_3 xBonePos;
            Asura_Quat xBoneOri;

            iBoneIndex = m_apxSkins[0]->ParentBone[iBoneIndex];

            pxTweenStore->GetBoneData(iBoneIndex).GetPosition(xBonePos);
            pxTweenStore->GetBoneData(iBoneIndex).GetOrientation(xBoneOri);

            xPosition = xBoneOri.RotateVector(xPosition);
            xPosition += xBonePos;
            xQuat = xBoneOri * xQuat;
        }
    }

    if (pxOutputPosition)
    {
        *pxOutputPosition = xPosition;
    }

    if (pxOutputMatrix)
    {
        xQuat.ToMatrix(*pxOutputMatrix);
    }


    if (bWorldSpace && !pxTweenStore->IsPositionDataInWorldspace())
    {
        if (pxOutputPosition)
        {

            *pxOutputPosition = m_xOrientQuat.RotateVector(*pxOutputPosition);

            *pxOutputPosition += m_xPosition;
        }
        if (pxOutputMatrix)
        {

            *pxOutputMatrix = m_xOrientation * *pxOutputMatrix;
        }
    }

    else if (!bWorldSpace && pxTweenStore->IsPositionDataInWorldspace())
    {
        if (pxOutputPosition)
        {

            *pxOutputPosition -= m_xPosition;

            *pxOutputPosition = m_xOrientation.ApplyTranspose(*pxOutputPosition);
        }
        if (pxOutputMatrix)
        {

            Asura_Matrix_3x3 xOri = m_xOrientation;
            xOri.Transpose();
            *pxOutputMatrix = xOri * *pxOutputMatrix;
        }
    }

    return true;
}

// match: 0x00B76910
const Asura_Bounding_Box *Asura_Animation::GetBoneBB(int iBoneIdx) const
{





    if (!m_apxSkins[0]) return NULL;

    if (m_uSkinCount == 1)
    {

        const Asura_Bounding_Box *pxBB = NULL;
        if (m_apxSkins[0]->SectionData && m_apxSkins[0]->SectionData[iBoneIdx].m_pxLOSMesh)
        {
            pxBB = &m_apxSkins[0]->SectionData[iBoneIdx].m_pxLOSMesh->GetBoundingBox(); }

        else if (m_apxSkins[0]->m_pxSectionBoundingBoxData && m_apxSkins[0]->m_pxSectionBoundingBoxData[iBoneIdx].m_uValid)
        {
            pxBB = &m_apxSkins[0]->m_pxSectionBoundingBoxData[iBoneIdx].m_xBB;
        }

        return pxBB;
    } else {
        return m_pxMergedSectionBB[iBoneIdx].MinX < m_pxMergedSectionBB[iBoneIdx].MaxX ? &m_pxMergedSectionBB[iBoneIdx] : NULL;
    }
}
// match: 0x00B76A70
const Asura_Bounding_Box *Asura_Animation::GetManualBoneBB(int iBoneIdx) const
{
    if (!m_apxSkins[0]) return NULL;




    if (m_uSkinCount == 1)
    {
        const Asura_Bounding_Box *pxBB = NULL;
        if (m_apxSkins[0]->m_pxSectionBoundingBoxData[iBoneIdx].m_uValid)
        {
            pxBB = &m_apxSkins[0]->m_pxSectionBoundingBoxData[iBoneIdx].m_xBB;
        }

        return pxBB;
    } else {
        static Asura_Bounding_Box xBB;
        xBB.Reset();
        for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; i++)
        {
            if (m_apxSkins[i] && iBoneIdx < m_apxSkins[i]->NumberOfBones && m_apxSkins[i]->m_pxSectionBoundingBoxData[iBoneIdx].m_uValid)
            {
                xBB.Set(m_apxSkins[i]->m_pxSectionBoundingBoxData[iBoneIdx].m_xBB);
            }
        }
        return xBB.MaxX > xBB.MinX ? &xBB : NULL;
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
// match: 0x00B770C0
void Asura_Animation::AddToUpdateTimersList(Asura_Animation_BoneDataModifier *pxModifier)
{
    if (pxModifier)
    {
        BoneDataModifierCollection::Iterator xBeginning = m_xUpdateTimersList.GetBegin();
        BoneDataModifierCollection::Iterator xEnd = m_xUpdateTimersList.GetEnd();
        BoneDataModifierCollection::Iterator xIterator = Asura_CollectionHelper_Algorithms::LowerBound(xBeginning, xEnd, pxModifier);


        m_xUpdateTimersList.Insert(xIterator, pxModifier);
    }
}
// match: 0x00B771E0
void Asura_Animation::AddToUpdateBoneDataList(Asura_Animation_BoneDataModifier *pxModifier)
{
    if (pxModifier)
    {
        BoneDataModifierCollection::Iterator xBeginning = m_xUpdateBoneDataList.GetBegin();
        BoneDataModifierCollection::Iterator xEnd = m_xUpdateBoneDataList.GetEnd();
        BoneDataModifierCollection::Iterator xIterator = Asura_CollectionHelper_Algorithms::LowerBound(xBeginning, xEnd, pxModifier);


        m_xUpdateBoneDataList.Insert(xIterator, pxModifier);
    }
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







// match: 0x00B777A0
void Asura_Animation::UpdateBoneWorkspace(const Asura_Hierarchy_Tween &xTweenStore, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation) const
{
    ASURA_ASSERT(xTweenStore.HasBoneData(), "no bone data");
    if (!xTweenStore.HasBoneData())
    {
        return;
    }

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender())
    {
        Asura_CPUProfile_Renderer::SetName(33, "Entity Render - Update Bone Workspace"); Asura_CPUProfile_Renderer::StartProfile(33);
    }

    for (int i = 0; i < m_apxSkins[0]->NumberOfBones; i++)
    {
        const Asura_Hierarchy_TweenStore_BoneData &xBoneData = xTweenStore.GetBoneData(i);

        if (xTweenStore.IsPositionDataInWorldspace())
        {
            xBoneData.GetPosition(g_xBonePositionWorkspace[i]);
            xBoneData.GetOrientation(g_xBoneOrientationWorkspace[i]);

        }
        else {
            Asura_Matrix_3x3 xBoneOri;
            Asura_Vector_3 xBonePos;

            xBoneData.GetPosition(xBonePos);
            xBoneData.GetOrientation(xBoneOri);

            if (i == 0)
            {

                g_xBonePositionWorkspace[0] = xBonePos * xOrientation + xPosition;
                g_xBoneOrientationWorkspace[0] = xOrientation * xBoneOri;

            }
            else
            {
                int iParentIndex = m_apxSkins[0]->ParentBone[i];
                ASURA_ASSERT(iParentIndex >= 0 && iParentIndex < i, "");

                g_xBonePositionWorkspace[i] = xBonePos * g_xBoneOrientationWorkspace[iParentIndex] + g_xBonePositionWorkspace[iParentIndex];
                g_xBoneOrientationWorkspace[i] = g_xBoneOrientationWorkspace[iParentIndex] * xBoneOri;
            }
        }
    }

    if (Asura_CPUProfile_Renderer::IsDetailedEntityRender())
    {
        Asura_CPUProfile_Renderer::StopProfile(33);
    }

}









// match: 0x00B77C00
int Asura_Animation::GetClosestBone(const Asura_Vector_3 &vPosition)
{
    int iClosestIndex = -1;
    float fClosestDistance = 0.0f;

    const Asura_Hierarchy_Tween *pxTweenStore = GetTweenStore();
    if (pxTweenStore)
    {
        Asura_Matrix_3x3 xOrientation;
        Asura_Quat xOrientationQuat = GetOrientQuat();
        xOrientationQuat.ToMatrix(xOrientation);

        Asura_Vector_3 xPosition = GetPosition();

        Asura_Vector_3 xaBonePositionWorkspace[128];
        Asura_Matrix_3x3 xaBoneOrientationWorkspace[128];

        int iNumBones = m_apxSkins[0]->NumberOfBones;
        for (int i = 0; i < iNumBones; i++)
        {
            const Asura_Hierarchy_TweenStore_BoneData &xBoneData = pxTweenStore->GetBoneData(i);


            if (pxTweenStore->IsPositionDataInWorldspace())
            {
                xBoneData.GetPosition(xaBonePositionWorkspace[i]);
                xBoneData.GetOrientation(xaBoneOrientationWorkspace[i]);

            }
            else {
                Asura_Matrix_3x3 xBoneOri;
                Asura_Vector_3 xBonePos;

                xBoneData.GetOrientation(xBoneOri);
                xBoneData.GetPosition(xBonePos);

                if (i == 0)
                {

                    xaBonePositionWorkspace[0] = xBonePos * xOrientation + xPosition;
                    xaBoneOrientationWorkspace[0] = xOrientation * xBoneOri;

                }
                else
                {
                    int iParentIndex = m_apxSkins[0]->ParentBone[i];
                    ASURA_ASSERT(iParentIndex >= 0 && iParentIndex < i, "");

                    xaBonePositionWorkspace[i] = xBonePos * xaBoneOrientationWorkspace[iParentIndex] + xaBonePositionWorkspace[iParentIndex];
                    xaBoneOrientationWorkspace[i] = xaBoneOrientationWorkspace[iParentIndex] * xBoneOri;
                }
            }


            Asura_Vector_3 xVec = xaBonePositionWorkspace[i] - vPosition;
            float fSquaredMag = xVec.MagnitudeSquared();
            if (fClosestDistance > fSquaredMag || iClosestIndex == -1)
            {
                fClosestDistance = fSquaredMag;
                iClosestIndex = i;
            }
        }
    }

    return iClosestIndex;
}



















// match: 0x00B781F0
bool Asura_Animation::LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput)
{
    if (!m_apxSkins[0])
    {
        return false;
    }














    ASURA_ASSERTF(m_apxSkins[0]->m_pxSectionBoundingBoxData, "no bounding box data for skin '%s'", m_apxSkins[0]->Name.GetString());
    if (!m_apxSkins[0]->m_pxSectionBoundingBoxData) return false;






    const Asura_Hierarchy_Tween *pxTweenStore = GetTweenStore();


    SetPositionAndOrientation(xPosition, xOrient);

    if (pxInput->GetUpdateAnimationBoneData())
    {
        m_xControllerData.UpdateBones(this, Asura_Animation_ControllerData::ASURA_ANIMATION_USE_NORMAL_LOD); }

    m_xBoundsData.UpdateCoarseBoundingSphere(this);
    float fDistance;
    bool bLOSHit = false;








    ASURA_ASSERT(m_xBoundsData.GetCoarseBoundingSphereRadius() >= 0.f, "Bounding sphere uninitialised?");




    if (Asura_Maths::RayIntersectsSphere(pxInput->m_xOrigin, pxInput->m_xDirection, m_xBoundsData.GetBoundingSphereCentre(), m_xBoundsData.GetCoarseBoundingSphereRadius(), &fDistance))
    {
        if (pxInput->m_bBoundingSphereOnly)
        {
            if (pxOutput->m_fDistanceToIntersection > fDistance)
            {

                pxOutput->m_iHitBoneID = -1;
                pxOutput->m_iHitAttachmentID = -1;
                Asura_Vector_3 xSphereHitPosition = pxInput->m_xOrigin + pxInput->m_xDirection * fDistance;
                pxOutput->m_xNormal = xSphereHitPosition - m_xBoundsData.GetBoundingSphereCentre();
                pxOutput->m_xNormal.Normalise();
                pxOutput->m_fDistanceToIntersection = fDistance;
                pxOutput->m_usPolyFlags = 0;

                pxOutput->m_uMaterialResponseHashID = 0;

                bLOSHit = true;
            }

        }
        else {
            UpdateBoneWorkspace(*pxTweenStore, xPosition, xOrient);

            for (int iSkinIndex = 0; iSkinIndex < ASURA_ANIMATION_SKIN_COUNT; iSkinIndex++)
            {
                if (m_apxSkins[iSkinIndex])
                {
                    for (int i = 0; i < m_apxSkins[0]->NumberOfBones; i++)
                    {
                        if (m_xIgnoreBoneForLOSFlags[i])
                        {
                            continue; }


                        if (m_apxSkins[iSkinIndex]->SectionData && m_apxSkins[iSkinIndex]->SectionData[i].m_pxLOSMesh)
                        {
                            if (m_apxSkins[iSkinIndex]->SectionData[i].m_pxLOSMesh->LOSTest(g_xBonePositionWorkspace[i], g_xBoneOrientationWorkspace[i], pxInput, pxOutput))
                            {


                                pxOutput->m_iHitBoneID = i;
                                pxOutput->m_iHitAttachmentID = -1;
                                bLOSHit = true;
                            }

                        }

                        else if (m_apxSkins[iSkinIndex]->m_pxSectionBoundingBoxData[i].m_uValid)
                        {

                            Asura_Vector_3 xAlpha = pxInput->m_xOrigin;
                            Asura_Vector_3 xBeta = pxInput->m_xDirection;
                            xAlpha -= g_xBonePositionWorkspace[i];

                            Asura_Matrix_3x3 xMat = g_xBoneOrientationWorkspace[i];
                            xMat.Transpose();

                            xAlpha = xAlpha * xMat;
                            xBeta = xBeta * xMat;

                            Asura_Vector_3 xTempNormal;
                            float fTempDist;
                            bool bStartedInside;
                            bool bIntersects;

                            if (pxInput->m_bUseBoneScale)
                            {

                                Asura_Bounding_Box xBoundingBox = m_apxSkins[iSkinIndex]->m_pxSectionBoundingBoxData[i].m_xBB;

                                xBoundingBox.Scale(pxInput->m_xBoneScale);

                                bIntersects = Asura_Maths::RayIntersectsBoundingBox(xAlpha, xBeta, xBoundingBox, &fTempDist, NULL, &bStartedInside, &xTempNormal);

                            }
                            else
                            {
                                const Asura_Bounding_Box &xBoundingBox = m_apxSkins[iSkinIndex]->m_pxSectionBoundingBoxData[i].m_xBB;

                                bIntersects = Asura_Maths::RayIntersectsBoundingBox(xAlpha, xBeta, xBoundingBox, &fTempDist, NULL, &bStartedInside, &xTempNormal);
                            }

                            if (bIntersects)
                            {
                                if (pxOutput->m_fDistanceToIntersection > fTempDist)
                                {

                                    pxOutput->m_iHitBoneID = i;
                                    pxOutput->m_iHitAttachmentID = -1;
                                    pxOutput->m_fDistanceToIntersection = fTempDist;
                                    pxOutput->m_xNormal = xTempNormal * g_xBoneOrientationWorkspace[i];

                                    pxOutput->m_uMaterialResponseHashID = 0;

                                    pxOutput->m_usPolyFlags = 0;
                                    pxOutput->m_bStartedInside = bStartedInside;
                                    bLOSHit = true;
                                }
                            }
                        }

                    }
                }
            }
        }
    }




    Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;
    while (pxAttachment)
    {
        if (pxAttachment->CanBeTestedForLOS())
        {

            Asura_Vector_3 xWorldPosition;
            Asura_Matrix_3x3 xWorldOrientation;

            if (pxAttachment->GetWorldRelativePosition(&xWorldPosition, &xWorldOrientation))
            {

                bool bHitAttachment = pxAttachment->LOSTest(xWorldPosition, xWorldOrientation, pxInput, pxOutput);
                if (bHitAttachment)
                {


                    pxOutput->m_iHitBoneID = pxAttachment->GetBoneID();






                    if (pxOutput->m_iHitAttachmentID == -1)
                    {
                        pxOutput->m_iHitAttachmentID = pxAttachment->GetID();
                    }
                    bLOSHit = true;
                }
            }
        }


        pxAttachment = pxAttachment->m_pxNextAttachment;
    }



    return bLOSHit;
}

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

    if (!bSetAttachments) return;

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

    if (!bPropogateToAttachments) return;

    for (Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment; pxAttachment != NULL; pxAttachment = pxAttachment->m_pxNextAttachment) {

        pxAttachment->SetRGB(fR, fG, fB, bPropogateToAttachments);
    }

}
// match: 0x00B79160
void Asura_Animation::UpdateAttachmentLocations() const
{
    if (!m_apxSkins[0]) return;
    if (!m_pxFirstAttachment) return;

    const Asura_Hierarchy_Tween *pxTweenStore = GetTweenStore();
    if (!pxTweenStore->IsPositionDataValid()) return;

    Asura_Hierarchy_Bone_RestFrame axBoneWorkspace[128];

    const Asura_Hierarchy_Bone_RestFrame *pxBoneData = axBoneWorkspace;
    if (pxTweenStore->IsPositionDataInWorldspace())
    {
        for (int i = 0; i < m_apxSkins[0]->NumberOfBones; i++)
        {
            const Asura_Hierarchy_TweenStore_BoneData &xBoneData = pxTweenStore->GetBoneData(i);

            xBoneData.GetPosition(axBoneWorkspace[i].Position);
            xBoneData.GetOrientation(axBoneWorkspace[i].Quat);
        }

    }
    else {
        for (int i = 0; i < m_apxSkins[0]->NumberOfBones; i++)
        {
            const Asura_Hierarchy_TweenStore_BoneData &xBoneData = pxTweenStore->GetBoneData(i);

            if (i == 0)
            {

                xBoneData.GetPosition(axBoneWorkspace[i].Position);
                xBoneData.GetOrientation(axBoneWorkspace[i].Quat);

            }
            else {
                Asura_Quat xBoneOri;


                int iParentIndex = m_apxSkins[0]->ParentBone[i];
                ASURA_ASSERT(iParentIndex >= 0 && iParentIndex < i, "");

                xBoneData.GetPosition(axBoneWorkspace[i].Position);
                xBoneData.GetOrientation(xBoneOri);
                axBoneWorkspace[i].Position = axBoneWorkspace[iParentIndex].Quat.RotateVector(axBoneWorkspace[i].Position);
                axBoneWorkspace[i].Position += axBoneWorkspace[iParentIndex].Position;

                axBoneWorkspace[i].Quat = axBoneWorkspace[iParentIndex].Quat * xBoneOri;
            }
        }
    }


    const Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;
    while (pxAttachment)
    {
        pxAttachment->UpdateCachedPosition(pxBoneData, m_apxSkins[pxAttachment->GetMarkerPointSkinIndex()], pxTweenStore->IsPositionDataInWorldspace());
        pxAttachment = pxAttachment->m_pxNextAttachment;
    }
}

// match: 0x00B79690
void Asura_Animation::UpdateLighting(unsigned int uRenderFlags) const
{

    if (m_pxParent)
    {
        m_pxParent->UpdateLighting(uRenderFlags);
        return;
    }

    if (uRenderFlags & 0x4000000)
    {
        Asura_GI_Solution::s_xSHForCurrentRender.Zero();

        Asura_GI_Solution::s_xSHForCurrentRender.m_afRedCoefficients[0] = m_xRGBA.m_fR;
        Asura_GI_Solution::s_xSHForCurrentRender.m_afGreenCoefficients[0] = m_xRGBA.m_fG;
        Asura_GI_Solution::s_xSHForCurrentRender.m_afBlueCoefficients[0] = m_xRGBA.m_fB;

        Asura_GI_Solution::s_xStaticSHForCurrentRender.Zero();
        Asura_GI_Solution::s_xStaticSHForCurrentRender.m_afRedCoefficients[0] = m_xRGBA.m_fR;
        Asura_GI_Solution::s_xStaticSHForCurrentRender.m_afGreenCoefficients[0] = m_xRGBA.m_fG;
        Asura_GI_Solution::s_xStaticSHForCurrentRender.m_afBlueCoefficients[0] = m_xRGBA.m_fB;

        Asura_GI_Solution::s_xDynamicSHForCurrentRender.Zero();
        return;
    }

    if (!m_apxSkins[0]) return;

    const Asura_Hierarchy_Tween *pxTweenStore = GetTweenStore();
    if (!pxTweenStore->IsPositionDataValid()) return;



    Asura_Vector_3 xLightingPos;
    if (!(uRenderFlags & 0x400000))
    {
        Asura_Bounding_Box xBB = m_apxSkins[0]->GetBB();
        for (int i = 1; i < ASURA_ANIMATION_SKIN_COUNT; i++)
        {
            if (m_apxSkins[i])
            {
                xBB.Set(m_apxSkins[i]->GetBB());
            }
        }
        xLightingPos = xBB.CalculateCentre();

        Asura_Vector_3 xBone0Pos;
        pxTweenStore->GetBoneData(0).GetPosition(xBone0Pos);


        if (pxTweenStore->IsPositionDataInWorldspace())
        {
            xLightingPos += xBone0Pos;

        }
        else {
            xBone0Pos = m_xOrientQuat.RotateVector(xBone0Pos);
            xBone0Pos += m_xPosition;
            xLightingPos += xBone0Pos;
        }


        Asura_Vector_3 xPosition = m_apxSkins[0]->m_pxBoneRestPoseTransforms->GetTranslation();
        xLightingPos -= xPosition;





    }
    else {
        xLightingPos = m_xPosition;
    }

    UpdateLighting(xLightingPos);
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


























































































































// match: 0x00B79E10
bool Asura_Animation::GetBoneRelativePositionAndOrientation(const Asura_Vector_3 &xObjectSpacePos, const Asura_Quat &xObjectSpaceOri, int iBoneID, Asura_Vector_3 &xBoneRelativePos, Asura_Quat &xBoneRelativeOri) const
{

    const Asura_Hierarchy_Skin *pxSkin = GetSkin(0);

    if (pxSkin)
    {
        if (iBoneID < 0 || iBoneID >= pxSkin->NumberOfBones)
        {
            ASURA_ASSERT(false, "Invalid bone ID");
            return false;
        }

    }
    else {
        ASURA_ASSERT(false, "No Skin");
        return false;
    }



    const Asura_Hierarchy_Tween *pxTweenStore = GetTweenStore();
    if (!pxTweenStore || !pxTweenStore->IsPositionDataValid()) return false;

    if (pxTweenStore->IsPositionDataInWorldspace())
    {
        const Asura_Hierarchy_TweenStore_BoneData &xBoneData = pxTweenStore->GetBoneData(iBoneID);
        Asura_Quat xWorldSpaceOrientation;
        Asura_Vector_3 xWorldSpacePosition;

        xBoneData.GetOrientation(xWorldSpaceOrientation);
        xBoneData.GetPosition(xWorldSpacePosition);


        Asura_Quat xCurrentInverseOri = m_xOrientQuat;
        xCurrentInverseOri.Invert();


        Asura_Vector_3 xObjectSpacePosition = xCurrentInverseOri.RotateVector(xWorldSpacePosition - m_xPosition);
        Asura_Quat xObjectSpaceOrientation = xCurrentInverseOri * xWorldSpaceOrientation;


        Asura_Quat xObjectSpaceInverseOrientation = xObjectSpaceOrientation;
        xObjectSpaceInverseOrientation.Invert();


        xBoneRelativePos = xObjectSpaceInverseOrientation.RotateVector(xObjectSpacePos - xObjectSpacePosition);
        xBoneRelativeOri = xObjectSpaceInverseOrientation * xObjectSpaceOri;

    }
    else {
        Asura_Vector_3 xPosition(0.0f, 0.0f, 0.0f);


        Asura_Quat xQuat(0.0f, 0.0f, 0.0f, 1.0f);


        int iBoneIndex = iBoneID;
        while (iBoneIndex >= 0)
        {
            const Asura_Hierarchy_TweenStore_BoneData &xBoneData = pxTweenStore->GetBoneData(iBoneIndex);
            Asura_Quat xBoneOri;
            Asura_Vector_3 xBonePos;

            xBoneData.GetOrientation(xBoneOri);
            xBoneData.GetPosition(xBonePos);


            xPosition = xBoneOri.RotateVector(xPosition);

            xPosition -= xBonePos;

            xQuat = xBoneOri * xQuat;


            if (iBoneIndex == 0) { break; }

            iBoneIndex = pxSkin->ParentBone[iBoneIndex];
        }




        xQuat.x = -xQuat.x;
        xQuat.y = -xQuat.y;
        xQuat.z = -xQuat.z;


        xBoneRelativePos = xObjectSpacePos + xPosition;


        xBoneRelativePos = xQuat.RotateVector(xBoneRelativePos);


        xBoneRelativeOri = xQuat * xObjectSpaceOri;
    }

    return true;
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



// match: 0x00B7B010
void Asura_Animation::PrintDebugInfo(unsigned int &uCol, unsigned int &uRow, const bool bRenderControllerInfo, const char *szLogfile) const {
    float fAlpha = 1.0f;

    Asura_Primitive_Render::SetRenderParams(0.0f, 0xA9FE0D4F, false);


    const Asura_Hierarchy_Skin *pxSkin = GetSkin(0);
    if (pxSkin)
    {

        Asura_Vector_2 xRenderPos(uCol * Asura_Primitive_Render::GetDebugFontWidth(), uRow++ * Asura_Primitive_Render::GetDebugFontHeight());
        xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();

        Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFFF0000, "%s", pxSkin->GetName());


    }
    else
    {
        Asura_Vector_2 xRenderPos(uCol * Asura_Primitive_Render::GetDebugFontWidth(), uRow++ * Asura_Primitive_Render::GetDebugFontHeight());
        xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();

        Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, 0xFFFF0000, "<missing skin>");
    }


    uCol += 2;
    if (bRenderControllerInfo)
    {
        m_xControllerData.GetRootControllerGroup().PrintDebugInfo(uRow, uCol, fAlpha, NULL, szLogfile);
    }
    uCol -= 2;
    uRow++;

    const Asura_AnimationAttachment *pxAttach = GetFirstAttachment();
    while (pxAttach)
    {
        const Asura_Animation *pxAnim = pxAttach->GetAttachedAnimation();
        if (pxAnim)
        {
            pxAnim->PrintDebugInfo(uCol, uRow, bRenderControllerInfo, szLogfile);
            uRow++;

        }
        else
        {
            float fScaledAlpha = fAlpha * 0.9f + 0.1f;
            Asura_RGBA xFadedColour(0xFFBBBBBB);

            Asura_RGBA xColour(0xFFFF0000);
            xColour *= fScaledAlpha;
            xColour += xFadedColour * (1.0f - fScaledAlpha);
            xColour.m_fA = 1.0f;

            Asura_Vector_2 xRenderPos(uCol * Asura_Primitive_Render::GetDebugFontWidth(), uRow++ * Asura_Primitive_Render::GetDebugFontHeight());
            xRenderPos.y -= Asura_Animation_System::GetDebugInfoScreenOffset() * Asura_Viewport::GetHeight();

            Asura_Primitive_Render::DrawTextScreenAbs(xRenderPos, xColour.ToUIntARGB(false), "<not a skin>");
        }


        pxAttach = pxAttach->GetNextAttachment();
    }
}




// match: 0x00B7BF50
void Asura_Animation::DebugRenderMarkerPoints(unsigned int uMarkerHash)
{
    ASURA_ASSERT(Asura_Primitive_Render::IsActive(), "Marker point rendering requires the primitive renderer to be active.");

    Asura_Vector_3 xRenderPos;
    Asura_Matrix_3x3 xRenderOri;

    Asura_Primitive_Render::SetRenderParams(0.0f, 0x29CD5321, true);

    if (uMarkerHash)
    {
        if (GetMarkerLocationFromHash(uMarkerHash, &xRenderPos, &xRenderOri, true, -1))
        {
            Asura_Primitive_Render::DrawAxisWorld(xRenderPos, xRenderOri, 0.25f, 1.0f);
        }

    }
    else
    {
        for (unsigned int uSkin = 0; uSkin < m_uSkinCount; uSkin++)
        {
            const Asura_Hierarchy_Skin *pxSkin = GetSkin(uSkin);
            if (!pxSkin) { continue; }

            for (int iMarker = 0; iMarker < pxSkin->NumberOfMarkerPoints; iMarker++)
            {
                if (GetMarkerLocation(iMarker, uSkin, &xRenderPos, &xRenderOri, true))
                {
                    Asura_Primitive_Render::DrawAxisWorld(xRenderPos, xRenderOri, 0.25f, 1.0f);
                }
            }
        }


        Asura_AnimationAttachment *pxAttachment = m_pxFirstAttachment;
        while (pxAttachment)
        {
            pxAttachment->DebugRenderMarkerPoints();
            pxAttachment = pxAttachment->GetNextAttachment();
        }
    }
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



// match: 0x00B7C7E0
bool Asura_AnimationFromPose_RootPosAndOriFunctor_ActorRagdollToFloor::CalculatePosAndOri(Asura_Vector_3 &xPos, Asura_Quat &xOri, const Asura_Hierarchy_Tween &xPose, const Asura_Animation &xParentAnim) const
{
    if (xPose.IsPositionDataInWorldspace())
    {

        Asura_Vector_3 xZeroBonePosition;
        xPose.GetBoneData(0).GetPosition(xZeroBonePosition);
        Asura_Quat xZeroBoneQuat;
        xPose.GetBoneData(0).GetOrientation(xZeroBoneQuat);


        Asura_Vector_3 xYAxis(0.0f, 1.0f, 0.0f);

        Asura_Vector_3 xYRelative = xZeroBoneQuat.RotateVector(xYAxis);

        xYRelative.SetY(0.0f);
        xYRelative.Normalise();

        if (m_bOrientToRootBoneUp)
        {
            xYRelative = -xYRelative;
        }

        if (m_bReverseOriWhenFaceDown)
        {
            Asura_Vector_3 xXAxis(1.0f, 0.0f, 0.0f);
            Asura_Vector_3 xXRelative = xZeroBoneQuat.RotateVector(xXAxis);
            if (xXRelative * xYAxis > 0.0f)
            {

                xYRelative = -xYRelative;
            }
        }

        Asura_Matrix_3x3 xMat;

        Asura_Maths::OrientationFromNormalAndDirection(xMat, -Asura_Vector_3(Asura_Physics_System::GetGravityDirection()), xYRelative);
        xOri.FromMatrix(xMat);


        xPos = xZeroBonePosition;



        Asura_LOS_InputData xInput(xZeroBonePosition, Asura_Vector_3(Asura_Physics_System::GetGravityDirection()), 0, m_fMaxDistanceToFloor);
        const Asura_LOS_OutputData *const pxOutput = Asura_LOS::TestAgainstEnvironment(&xInput);

        if (pxOutput && pxOutput->m_bHitEnvironment)
        {
            const float fOffset = pxOutput->m_fDistanceToIntersection;

            xPos += Asura_Vector_3(Asura_Physics_System::GetGravityDirection()) * fOffset;
        }

        return true;

    }
    else
    {
        return false; }

}









































































































































































































































































