#include "Cutscene/Asura_Cutscene_Actor.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_Attachment.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Cutscene/Asura_Cutscene_Track.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Physics/Asura_Physics_Object.h"
#include "Entity/ActorController/Asura_ClientEntity_ActorController.h"
#include "Entity/ActorController/Asura_ServerEntity_ActorController.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Camera/Asura_Camera.h"
#include "Debugging/Asura_Assert.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler_Cutscene.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "FacialAnimation/Asura_FacialAnimation_System.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Core/Maths/Asura_Interpolator.h"
#include "Rendering/Asura_Render.h"










// guess: defined in this unit; the PDB lists both constants once, in the order of the units that first use them, between those of Asura_Cutscene_Attachment.cpp and Asura_Cutscene.cpp
static const unsigned int g_uPrimaryAnimationPriority = 0x8000;
static const unsigned int g_uSecondaryAnimationPriority = 0;














// match: 0x00D2BF70
Asura_Cutscene_Actor::Asura_Cutscene_Actor(Asura_Cutscene *pxCutscene, int iType)
{
    Cutscene = pxCutscene;
    Type = iType;
    NumberOfTracks = 0;
    Tracks = NULL;
    m_uGuid = ASURA_GUID_UNREGISTERED;
    m_uGuidToReplace = ASURA_GUID_UNREGISTERED;
    m_bAttached = false;
    m_uActorFlags = 0;
    CurrentTrack = 0;
    m_fTrackTimer = 0.0f;
    m_bTryToHideEntityAgain = false;
    m_pxDynamicObject = NULL;



}

// match: 0x00D2C720
Asura_Cutscene_Actor::~Asura_Cutscene_Actor() {
    int i;
    for (i = 0; i < NumberOfTracks; ++i)
    {
        delete Tracks[i];
    }
    delete[] Tracks;
    Tracks = NULL;

    if (m_pxDynamicObject != NULL)
    {
        Asura_Physics_Object::Destroy(m_pxDynamicObject);
        m_pxDynamicObject = NULL;
    }
}

















































// match: 0x00D2C870
Asura_Cutscene_Actor *Asura_Cutscene_Actor::AllocateActor(int iActorType, bool bServer, Asura_Cutscene *pxCutscene)
{
    Asura_Cutscene_Actor *pxActor = Project_AllocateActor(iActorType, bServer, pxCutscene);
    if (pxActor == NULL)
    {
        switch (iActorType)
        {
        case ACAT_Camera:
            if (bServer)
            {
                ASURA_ASSERT(false, "server cutscenes not supported");
            }
            else
            {
                pxActor = new Asura_ClientCutscene_Actor_Camera(pxCutscene);
            }
            break;

        case ACAT_CameraTarget:
            pxActor = new Asura_Cutscene_Actor_CameraTarget(pxCutscene, ACAT_CameraTarget);
            break;

        case ACAT_Hierarchy:
            if (bServer)
            {
                ASURA_ASSERT(false, "server cutscenes not supported");
            }
            else
            {
                pxActor = new Asura_ClientCutscene_Actor_Hierarchy(pxCutscene, ACAT_Hierarchy);
            }
            break;

        default:
            ASURA_ASSERT(0, "Unknown actor type");
        }
    }


    return pxActor;
}

// match: 0x00D2CEF0
void Asura_Cutscene_Actor::Initialise()
{
    CurrentTrack = 0;
    Orientation.Identity();
    Position.x = Position.y = Position.z = -LargeFloat;
    m_bAttached = false;



    m_fTrackTimer = 0.0f;

    HideEntityToReplace(true);
}
// match: 0x00D2CFD0
void Asura_Cutscene_Actor::Finish()
{
    HideEntityToReplace(false);


    if (m_pxDynamicObject != NULL)
    {
        Asura_Physics_Object::Destroy(m_pxDynamicObject);
        m_pxDynamicObject = NULL;
    }

}
// match: 0x00D2D060
void Asura_Cutscene_Actor::Update(float fFrameTime)
{
    if (m_bTryToHideEntityAgain)
    {
        HideEntityToReplace(true);
    }

    if (NumberOfTracks == 0) return;

    if (!(m_uActorFlags & 1))
    {
        SetTrackTime(m_fTrackTimer + fFrameTime);
    }

    Asura_Cutscene_Track *pxTrack = Tracks[CurrentTrack];
    Asura_Cutscene_Track *pxNextTrack = (CurrentTrack + 1 < NumberOfTracks) ? Tracks[CurrentTrack + 1] : NULL;



    if (!m_bAttached)
    {
        pxTrack->GetPositionFromTime(m_fTrackTimer, &Position, pxNextTrack);
    }


    if (IsCollisionsEnabled())
    {
        if (m_pxDynamicObject == NULL)
        {
            m_pxDynamicObject = Asura_Physics_Object::Create(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
            if (!SetCollisionObject())
            {

                ASURA_ASSERT(false, "Could not set collision object for cutscene actor");
                Asura_Physics_Object::Destroy(m_pxDynamicObject);
                m_pxDynamicObject = NULL;
            }
        }

        if (m_pxDynamicObject != NULL)
        {
            m_pxDynamicObject->TeleportTo(Position);
            m_pxDynamicObject->SetOrientation(Orientation, false);
        }
    }

}
// match: 0x00D2D320
void Asura_Cutscene_Actor::SetTrackTime(float fTime)
{
    if (m_fTrackTimer > fTime) CurrentTrack = 0;

    m_fTrackTimer = fTime;


    while (CurrentTrack + 1 < NumberOfTracks && m_fTrackTimer >= Tracks[CurrentTrack + 1]->PointArrivalTimes[0])
    {
        ++CurrentTrack;
    }
}
// match: 0x00D2D3E0
void Asura_Cutscene_Actor::UpdateOrientation()
{
    ASURA_ASSERT(NumberOfTracks, "");
    if (NumberOfTracks == 0) return;

    Asura_Cutscene_Track *pxTrack = Tracks[CurrentTrack];
    Asura_Cutscene_Track *pxNextTrack = (CurrentTrack + 1 < NumberOfTracks) ? Tracks[CurrentTrack + 1] : NULL;




    pxTrack->GetOrientationFromTime(m_fTrackTimer, &Orientation, pxNextTrack);



















}
// match: 0x00D2D520
float Asura_Cutscene_Actor::GetLastPointTime() const
{
    if (NumberOfTracks == 0) return 0.0f;

    return Tracks[NumberOfTracks - 1]->GetEndTime();
}
// match: 0x00D2D590
bool Asura_Cutscene_Actor::GetCoarseBoundingBox(Asura_Bounding_Box &xAABB)
{
    xAABB.SetToPoint(Position);
    return true;
}








// match: 0x00D2D5F0
bool Asura_Cutscene_Actor::LoadAnimFile(const Asura_String &xAnimName, Asura_String &xAnimFileName)
{
    if (xAnimName.GetLength() == 0) return false;

    if (!Asura_Animation_System::GetAnim(xAnimName.GetString()))
    {

        if (!xAnimFileName.IsBlank())
        {
            return LoadAsuraFile(xAnimFileName.GetString());
        }
        return false;
    }

    return true;
}






















// match: 0x00D2D6A0
void Asura_Cutscene_Actor::SetExternalTrackControl(bool bSet)
{
    if (bSet)
        m_uActorFlags |= 1;
    else
        m_uActorFlags &= ~1;
}

// match: 0x00D2D710
void Asura_Cutscene_Actor::SetCollisions(bool bSet)
{
    ASURA_ASSERT(!bSet || IsCollisionsSupported(), "Trying to enable collisions on an actor type that does not support them!");
    if (bSet)
        m_uActorFlags |= 2;
    else
        m_uActorFlags &= ~2;
}

// match: 0x00D2D810
void Asura_Cutscene_Actor::HideEntityToReplace(bool bHide)
{
    m_bTryToHideEntityAgain = false;
    if (m_uGuidToReplace == ASURA_GUID_UNREGISTERED) return;












    if (Cutscene->PlaysOnServer)
    {
        Asura_ServerEntity_PhysicalObject *pxEntity = Asura_ServerEntity_PhysicalObject::FindEntity(m_uGuidToReplace);
        if (pxEntity != NULL)
        {
            pxEntity->HideForCutscene(bHide);
        }
        else
        {

            Asura_ServerEntity_ActorController *pxController = Asura_ServerEntity_ActorController::FindEntity(m_uGuidToReplace);
            if (pxController != NULL)
            {
                Asura_ServerEntity_PhysicalObject *pxPuppet = Asura_ServerEntity_PhysicalObject::FindEntity(pxController->GetPuppetGuid());
                if (pxPuppet != NULL)
                {
                    pxPuppet->HideForCutscene(bHide);
                }
            }
        }
    }
    else
    {
        bool bSucceeded = false;
        Asura_ClientEntity_PhysicalObject *pxEntity = Asura_ClientEntity_PhysicalObject::FindEntity(m_uGuidToReplace);
        if (pxEntity != NULL)
        {
            pxEntity->HideForCutscene(bHide);
            bSucceeded = true;
        }
        else
        {

            Asura_ClientEntity_ActorController *pxController = Asura_ClientEntity_ActorController::FindEntity(m_uGuidToReplace);
            if (pxController != NULL)
            {
                Asura_ClientEntity_PhysicalObject *pxPuppet = Asura_ClientEntity_PhysicalObject::FindEntity(pxController->GetPuppetGuid());
                if (pxPuppet != NULL)
                {
                    pxPuppet->HideForCutscene(bHide);
                    bSucceeded = true;
                }
            }
        }

        if (!bSucceeded && bHide)
        {


            m_bTryToHideEntityAgain = true;
        }
    }

}







// match: 0x00D2DB80
Asura_Cutscene_Actor_Hierarchy::Asura_Cutscene_Actor_Hierarchy(Asura_Cutscene *pxCutscene, Asura_Cutscene_Actor_Type eActorType) : Asura_Cutscene_Actor(pxCutscene, eActorType)
{
    for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; ++i)
    {
        m_aiSkinID[i] = -1;
    }
    AnimID = -1;
    m_iAnimationFlags = 0;
    m_fAnimationDelay = 0.0f;
    m_uHierarchyFlags = 0;

    m_iNumberOfAttachments = 0;
    m_ppxAttachments = NULL;

    m_uIKTemplateID = 0;


    m_uFaceID = 0;



    m_bIgnoreAnimMovement = false;
    m_bScaleAnimDurationWithSpeed = true;

    m_pxCollisionObject = NULL;

}
// match: 0x00D2DE40
Asura_Cutscene_Actor_Hierarchy::~Asura_Cutscene_Actor_Hierarchy()
{
    for (int i = 0; i < m_iNumberOfAttachments; ++i)
    {
        delete m_ppxAttachments[i];
    }
    delete[] m_ppxAttachments;
    m_ppxAttachments = NULL;

    if (m_pxCollisionObject != NULL) delete m_pxCollisionObject;

}



































































































// match: 0x00D2DFE0
void Asura_Cutscene_Actor_Hierarchy::Initialise()
{
    Asura_Cutscene_Actor::Initialise();

    if (NumberOfTracks != 0)
    {

        Asura_Cutscene_Track *pxTrack = Tracks[CurrentTrack];
        Asura_Cutscene_Track *pxNextTrack = (CurrentTrack + 1 < NumberOfTracks) ? Tracks[CurrentTrack + 1] : NULL;


        pxTrack->GetPositionFromTime(0.0f, &Position, pxNextTrack);
        pxTrack->GetOrientationFromTime(0.0f, &Orientation, pxNextTrack);
    }

    m_bIgnoreAnimMovement = false;
    m_bScaleAnimDurationWithSpeed = true;

    if (m_uHierarchyFlags & 2)
    {
        m_uHierarchyFlags |= 8;
    }
    else
    {
        m_uHierarchyFlags &= ~8;
    }












}
// match: 0x00D2E140
void Asura_Cutscene_Actor_Hierarchy::Finish()
{
    if (m_pxCollisionObject != NULL)
    {
        delete m_pxCollisionObject;
        m_pxCollisionObject = NULL;
    }


    Asura_Cutscene_Actor::Finish();




}
// match: 0x00D2E210
void Asura_Cutscene_Actor_Hierarchy::Update(float frameTime)
{
    if (NumberOfTracks == 0) return;
    Asura_Cutscene_Actor::Update(frameTime);

    if (!m_bAttached)
    {
        UpdateOrientation();
    }







    Asura_Animation *pxAnim = GetAnimation();
    if (pxAnim != NULL && !m_bIgnoreAnimMovement)
    {
        Asura_Vector_3 xOffset;
        Asura_Quat xMoveQuat;
        UpdateAnimTimers();
        if (pxAnim->GetMovementOffset(&xOffset, &xMoveQuat))
        {
            if (Tracks[CurrentTrack]->GetSpeedFromTime(m_fTrackTimer) == 0.0f)
            {
                Asura_Matrix_3x3 xMoveMat;
                xMoveQuat.ToMatrix(xMoveMat);



                Position += xOffset * Orientation;
                Orientation = Orientation * xMoveMat;
            }
        }
    }

    if (pxAnim != NULL)
    {

        for (int i = 0; i < m_iNumberOfAttachments; ++i)
        {
            m_ppxAttachments[i]->InvalidateBonesUpdateFrameStamp();
        }
    }

    if (pxAnim != NULL && m_iNumberOfAttachments != 0)
    {


        UpdateAnimTimers();
    }

    if (pxAnim != NULL)
    {

        Asura_Vector_3 xRenderPos(Position);
        if (Cutscene->IsSkyboxCutscene())
        {
            xRenderPos += *Asura_Camera::GetPosition();
        }
        pxAnim->SetPositionAndOrientation(xRenderPos, Orientation);
    }


    for (int i = 0; i < m_iNumberOfAttachments; ++i)
    {
        m_ppxAttachments[i]->Update(frameTime);
    }
}
// match: 0x00D2E640
bool Asura_Cutscene_Actor_Hierarchy::GetCoarseBoundingBox(Asura_Bounding_Box &xAABB)
{
    Asura_Animation *pxAnimation = GetAnimation();

    if (pxAnimation == NULL)
    {
        return Asura_Cutscene_Actor::GetCoarseBoundingBox(xAABB);
    }
    else
    {
        pxAnimation->GetCoarseBoundingBox(xAABB);
        return true;
    }
}
// match: 0x00D2E6E0
void Asura_Cutscene_Actor_Hierarchy::PreDestructionCleanup()
{
    Asura_Cutscene_Actor::PreDestructionCleanup();

    ASURA_ASSERT(Cutscene, "");

    if (AnimID != -1)
    {
        Cutscene->AnimationNames.RemoveName(AnimID);
        Cutscene->AnimationFileNames.RemoveName(AnimID);
        AnimID = -1;
    }

    for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; ++i)
    {
        if (m_aiSkinID[i] != -1)
        {
            Cutscene->SkinNames.RemoveName(m_aiSkinID[i]);
            Cutscene->SkinFileNames.RemoveName(m_aiSkinID[i]);
            m_aiSkinID[i] = -1;
        }
    }

    for (int i = 0; i < m_iNumberOfAttachments; ++i)
    {
        m_ppxAttachments[i]->PreDestructionCleanup();
    }

}
// match: 0x00D2EA60
void Asura_Cutscene_Actor_Hierarchy::LoadFiles()
{







    for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; ++i)
    {
        if (m_aiSkinID[i] == -1) continue;
        const Asura_String &SkinName = Cutscene->SkinNames.GetName(m_aiSkinID[i]);
        if (SkinName.GetLength() == 0) continue;

        if (!Asura_Animation_System::GetSkin(SkinName.GetString()))
        {

            Asura_String &SkinFileName = Cutscene->SkinFileNames.GetName(m_aiSkinID[i]);
            if (!SkinFileName.IsBlank())
            {
                LoadAsuraFile(SkinFileName.GetString());
            }
            else
            {



                char filename[200];
                Asura_PrintfToBfr(filename, "Characters\\%s\\%s.asr", sizeof(filename), true, SkinName.GetString(), SkinName.GetString());
                if (!LoadAsuraFile(filename))
                {

                    Asura_PrintfToBfr(filename, "Characters\\%s\\%s.skin", sizeof(filename), true, SkinName.GetString(), SkinName.GetString());
                    if (!LoadAsuraFile(filename) && Cutscene->CutsceneDirectory.GetLength() != 0)
                    {

                        Asura_PrintfToBfr(filename, "%s\\%s.asr", sizeof(filename), true, Cutscene->CutsceneDirectory.GetString(), SkinName.GetString());
                        LoadAsuraFile(filename);
                    }
                }

                if (Asura_Animation_System::GetSkin(SkinName.GetString()))
                {

                    SkinFileName = filename;
                }
            }
        }
    }

    if (AnimID == -1) return;
    Asura_String &InitialAnimationName = Cutscene->AnimationNames.GetName(AnimID);
    Asura_String &AnimationFileName = Cutscene->AnimationFileNames.GetName(AnimID);
    LoadAnimFile(InitialAnimationName, AnimationFileName);

}
// match: 0x00D2EE90
bool Asura_Cutscene_Actor_Hierarchy::LoadAnimFile(const Asura_String &animName, Asura_String &animFileName)
{
    if (animName.GetLength() == 0) return false;

    if (!Asura_Cutscene_Actor::LoadAnimFile(animName, animFileName))
    {
        const Asura_String &SkinName = Cutscene->SkinNames.GetName(m_aiSkinID[0]);
        if (SkinName.GetLength() == 0) return false;



        char filename[200];
        Asura_PrintfToBfr(filename, "Characters\\%s\\Anims\\%s.asr", sizeof(filename), true, SkinName.GetString(), animName.GetString());
        if (!LoadAsuraFile(filename))

        {
            Asura_PrintfToBfr(filename, "Characters\\%s\\Anims\\%s.anim", sizeof(filename), true, SkinName.GetString(), animName.GetString());
            if (!LoadAsuraFile(filename) && Cutscene->CutsceneDirectory.GetLength() != 0)

            {
                Asura_PrintfToBfr(filename, "%s\\%s.asr", sizeof(filename), true, Cutscene->CutsceneDirectory.GetString(), animName.GetString());
                LoadAsuraFile(filename);
            }
        }

        if (Asura_Animation_System::GetAnim(animName.GetString()))

        {
            animFileName = filename;
            return true;
        }
        return false;
    }
    return true;
}
// match: 0x00D2F0F0
const char *Asura_Cutscene_Actor_Hierarchy::GetSkinName() const
{
    if (m_aiSkinID[0] == -1) return NULL;
    const Asura_String &xSkinName = Cutscene->SkinNames.GetName(m_aiSkinID[0]);
    return xSkinName.IsBlank() ? NULL : xSkinName.GetString();
}
// match: 0x00D2F1A0
void Asura_Cutscene_Actor_Hierarchy::ActivateAttachment(unsigned int uID, bool bActivate)
{

    for (int i = 0; i < m_iNumberOfAttachments; ++i)
    {
        if (m_ppxAttachments[i]->GetID() == uID)

        {
            m_ppxAttachments[i]->Activate(bActivate);
            break;
        }
    }
}
// match: 0x00D2F2A0
Asura_Cutscene_Attachment *Asura_Cutscene_Actor_Hierarchy::GetAttachmentByID(unsigned int uID)
{

    for (int i = 0; i < m_iNumberOfAttachments; ++i)
    {
        if (m_ppxAttachments[i]->GetID() == uID)

        {
            return m_ppxAttachments[i];
        }
    }

    return NULL;
}
// match: 0x00D2F350
Asura_Cutscene_Attachment *Asura_Cutscene_Actor_Hierarchy::GetAttachmentByIndex(int iIndex)
{
    if (iIndex >= 0 && iIndex < m_iNumberOfAttachments)
    {
        return m_ppxAttachments[iIndex];
    }

    return NULL;
}































































// match: 0x00D2F3C0
bool Asura_Cutscene_Actor_Hierarchy::SetCollisionObject()
{
    ASURA_ASSERT(m_pxDynamicObject, "Was expecting the dynamic object to already exist by this point");
    if (m_pxDynamicObject == NULL) return false;

    if (GetAnimation() && GetAnimation()->GetSkin(0))
    {
        if (GetAnimation()->GetSkin(0)->GetCollisionObject())
        {
            m_pxDynamicObject->SetCollisionObject(GetAnimation()->GetSkin(0)->GetCollisionObject());
        }
        else
        {







            m_pxCollisionObject = new Asura_Collision_Box(GetAnimation()->GetSkin(0)->GetCollisionBB());
            m_pxDynamicObject->SetCollisionObject(m_pxCollisionObject);
        }
        return true;
    }
    return false;
}
// match: 0x00D2F600
void Asura_Cutscene_Actor_Hierarchy::SetHidden(bool bHidden)
{
    if (bHidden)
    {
        m_uHierarchyFlags |= 8;
    }
    else
    {
        m_uHierarchyFlags &= ~8;
    }
}
// match: 0x00D2F680
Asura_Vector_3 Asura_Cutscene_Actor_Hierarchy::GetPositionForDialogue() const
{
    Asura_Animation *pxAnim = GetAnimation();
    if (pxAnim)
    {
        const unsigned int uMouthHash = 0x06343CC7;
        const unsigned int uEyesHash = 0x002FBC62;















        const bool bUseCachedMarkerLocation = false;


        Asura_Vector_3 xPos;


        if (bUseCachedMarkerLocation ? pxAnim->GetCachedMarkerLocationFromHash(uMouthHash, &xPos, NULL, true, -1) : pxAnim->GetMarkerLocationFromHash(uMouthHash, &xPos, NULL, true, -1))
        {
            return xPos;
        }


        if (bUseCachedMarkerLocation ? pxAnim->GetCachedMarkerLocationFromHash(uEyesHash, &xPos, NULL, true, -1) : pxAnim->GetMarkerLocationFromHash(uEyesHash, &xPos, NULL, true, -1))
        {
            return xPos;
        }

        if (pxAnim->GetBoneLocation(0, &xPos, NULL, true))
        {
            return xPos;
        }
    }

    return Position;
}





// data: 0x01B9A8F8
bool Asura_ClientCutscene_Actor_Hierarchy::DontRender;
// match: 0x00D2F880
Asura_ClientCutscene_Actor_Hierarchy::Asura_ClientCutscene_Actor_Hierarchy(Asura_Cutscene *pxCutscene, Asura_Cutscene_Actor_Type eActorType)
    : Asura_Cutscene_Actor_Hierarchy(pxCutscene, eActorType)
{
    m_pxAnimation = NULL;
    m_bNoSoundThisFrame = false;

    m_pxIKSolver = NULL;


    m_pxFaceAnimHandler = NULL;

    m_uAnimationControllerID = 0;
}
// match: 0x00D2FAF0
void Asura_ClientCutscene_Actor_Hierarchy::Initialise()
{
    Asura_Cutscene_Actor_Hierarchy::Initialise();


    if (m_aiSkinID[0] == -1) return;
    const Asura_String &SkinName = Cutscene->SkinNames.GetName(m_aiSkinID[0]);
    if (SkinName.GetLength() == 0) return;


    if (m_pxAnimation == NULL)
    {
        m_pxAnimation = CreateAnimation(SkinName.GetHash());
        ASURA_ASSERT(m_pxAnimation, "");


        for (int i = 1; i < ASURA_ANIMATION_SKIN_COUNT; ++i)
        {
            if (m_aiSkinID[i] == -1) continue;
            const Asura_String &xOtherSkinName = Cutscene->SkinNames.GetName(m_aiSkinID[i]);
            if (xOtherSkinName.IsBlank()) continue;

            m_pxAnimation->SetSkin(xOtherSkinName.GetHash(), i);
        }
    }

    if (m_uIKTemplateID != 0)
    {
        m_pxIKSolver = Asura_Animation_IK_Solver::CreateFromTemplate(m_uIKTemplateID, m_pxAnimation);
        if (m_pxIKSolver != NULL) m_pxAnimation->SetIKSolver(m_pxIKSolver);
    }



    if (m_uFaceID != 0)
    {
        m_pxFaceAnimHandler = new Asura_FacialAnimation_AnimationHandler_Cutscene(this, m_uFaceID);
        Asura_FacialAnimation_System::AddAnimationHandler(m_uGuid, m_pxFaceAnimHandler);
    }




    m_fLastAnimTimer = 0.0f;
    m_bNoSoundThisFrame = false;

    const char *szAnimName = NULL;

    if (AnimID != -1)
    {
        szAnimName = Cutscene->AnimationNames.GetName(AnimID).GetString();
    }



    const int iFlags = 0x10009;

    const unsigned int uAnimHash = Asura_GetHashID(szAnimName);
    if (uAnimHash != 0)
    {
        Asura_AnimationBlend_Tween *pxBlend = new Asura_AnimationBlend_Tween(0.0f, false);
        if (pxBlend) pxBlend->SetWeight(1.0f);

        Asura_AnimationController_Animation *pxController = m_pxAnimation->CreateControllerAnimation(iFlags, g_uPrimaryAnimationPriority, uAnimHash, pxBlend, NULL);
        if (pxController)
        {
            pxController->Play();
            m_uAnimationControllerID = pxController->GetControllerHash();
        }
        else
        {
            delete pxBlend;
        }
    }

    SetIgnoreAnimMovement((m_iAnimationFlags & 0x40000000) ? true : false);
    SetScaleAnimDurationWithSpeed((m_iAnimationFlags & 0x10000000) ? false : true);
}
// match: 0x00D30160
void Asura_ClientCutscene_Actor_Hierarchy::InitialiseAttachments()
{
    for (int i = 0; i < m_iNumberOfAttachments; ++i)
    {
        m_ppxAttachments[i]->Initialise();
    }
}

// match: 0x00D30210
void Asura_ClientCutscene_Actor_Hierarchy::Finish() {
    Asura_Cutscene_Actor_Hierarchy::Finish();

    for (int i = 0; i < m_iNumberOfAttachments; ++i)
    {
        m_ppxAttachments[i]->Finish();
    }


    if (m_pxFaceAnimHandler != NULL)
    {
        Asura_FacialAnimation_System::RemoveAnimationHandler(m_uGuid);
        delete m_pxFaceAnimHandler;
        m_pxFaceAnimHandler = NULL;
    }


    delete m_pxAnimation;
    m_pxAnimation = NULL;


    delete m_pxIKSolver;
    m_pxIKSolver = NULL;


}
// match: 0x00D304B0
void Asura_ClientCutscene_Actor_Hierarchy::UpdateAnimTimers()
{
    if (NumberOfTracks == 0) return;
    if (DontRender) return;
    if (m_pxAnimation == NULL) return;

    ASURA_ASSERT(Cutscene->Timer>=m_fLastAnimTimer, "");
    if (Cutscene->Timer == m_fLastAnimTimer) return;

    if (m_bScaleAnimDurationWithSpeed)
    {

        float fSpeed = Tracks[CurrentTrack]->GetSpeedFromTime(m_fTrackTimer);

        if (fSpeed > 0.0f)
        {
            Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uAnimationControllerID);
            if (pxController)
            {
                pxController->SetDurationFromSpeed(m_pxAnimation->GetSkin(0), fSpeed);
            }
        }
    }

    m_pxAnimation->Update(Cutscene->Timer - m_fLastAnimTimer, true);




    if (Cutscene->Timer - m_fLastAnimTimer > 1.0f)
    {
        m_bNoSoundThisFrame = true;
    }

    m_fLastAnimTimer = Cutscene->Timer;
}
// match: 0x00D30700
void Asura_ClientCutscene_Actor_Hierarchy::SetAlpha(float fAlpha)
{
    if (m_pxAnimation != NULL)
    {
        m_pxAnimation->SetAlpha(fAlpha, true);
    }
}
// match: 0x00D30780
float Asura_ClientCutscene_Actor_Hierarchy::GetAlpha() const
{
    return m_pxAnimation ? m_pxAnimation->GetAlpha() : 1.0f;
}

// match: 0x00D30850
void Asura_ClientCutscene_Actor_Hierarchy::Render()
{

    if (m_bAttached) return;

    if (NumberOfTracks == 0) return;
    if (DontRender) return;
    if (m_pxAnimation == NULL) return;
    ASURA_ASSERT(Cutscene->Timer>=m_fLastAnimTimer, "");


    if (Cutscene->Timer != m_fLastAnimTimer)
    {
        if (m_bScaleAnimDurationWithSpeed)
        {
            float fSpeed = Tracks[CurrentTrack]->GetSpeedFromTime(m_fTrackTimer);

            if (fSpeed > 0.0f)
            {
                Asura_AnimationController_Animation *pxController = m_pxAnimation->GetControllerAnimationFromHash(m_uAnimationControllerID);
                if (pxController)
                {
                    pxController->SetDurationFromSpeed(m_pxAnimation->GetSkin(0), fSpeed);
                }
            }
        }
    }

    unsigned int uRenderFlags = ASURA_HIERARCHY_RENDER_UPDATEBONESALWAYS;
















    if (m_uHierarchyFlags & 1)
    {
        uRenderFlags |= ASURA_HIERARCHY_RENDER_NO_SHADOW;
    }
    if (m_uHierarchyFlags & 0x20)
    {
        uRenderFlags |= ASURA_HIERARCHY_RENDER_NO_CSM_SHADOW;
    }
    if (m_uHierarchyFlags & 8)
    {
        uRenderFlags |= ASURA_HIERARCHY_RENDER_DONTRENDER;
    }
    if (m_uHierarchyFlags & 4)
    {
        uRenderFlags |= ASURA_HIERARCHY_RENDER_FORCE_AMBIENT_COLOUR_ONLY;
    }
    Asura_Vector_3 xRenderPos(Position);
    if (Cutscene->IsSkyboxCutscene())
    {
        xRenderPos += *Asura_Camera::GetPosition();
    }




    if (Cutscene->Timer - m_fLastAnimTimer > 1.0f)
    {
        m_bNoSoundThisFrame = true;
    }




    m_pxAnimation->SetPositionAndOrientation(xRenderPos, Orientation);
    m_pxAnimation->Update(Cutscene->Timer - m_fLastAnimTimer, true);
    m_pxAnimation->Render(uRenderFlags, 0xFFFFFFFF);

    if (!m_bNoSoundThisFrame)
    {
        m_pxAnimation->PlaySoundsForLastFrame();
    }
    m_bNoSoundThisFrame = false;

    m_fLastAnimTimer = Cutscene->Timer;

    for (int i = 0; i < m_iNumberOfAttachments; ++i)
    {
        m_ppxAttachments[i]->Render();
    }

}
// match: 0x00D30C80
void Asura_ClientCutscene_Actor_Hierarchy::SetTexturePriority()
{

    if (m_bAttached) return;

    if (NumberOfTracks == 0) return;
    if (DontRender) return;
    if (m_pxAnimation == NULL) return;


    Asura_Texture_Streaming_System::SetTexturePriority(m_pxAnimation, 1.0f);


    for (int i = 0; i < m_iNumberOfAttachments; ++i)
    {
        m_ppxAttachments[i]->SetTexturePriority();
    }

}
// match: 0x00D30D90
void Asura_ClientCutscene_Actor_Hierarchy::RenderShadow()
{
    if (m_bAttached) return;




    if (DontRender || m_pxAnimation == NULL || (m_uHierarchyFlags & 1) || (m_uHierarchyFlags & 8))
    {
        return;
    }





    m_pxAnimation->RegisterShadow(0);

    for (int i = 0; i < m_iNumberOfAttachments; ++i)
    {
        m_ppxAttachments[i]->RenderShadow();
    }
}
// match: 0x00D30EB0
void Asura_ClientCutscene_Actor_Hierarchy::ChangeAnimation(int iAnimationID, float fTime, int iFlags, float fTweenDuration, float fAnimDelay)
{
    ASURA_ASSERT(Cutscene->Timer>=fTime, "");
    if (m_pxAnimation == NULL) return;

    Asura_String animationName = Cutscene->AnimationNames.GetName(iAnimationID);
    if (animationName.GetLength() == 0) return;

    const int iActualFlags = iFlags | 1 | 8 | 4 | 0x1000000;
    unsigned int uAnimHash = animationName.GetHash();
    Asura_AnimationBlend_Tween *pxBlend = new Asura_AnimationBlend_Tween(fTweenDuration, false);
    if (fTweenDuration == 0.0f && pxBlend) pxBlend->SetWeight(1.0f);
    Asura_AnimationController_Animation *pxController = m_pxAnimation->CreateControllerAnimation(iActualFlags, g_uPrimaryAnimationPriority, uAnimHash, pxBlend, NULL);
    if (pxController)
    {
        pxController->SetTimeDelay(fTime + fAnimDelay - m_fLastAnimTimer);
        pxController->Play();
        m_uAnimationControllerID = pxController->GetControllerHash();
    }


    if (m_pxFaceAnimHandler != NULL)
    {

        const Asura_Hierarchy_Anim *pxAnim = Asura_Animation_System::GetAnimByHash(uAnimHash);
        if (pxAnim && pxAnim->HasFacialAnimation())
        {
            PlayFacialAnimation(uAnimHash, fTime + fAnimDelay, false);
        }
    }


}
// match: 0x00D31220
void Asura_ClientCutscene_Actor_Hierarchy::ChangeAnimation(unsigned int xAnimHashID, float fTime, int iFlags, float fTweenDuration)
{
    ASURA_ASSERT(Cutscene->Timer>=fTime, "");

    const int iActualFlags = iFlags | 1 | 8 | 4 | 0x1000000;
    Asura_AnimationBlend_Tween *pxBlend = new Asura_AnimationBlend_Tween(fTweenDuration, false);
    if (fTweenDuration == 0.0f && pxBlend) pxBlend->SetWeight(1.0f);
    Asura_AnimationController_Animation *pxController = m_pxAnimation->CreateControllerAnimation(iActualFlags, g_uPrimaryAnimationPriority, xAnimHashID, pxBlend, NULL);
    if (pxController)
    {
        pxController->SetTimeDelay(fTime - m_fLastAnimTimer);
        pxController->Play();
        m_uAnimationControllerID = pxController->GetControllerHash();
    }


    if (m_pxFaceAnimHandler != NULL)
    {

        const Asura_Hierarchy_Anim *pxAnim = Asura_Animation_System::GetAnimByHash(xAnimHashID);
        if (pxAnim && pxAnim->HasFacialAnimation())
        {
            PlayFacialAnimation(xAnimHashID, fTime, false);
        }
    }


}
// match: 0x00D31470
void Asura_ClientCutscene_Actor_Hierarchy::PlayAnimationToPos(int iAnimationID, float fTime, float fStartTimer, float fEndTimer, int iFlags, float fTweenDuration, float fAnimDelay)
{
    ASURA_ASSERT(Cutscene->Timer>=fTime, "");
    if (m_pxAnimation == NULL) return;

    Asura_String xAnimationName = Cutscene->AnimationNames.GetName(iAnimationID);
    if (xAnimationName.GetLength() == 0) return;
    unsigned int uAnimHash = xAnimationName.GetHash();


    iFlags |= 1 | 4 | 8 | 0x1000000;
    if (fStartTimer > fEndTimer)
    {




        fStartTimer = 1.0f - fStartTimer;
        fEndTimer = 1.0f - fEndTimer;
        iFlags |= 0x20000;
    }

    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(fTweenDuration, false);
    if (fTweenDuration == 0.0f) pxBlend->SetWeight(1.0f);
    Asura_AnimationController_Animation *pxController = m_pxAnimation->CreateControllerAnimation(iFlags, g_uPrimaryAnimationPriority, uAnimHash, pxBlend, NULL);


    if (pxController)
    {

        pxController->SetParametricTimer(fStartTimer, false);
        if (!(iFlags & 0x10000))
        {
            pxController->SetParametricTargetTime(fEndTimer);
        }

        pxController->SetTimeDelay(fAnimDelay + fTime - m_fLastAnimTimer);
        if (pxController->Play())
        {
            m_uAnimationControllerID = pxController->GetControllerHash();
        }
    }
}
// match: 0x00D31780
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
unsigned int Asura_ClientCutscene_Actor_Hierarchy::PlaySecondaryAnimation(int iAnimationID, float fTime, int iFlags, float fWeight, float fTweenIn, float fTweenOut, bool bAutoRemove, float fAnimDelay) {
    if (m_pxAnimation == NULL) return 0;

    Asura_String xAnimationName = Cutscene->AnimationNames.GetName(iAnimationID);
    if (xAnimationName.IsBlank()) return 0;
    unsigned int uAnimHash = xAnimationName.GetHash();

    iFlags |= 4 | 8;
    if (bAutoRemove)
    {
        iFlags |= 2;
    }

    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Secondary(fWeight, fTweenIn, fTweenOut);
    Asura_AnimationController_Animation *pxNewAnimation = m_pxAnimation->CreateControllerAnimation(iFlags, g_uSecondaryAnimationPriority, uAnimHash, pxBlend, NULL);


    if (pxNewAnimation == NULL)
    {
        return 0;
    }

    else if (pxNewAnimation->GetAnimation() == NULL)
    {
        m_pxAnimation->DestroyController(pxNewAnimation->GetControllerHash());
        return 0;
    }
    else

    {
        pxNewAnimation->SetTimeDelay(fTime + fAnimDelay - m_fLastAnimTimer);
        pxNewAnimation->Play();
        return pxNewAnimation->GetControllerHash();
    }


}
// match: 0x00D31A40
unsigned int Asura_ClientCutscene_Actor_Hierarchy::PlaySecondaryAnimationToPos(int iAnimationID, float fTime, float fStartTimer, float fEndTimer, int iFlags, float fWeight, float fTweenIn, float fTweenOut, bool bAutoRemove, float fAnimDelay)
{

    ASURA_ASSERT(Cutscene->Timer>=fTime, "");
    if (m_pxAnimation == NULL) return 0;

    Asura_String xAnimationName = Cutscene->AnimationNames.GetName(iAnimationID);
    if (xAnimationName.GetLength() == 0) return 0;
    unsigned int uAnimHash = xAnimationName.GetHash();

    iFlags |= 4 | 8;
    if (bAutoRemove)
    {
        iFlags |= 2;
    }
    if (fStartTimer > fEndTimer)
    {




        fStartTimer = 1.0f - fStartTimer;
        fEndTimer = 1.0f - fEndTimer;
        iFlags |= 0x20000;
    }

    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend(fWeight);
    Asura_AnimationController_Animation *pxNewAnimation = m_pxAnimation->CreateControllerAnimation(iFlags, g_uSecondaryAnimationPriority, uAnimHash, pxBlend, NULL);


    if (pxNewAnimation == NULL)
    {
        return 0;
    }

    else if (pxNewAnimation->GetAnimation() == NULL)
    {
        m_pxAnimation->DestroyController(pxNewAnimation->GetControllerHash());
        return 0;
    }
    else

    {
        pxNewAnimation->SetParametricTimer(fStartTimer, true);
        if (!(iFlags & 0x10000))
        {
            pxNewAnimation->SetParametricTargetTime(fEndTimer);
        }

        pxNewAnimation->SetTimeDelay(fTime + fAnimDelay - m_fLastAnimTimer);
        pxNewAnimation->Play();
        return pxNewAnimation->GetControllerHash();
    }
}

// match: 0x00D31DD0
void Asura_ClientCutscene_Actor_Hierarchy::RemoveSecondaryAnimation(unsigned int uControllerHash)
{
    ASURA_ASSERT(m_pxAnimation, "");
    if (m_pxAnimation == NULL) return;
    m_pxAnimation->DestroyController(uControllerHash);
}
// match: 0x00D31EB0
void Asura_ClientCutscene_Actor_Hierarchy::StopSecondaryAnimation(unsigned int uControllerHash)
{
    ASURA_ASSERT(m_pxAnimation, "");
    if (m_pxAnimation == NULL) return;

    Asura_AnimationController_Animation *pxAnim = m_pxAnimation->GetControllerAnimationFromHash(uControllerHash);
    if (pxAnim == NULL) return;


    Asura_AnimationBlend *pxBlend = pxAnim->GetBlendToPreviousController();
    if (pxBlend == NULL) return;
    if (!pxBlend->IsTween()) return;


    Asura_AnimationBlend_Secondary *pxSecondaryBlend = static_cast<Asura_AnimationBlend_Secondary *>(pxBlend);
    pxSecondaryBlend->StartTweenOut();
}


// match: 0x00D32050
int Asura_ClientCutscene_Actor_Hierarchy::GetAnimationFlagsForLastFrame() const
{
    if (m_pxAnimation == NULL) return 0;
    return m_pxAnimation->GetFlagsForAllAnimsLastFrame();
}
// match: 0x00D320C0
void Asura_ClientCutscene_Actor_Hierarchy::ChangeTextureAnimation(int iSequence, float fSpeed, unsigned int uFlags)
{
    if (m_pxAnimation == NULL) return;


    if (uFlags & 1)
    {
        m_pxAnimation->SetTextureAnimSequence(iSequence);
    }
    if (uFlags & 2)
    {
        m_pxAnimation->SetTextureAnimSpeed(fSpeed);
    }
}

// match: 0x00D32230
void Asura_ClientCutscene_Actor_Hierarchy::PlayFacialAnimation(unsigned int uAnimID, float fStartTime, bool bLooped)
{
    if (m_pxFaceAnimHandler == NULL)
    {
        ASURA_ASSERTF(0, "Attempting to play facial animation on cutscene actor '%s'.\nThis actor doesn't have a face setup", ActorName.GetString());
    } else
    {

        m_pxFaceAnimHandler->SetActive(true);
        m_pxFaceAnimHandler->Cutscene_PlayFacialAnimation(uAnimID, fStartTime, bLooped);
    }
}



// match: 0x00D32350
void Asura_ClientCutscene_Actor_Hierarchy::GetSoundPosition(Asura_Vector_3 &xPosition) const
{
    xPosition = Position;


    Asura_Vector_3 xOffset;
    if (m_pxAnimation != NULL && m_pxAnimation->GetOffsetFromCompassPoint(xOffset))
    {
        xPosition += xOffset * Orientation;
    }
}




// data: 0x01B9A903
bool Asura_ClientCutscene_Actor_Camera::Disable;


// data: 0x01B9A910
Asura_Euler_3 Asura_Cutscene_Actor_Camera::s_xPlayerControlEuler(Asura_Maths::ZeroEuler3);



















// match: 0x00D32450
Asura_Cutscene_Actor_Camera::Asura_Cutscene_Actor_Camera(Asura_Cutscene *pxCutscene, int iType)
    : Asura_Cutscene_Actor(pxCutscene, iType), m_xTargetName(""), m_fNearClip(0.25f), m_fFarClip(1000.0f), Target(NULL), m_pxAnim(NULL), m_fAnimTimer(0.0f), m_fLastAnimUpdateTime(0.0f), m_fCameraInterpolationTime(0.0f), m_iAnimationFlags(0), m_fShakeChangeStartTime(0.0f), m_fShakeChangeEndTime(0.0f), m_uCameraFlags(0), m_fPlayerControlYawLimit(0.0f), m_fPlayerControlPitchLimit(0.0f), m_fInitialPlayerControlYawLimit(0.0f), m_fInitialPlayerControlPitchLimit(0.0f), m_fAsuraInitialFOV(0.5f), m_xAsuraInitialPosition(Asura_Maths::ZeroVector3), m_xAsuraInitialOrientation(Asura_Maths::IdentityMatrix3x3)
{
    m_fInitialFOV = m_fCurrentFOV = Asura_Cutscene::Project_GetDefaultInitialFOV();
}

















// match: 0x00D32730
void Asura_Cutscene_Actor_Camera::Initialise()
{
    Asura_Cutscene_Actor::Initialise();

    m_fCurrentFOV = m_fInitialFOV;


    if (m_xTargetName.IsBlank())
    {
        Target = NULL;
    }
    else
    {
        Target = Cutscene->GetActorByName(m_xTargetName.GetString());
    }


    if (!Cutscene->GetActiveCamera())
    {
        Cutscene->SetActiveCamera(this);
    }
    m_fShakeChangeStartTime = m_fShakeChangeEndTime = 0.0f;
    m_xLastShake = m_xChangedShake = m_xInitialShake;

    m_pxAnim = NULL;


    s_xPlayerControlEuler.Zero();

    m_fPlayerControlPitchLimit = m_fInitialPlayerControlPitchLimit;
    m_fPlayerControlYawLimit = m_fInitialPlayerControlYawLimit;


    m_fAsuraInitialFOV = Asura_Camera::GetVerticalFieldOfView();
    m_xAsuraInitialPosition = *Asura_Camera::GetPosition();
    m_xAsuraInitialOrientation = *Asura_Camera::GetOrientation();
}
// match: 0x00D32940
void Asura_Cutscene_Actor_Camera::Update(float frameTime)
{
    if (NumberOfTracks == 0) return;

    Asura_Cutscene_Actor::Update(frameTime);

    Asura_Cutscene_Track *pxTrack = Tracks[CurrentTrack];
    Asura_Cutscene_Track *pxNextTrack = CurrentTrack + 1 < NumberOfTracks ? Tracks[CurrentTrack + 1] : NULL;



    bool bUseCameraTarget = Target && Target->NumberOfTracks;
    if (m_pxAnim && !(m_iAnimationFlags & 0x20000000))
    {


        bUseCameraTarget = false;
    }
    if (bUseCameraTarget)
    {

        Asura_Vector_3 direction = Target->Position - Position;
        if (direction.x != 0.0f || direction.y != 0.0f || direction.z != 0.0f)
        {
            direction.Normalise();
            Asura_Maths::OrientationFromDirection(Orientation, direction);
        }

        if (pxTrack->m_uTrackFlags & 4)
        {

            Asura_Matrix_3x3 xMat;
            Asura_Euler_3 xEuler;

            pxTrack->GetOrientationFromTime(Cutscene->Timer, &xMat, pxNextTrack);

            xEuler.FromMatrix(xMat);
            xEuler.x = 0.0f;
            xEuler.y = 0.0f;
            xEuler.ToMatrix(xMat);

            Orientation = Orientation * xMat;
        }
    }


    else
    if (!m_bAttached)
    {


        pxTrack->GetOrientationFromTime(m_fTrackTimer, &Orientation, pxNextTrack);
    }

    if (m_pxAnim)
    {



        m_fAnimTimer += Cutscene->Timer - m_fLastAnimUpdateTime;
        m_fLastAnimUpdateTime = Cutscene->Timer;

        if (m_pxAnim->Duration != 0.0f && (m_iAnimationFlags & 0x10000))
        {
            while (m_fAnimTimer > m_pxAnim->Duration)
            {
                m_fAnimTimer -= m_pxAnim->Duration;
            }
        }


        float fTimer = m_fAnimTimer / (m_pxAnim->Duration != 0.0f ? m_pxAnim->Duration : 1.0f);
        fTimer = Asura_Maths::ClampToRange(fTimer, 0.0f, 1.0f);


        Asura_Quat xAnimQuat;
        Asura_Vector_3 xAnimOffset;

        m_pxAnim->GetRelativeBonePosition(0, fTimer, &xAnimOffset, &xAnimQuat, NULL);


        Asura_Matrix_3x3 xAnimMat;
        xAnimQuat.ToMatrix(xAnimMat);

        Position += xAnimOffset * Orientation;
        Orientation = Orientation * xAnimMat;
    }





    const float fSpeed = pxTrack->GetSpeedFromTime(m_fTrackTimer);

    if (m_fTrackTimer > m_fShakeChangeEndTime)
    {

        m_xChangedShake.ApplyShake(m_fTrackTimer, fSpeed, Orientation);
    }
    else if (m_fShakeChangeStartTime >= m_fTrackTimer)
    {

        m_xLastShake.ApplyShake(m_fTrackTimer, fSpeed, Orientation);
    }
    else
    {

        Asura_Cutscene_Camera_Shake xShake;
        const float fDuration = m_fShakeChangeEndTime - m_fShakeChangeStartTime;
        ASURA_ASSERT(fDuration > 0.f, "This should be impossible - should go into one of the clauses above");
        const float fLambda = (m_fTrackTimer - m_fShakeChangeStartTime) / fDuration;
        xShake.Lerp(m_xLastShake, m_xChangedShake, fLambda);
        xShake.ApplyShake(m_fTrackTimer, fSpeed, Orientation);
    }

    if (m_uCameraFlags & 1)
    {
        Asura_Matrix_3x3 xPlayerControlOri;

        const float fEulerXLimit = Asura_Maths::DegToRad(m_fPlayerControlPitchLimit);
        const float fEulerYLimit = Asura_Maths::DegToRad(m_fPlayerControlYawLimit);
        s_xPlayerControlEuler.x = Asura_Maths::ClampToRange(s_xPlayerControlEuler.x, -fEulerXLimit, fEulerXLimit);
        s_xPlayerControlEuler.y = Asura_Maths::ClampToRange(s_xPlayerControlEuler.y, -fEulerYLimit, fEulerYLimit);

        s_xPlayerControlEuler.z = 0.0f;
        s_xPlayerControlEuler.ToMatrix(xPlayerControlOri);
        Orientation = Orientation * xPlayerControlOri;
    }
}
// match: 0x00D33620
void Asura_Cutscene_Actor_Camera::ChangeShake(const Asura_Cutscene_Camera_Shake &xShake, float fChangeDuration)
{
    m_xLastShake = m_xChangedShake;
    m_xChangedShake = xShake;
    m_fShakeChangeStartTime = m_fTrackTimer;
    m_fShakeChangeEndTime = m_fTrackTimer + fChangeDuration;
}
// match: 0x00D336D0
unsigned int Asura_Cutscene_Actor_Camera::GetDefaultTrackFlags() const
{
    return 8;
}
// match: 0x00D33710
const Asura_Vector_3 &Asura_Cutscene_Actor_Camera::GetStartPosition() const
{
    ASURA_ASSERT(NumberOfTracks > 0, "");

    const Asura_Cutscene_Track *pxStartTrack = Tracks[0];
    ASURA_ASSERT(pxStartTrack->NumberOfPivots > 0, "");

    return pxStartTrack->Pivots[0];
}
// match: 0x00D33830
void Asura_Cutscene_Actor_Camera::ChangeAnimation(int iIndex, float fStartTime, int iEventAnimationFlags)
{
    m_pxAnim = NULL;
    m_fAnimTimer = Cutscene->Timer - fStartTime;
    m_fLastAnimUpdateTime = Cutscene->Timer;
    m_iAnimationFlags = iEventAnimationFlags;
    if (iIndex != -1)
    {
        const char *pszAnimName = Cutscene->AnimationNames.GetName(iIndex).GetString();
        if (pszAnimName)
        {
            m_pxAnim = Asura_Animation_System::GetAnim(pszAnimName);
        }
    }
}
// match: 0x00D33930
void Asura_Cutscene_Actor_Camera::SetCameraTarget(const char *pszName)
{
    if (pszName == NULL)
    {
        Target = NULL;
    }
    else
    {
        Target = Cutscene->GetActorByName(pszName);
    }
}
// match: 0x00D339B0
void Asura_Cutscene_Actor_Camera::UpdateAsuraCamera() const
{


    if (Cutscene->IsControllingCamera() && Asura_Render::GetCutsceneHasCameraControl())
    {

        Asura_Camera::SetCameraIndex(0);

        float fFOV;

        if (GetCameraInterpolationTime() != 0.0f)
        {
            float fParametric = Asura_Maths::ClampToRange(Cutscene->GetTimer() / GetCameraInterpolationTime(), 0.0f, 1.0f);
            Asura_Interpolate::CURVE_TYPE eCurve = Asura_Interpolate::CURVE_HERMITE_BLEND;

            Asura_Vector_3 xPos = Asura_Interpolator_Lerp<Asura_Vector_3>::Interpolate(m_xAsuraInitialPosition, GetPosition(), fParametric, eCurve);
            Asura_Matrix_3x3 xOri = Asura_Interpolator_RotateMatrix<Asura_Matrix_3x3>::Interpolate(m_xAsuraInitialOrientation, GetOrientation(), fParametric, eCurve);
            fFOV = Asura_Interpolator_Lerp<float>::Interpolate(m_fAsuraInitialFOV, m_fCurrentFOV, fParametric, eCurve);

            Asura_Camera::SetPosition(xPos, true);
            Asura_Camera::SetOrientation(xOri, true);
        }
        else
        {
            Asura_Camera::SetPosition(GetPosition(), true);
            Asura_Camera::SetOrientation(GetOrientation(), true);
            fFOV = m_fCurrentFOV;
        }




        if (Cutscene->ShouldRenderWidescreenBars())
        {
            float fRelWidth = 1.0f;
            float fRelHeight = 1.0f;


            Asura_Cutscene_System::ScaleSizeForRatioConversion(Asura_Camera::GetPhysicalScreenAspectRatio(), Asura_Cutscene_System::GetTargetFullscreenRatio(), fRelWidth, fRelHeight);

            if (fRelHeight < 1.0f && fRelHeight > 0.0f)
            {

                fFOV = 2.0f * Asura_Maths::ArcTangent(Asura_Maths::Tangent(fFOV / 2.0f), fRelHeight);
            }
        }
        Asura_Camera::SetVerticalFieldOfView(fFOV, 1.0f);







        Cutscene->UpdateClipPlanes((m_uCameraFlags & 2) ? m_fNearClip : -1.0f, (m_uCameraFlags & 4) ? m_fFarClip : -1.0f);
    }
}



// match: 0x00D34020
void Asura_ClientCutscene_Actor_Camera::Update(float frameTime)
{
    Asura_Cutscene_Actor_Camera::Update(frameTime);


    if (!Disable && this == Cutscene->GetActiveCamera())
    {
        UpdateAsuraCamera();
    }
}
