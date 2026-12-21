#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Sniper2_PhysicalObject_Messages.h"
#include "Entity/PhysicalObject/Moves/Sniper2_PhysicalObject_MovementSystem.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Network/Sniper2_Player.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Interface/Asura_CommandConsole.h"
#include "Physics/Asura_Physics_Object.h"
#include "Rendering/Asura_SortedRender.h"
#include "Core/Sniper2_Game_Core.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/Container/Sniper2_ClientEntity_Container.h"
#include "Core/Sniper2_Settings.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Asura_Move_AnimTemplateAnim.h"
#include "AnimTemplates/AxonSniper2_GS2_AnimTemplates.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "SpecialFX/Sniper2_CollisionFX_System.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Asura_PosAndOriInterpolator.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Teleport/Asura_Teleport_Messages.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEntity.h"
#include "Inventory/Sniper2_Inventory_System.h"








































// data: 0x01E6415C
Asura_Classified_List<Sniper2_ClientEntity_PhysicalObject> Sniper2_ClientEntity_PhysicalObject::s_xList(5);
// data: 0x01E6413C
bool Sniper2_ClientEntity_PhysicalObject::s_bUsePredictiveLOS = false;

// data: 0x01E64190
Asura_Vector_3 Sniper2_ClientEntity_PhysicalObject::s_xPredictiveLOSOrigin(Asura_Maths::ZeroVector3);
// data: 0x01E6419C
Asura_Vector_3 Sniper2_ClientEntity_PhysicalObject::s_xLastPredictiveLOSHitEntityPos(Asura_Maths::ZeroVector3);
// data: 0x01E6413D
bool Sniper2_ClientEntity_PhysicalObject::s_bFullDetailPredictiveLOS = false;
// data: 0x01A34770
float Sniper2_ClientEntity_PhysicalObject::s_fPredictiveLOSSpeed = 300.0f;
// data: 0x01E64140
unsigned int Sniper2_ClientEntity_PhysicalObject::s_uLOSIgnoreGuid = 0;
// data: 0x01E6413E
bool Sniper2_ClientEntity_PhysicalObject::s_bUseIgnoreForAIVisionFlagInLOSTest = false;








// match: 0x0152E370
// Sniper2_ClientEntity_PhysicalObject::Sniper2_ClientEntity_PhysicalObject
Sniper2_ClientEntity_PhysicalObject::Sniper2_ClientEntity_PhysicalObject(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_ClientEntity_PhysicalObject(usClassification), m_xSmoothedVelocity(Asura_Maths::ZeroVector3), m_xLastPosForSmoothedVelocity(Asura_Maths::ZeroVector3), m_uNextVelocitySmoothSample(uVELOCITYSMOOTHINGFRAMES), m_fVelocitySmoothSampleTimer(0.0f), m_pxDynamicObject(NULL), m_uCFXHash(0), m_uSurfaceTypeHash(0), m_uAllegianceBPHashID(0), m_uBulletCamBlueprintOverride(0), m_pxDetailedLOS_Result(NULL), m_bControlledByBulletCam(false), m_uFlags(0)
{
    for (unsigned int u = 0; u < uVELOCITYSMOOTHINGFRAMES; u++)
    {
        m_axSmoothedVelocitySamples[u].Zero();
    }

    s_xList.AddToList(this, true);
}
// match: 0x0152F020
// Sniper2_ClientEntity_PhysicalObject::~Sniper2_ClientEntity_PhysicalObject
Sniper2_ClientEntity_PhysicalObject::~Sniper2_ClientEntity_PhysicalObject()
{
    delete m_pxDetailedLOS_Result;

    s_xList.RemoveFromList(this);
}
// data: 0x01A34774
static float dvs_fVelocitySmoothSampleTime = 0.2f;
// match: 0x0152F1E0
// Sniper2_ClientEntity_PhysicalObject::CreateConsoleVars
void Sniper2_ClientEntity_PhysicalObject::CreateConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Sniper2.PhysicalObject.VelocitySmoothSampleTime", &dvs_fVelocitySmoothSampleTime, 0.05f, 1.0f);

}
// match: 0x0152F250
// Sniper2_ClientEntity_PhysicalObject::GetBulletCamBlueprintHash
unsigned int Sniper2_ClientEntity_PhysicalObject::GetBulletCamBlueprintHash() const
{
    if (m_uBulletCamBlueprintOverride != 0)
    {
        return m_uBulletCamBlueprintOverride;
    }

    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL)
    {

        return pxBlueprint->GetParameterAsHash(0x3C3875A6, 0);
    }
    return 0;
}
// data: 0x01E641A8
static const float fCOS45 = Asura_Maths::Cosine(Asura_Maths::Deg90 * 0.5f);
// match: 0x0152F2F0
// Sniper2_ClientEntity_PhysicalObject::GetBulletImpactCamPreferredInitialDirection
void Sniper2_ClientEntity_PhysicalObject::GetBulletImpactCamPreferredInitialDirection(Asura_Vector_3 &xPreferredDir, const Asura_Vector_3 &xImpactPos) const
{
    const Asura_Matrix_3x3 &xOri = GetCurrentOrientation();
    Asura_Vector_3 xFacingDir(xOri.e13, 0.0f, xOri.e33);
    if (xFacingDir.ApproximatelyEquals(Asura_Maths::ZeroVector3, 1e-6f))
    {
        xFacingDir.x = 0.0f;
        xFacingDir.z = 1.0f;
    }

    Asura_Vector_3 xFlatOffsetFromImpact = GetCurrentPosition() - xImpactPos;
    xFlatOffsetFromImpact.y = 0.0f;

    const float fDot = xFlatOffsetFromImpact * xFacingDir;
    const float fCrossVert = (xFlatOffsetFromImpact ^ xFacingDir).y;

    xPreferredDir.y = 0.0f;

    if (fDot > 0.0f)
    {
        xPreferredDir.z = -fCOS45;
    }
    else
    {
        xPreferredDir.z = fCOS45;
    }

    if (fCrossVert > 0.0f)
    {
        xPreferredDir.x = fCOS45;
    }
    else
    {
        xPreferredDir.x = -fCOS45;
    }

    Asura_Matrix_3x3 xFlatOri;
    Asura_Maths::OrientationFromDirection(xFlatOri, xFacingDir);
    xPreferredDir = xPreferredDir * xFlatOri;
}









// match: 0x0152F5E0
// Sniper2_ClientEntity_PhysicalObject::ProcessClientUpdate
void Sniper2_ClientEntity_PhysicalObject::ProcessClientUpdate(const Sniper2_Message_PhysicalObject_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri)
{
    ASURA_ASSERT(pxData, "no data");

    m_bIsDestructible = pxData->IsDestructible();

    UpdateHealth(pxData->m_fHealth, fServerTime);

    if (pxData->m_uBlueprintHashID && pxData->m_uBlueprintHashID != GetBlueprintHashID())
    {
        SetBlueprintHashID(pxData->m_uBlueprintHashID);
        InitFromBlueprint();
    }

    if (!GetClientControlsSkinAndAnim())
    {
        if (pxData->m_uPhysicalObjectFlags & 0x10)
        {


        }
        else
        {
            SetSkinAndAnimID(pxData->m_uShapeFileID, pxData->m_uAnimID, 0x10000, 0.0f, fServerTime);

            Asura_Animation *pxAnim = GetSkinInstance().GetAnimation();
            if (pxAnim)
            {
                pxAnim->SetParentEntity(GetGuid());
            }
        }



        if (pxData->m_uPhysicalObjectFlags & 0x1)
        {
            GetSkinInstance().AddFlags(2);
        }
        else
        {
            GetSkinInstance().RemoveFlags(2);
        }

        if (pxData->m_uPhysicalObjectFlags & 0x20)
        {
            GetSkinInstance().AddFlags(4);
        }
        else
        {
            GetSkinInstance().RemoveFlags(4);
        }


        if (pxData->m_uPhysicalObjectFlags & 0x100)
        {
            GetSkinInstance().AddFlags(0x80);
        }
        else
        {
            GetSkinInstance().RemoveFlags(0x80);
        }

        if (pxData->m_uPhysicalObjectFlags & 0x800)
        {
            GetSkinInstance().AddFlags(0x200);
        }
        else
        {
            GetSkinInstance().RemoveFlags(0x200);
        }
    }


    const bool bSkyboxObject = (pxData->m_uPhysicalObjectFlags & 0x80) != 0;
    SetSkyboxObject(bSkyboxObject);



    const bool bIgnoreForLOS = (GetSkyboxObject() || (pxData->m_uPhysicalObjectFlags & 0x1000)) ? 1 : 0;
    SetIgnoreForLOS(bIgnoreForLOS);

    m_bIgnoreForAIVisionLOS = (pxData->m_uPhysicalObjectFlags & 0x10000) ? true : false;













    if (GetParentGuid() == ASURA_GUID_UNREGISTERED)
    {

        if (pxData->m_uPhysicalObjectFlags & 0x2)
        {






            if (!GetStaticDoneUpdate() || GetAnimChanged())
            {

                ProcessNewPositionAndOrientationData(pxData->m_xPosition, pxData->m_xOrientation, fServerTime);
                Asura_Matrix_3x3 xOri;
                pxData->m_xOrientation.ToMatrix(xOri);
                if (GetSkinInstance().GetAnimation())
                {
                    GetSkinInstance().SetNewPosAndOri(pxData->m_xPosition, xOri);
                }

                SetStaticDoneUpdate(true);
                SetAnimChanged(false);
            }
            else
            {
                m_bIsEntityCurrentlyMoving = false;
            }
        }
        else if (bProcessPosAndOri)
        {

            ProcessNewPositionAndOrientationData(pxData->m_xPosition, pxData->m_xOrientation, fServerTime);
        }
    }




    SetInvisibleByPhysicalFlag((pxData->m_uPhysicalObjectFlags & 0x40) != 0);


    if (fServerTime > GetParentLinkServerTime())
    {
        if (GetParentGuid() != pxData->m_uParentGuid)
        {
            if (pxData->m_uParentGuid == ASURA_GUID_UNREGISTERED)
            {
                UnlinkFromParent(fServerTime);
            }
            else
            {

                LinkToParent(pxData->m_uParentGuid, pxData->m_uParentMarkerHashID, fServerTime, (pxData->m_uPhysicalObjectFlags & 0x4000) != 0);
            }
        }
    }



    if (pxData->m_bHasBrain)
    {
        if (GetMovementSystem() == NULL)
        {
            InitialiseMovementSystem();
        }

    }
}













































































































































































































// match: 0x0152FE70
// Sniper2_ClientEntity_PhysicalObject::ProcessClientUpdate
void Sniper2_ClientEntity_PhysicalObject::ProcessClientUpdate(const Sniper2_Message_ActorPhysicalObject_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri)
{
    ASURA_ASSERT(pxData, "no data");

    m_bIsDestructible = pxData->IsDestructible();

    UpdateHealth(pxData->m_fHealth, fServerTime);


    if (pxData->m_uBlueprintHashID && pxData->m_uBlueprintHashID != GetBlueprintHashID())
    {
        SetBlueprintHashID(pxData->m_uBlueprintHashID);
        InitFromBlueprint();
    }












    if (bProcessPosAndOri)
    {
        ProcessNewPositionAndOrientationData(pxData->m_xPosition, pxData->m_xOrientation, fServerTime);
    }



    if (fServerTime > GetParentLinkServerTime())
    {
        if (GetParentGuid() != pxData->m_uParentGuid)
        {
            if (pxData->m_uParentGuid == ASURA_GUID_UNREGISTERED)
            {
                UnlinkFromParent(fServerTime);
            }
            else
            {

                LinkToParent(pxData->m_uParentGuid, pxData->m_uParentMarkerHashID, fServerTime, (pxData->m_uPhysicalObjectFlags & 0x4000) != 0);
            }
        }
    }
}








































































































































































// match: 0x01530180
// Sniper2_ClientEntity_PhysicalObject::HandleMessage
bool Sniper2_ClientEntity_PhysicalObject::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID())
    {
        case ASURA_MSG_CLIENTCREATE:
        {


            if (m_bHandledCreationMessage)
            {
                return true;
            }


            Asura_Chunk_Memory_Stream xStream(pxMsg->GetDataSize(), pxMsg->GetData());


            unsigned int uNumBytesWritten = pxMsg->GetDataSize();


            ReadFromClientCreateStream(xStream, pxMsg->GetSentTime());

            ASURA_ASSERTF(uNumBytesWritten == xStream.GetPosition(), "Failed to read all data in client creation chunk for entity %d, %d bytes unread, this is bad, call a coder", GetGuid(), uNumBytesWritten - xStream.GetPosition());

            m_bHandledCreationMessage = true;

            return true;
        }



        case ASURA_MSG_CLIENTUPDATE:
        {
            const Sniper2_Message_PhysicalObject_ClientUpdate *pxData = static_cast<const Sniper2_Message_PhysicalObject_ClientUpdate *>(pxMsg->GetData());

            ProcessClientUpdate(pxData, pxMsg->GetSentTime(), true);
            return true;
        }




        case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENTITY:
        case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENTITY_COMPRESSED:
        {
            Sniper2_EntityDamage_ApplyToEntity xDamage;
            Sniper2_Message_EntityDamage_ApplyToEntity::Receive(xDamage, pxMsg->GetData());

            if (IsADeadBody() || GetHealth() == 0.0f)
            {

                if (IsRagDollAsleep()) WakeUpRagdoll();
                OnApplyDamage(xDamage, false);

            }
            else
            {
                const float fServerTime = pxMsg->GetSentTime();
                const float fOldHealth = GetHealth();
                float fNewHealth = xDamage.GetHealth();

                UpdateHealth(fNewHealth, fServerTime);

                const float fRealHealth = GetHealth();
                const bool bJustDied = fOldHealth > 0.0f && fRealHealth <= 0.0f;


                OnApplyDamage(xDamage, bJustDied);
                if (bJustDied)
                {
                    OnDeath(xDamage);
                }


            }
            return true;
        }





        case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_EXIT_TO_ENTITY:
        case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_EXIT_TO_ENTITY_COMPRESSED:
        {
            Sniper2_EntityDamage_ApplyExit_ToEntity xDamage;
            Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Receive(xDamage, pxMsg->GetData());
            ApplyExitEffect(xDamage);

            return true;
        }









        case SNIPER2_MSGID_INVENTORY_CHANGE_ITEM:
        case SNIPER2_MSGID_INVENTORY_CHANGE_ITEM_INSTANT:
        case SNIPER2_MSGID_INVENTORY_REQUEST_ITEM:
        case SNIPER2_MSGID_INVENTORY_REQUEST_ITEM_INSTANT:
        case SNIPER2_MSGID_INVENTORY_COLLECT_ITEM:
        case SNIPER2_MSGID_INVENTORY_REMOVE_ITEM:
            return GetInventorySystem() ? GetInventorySystem()->HandleMessage(pxMsg) : false;


        case ASURA_MSG_COLLISIONSOFF:
            if (m_pxDynamicObject)
            {
                m_pxDynamicObject->SetIgnore(true);
            }
            return true;

        case ASURA_MSG_COLLISIONSON:
            if (m_pxDynamicObject)
            {
                m_pxDynamicObject->SetIgnore(false);
            }
            return true;

        case SNIPER2_MSGID_TAGGED:
        {
            const Sniper2_Message_Tag_Complete *pxData = static_cast<const Sniper2_Message_Tag_Complete *>(pxMsg->GetData());

            if (pxData)
            {

                if (pxData->IsNewTag())
                {

                    if (!HasBeenTagged())
                    {
                        SetTagged(true);
                    }
                }
                else
                {

                    SetTagged(false);
                }
            }
            return true;
        }





        case SNIPER2_MSGID_TELEPORT_FROMSTATICMESSAGE:
        {
            const Asura_Message_Teleport *pxData = static_cast<const Asura_Message_Teleport *>(pxMsg->GetData());

            if (pxData)
            {
                Asura_Vector_3 xPosition;
                Asura_Matrix_3x3 xOrientation;
                pxData->GetPosition(xPosition);
                pxData->GetOrientation(xOrientation);
                TeleportTo(xPosition, xOrientation);
            }

            return true;
        }




        case SNIPER2_MSGID_SET_BULLETCAM_OVERRIDE_BLUEPRINT:
        {
            const Sniper2_Message_SetBulletCamOverrideBlueprint *pxData = static_cast<const Sniper2_Message_SetBulletCamOverrideBlueprint *>(pxMsg->GetData());

            m_uBulletCamBlueprintOverride = pxData->GetOverrideBlueprint();
            return true;
        }






        default:
            return PARENT_ASURA::HandleMessage(pxMsg);

    }
}
// match: 0x01531060
// Sniper2_ClientEntity_PhysicalObject::Update
void Sniper2_ClientEntity_PhysicalObject::Update()
{
    PARENT_ASURA::Update();

    UpdateSmoothedVelocity();
}
// match: 0x015310E0
// Sniper2_ClientEntity_PhysicalObject::UpdateSmoothedVelocity
void Sniper2_ClientEntity_PhysicalObject::UpdateSmoothedVelocity()
{
    if (m_uNextVelocitySmoothSample == uVELOCITYSMOOTHINGFRAMES)
    {
        for (unsigned int u = 0; u < uVELOCITYSMOOTHINGFRAMES; u++)
        {
            m_axSmoothedVelocitySamples[u].Zero();
        }
        m_uNextVelocitySmoothSample = 0;
        m_xLastPosForSmoothedVelocity = GetCurrentPosition();
        m_xSmoothedVelocity.Zero();
        m_fVelocitySmoothSampleTimer = 0.0f;
    }
    else if (Asura_Timers::GetGameTimeSlice() > 0.0f)
    {
        Asura_Vector_3 xVelocity = GetCurrentPosition() - m_xLastPosForSmoothedVelocity;
        xVelocity *= 1.0f / Asura_Timers::GetGameTimeSlice();
        m_xLastPosForSmoothedVelocity = GetCurrentPosition();

        m_xSmoothedVelocity = xVelocity;
        for (unsigned int u = 0; u < uVELOCITYSMOOTHINGFRAMES; u++)
        {
            m_xSmoothedVelocity += m_axSmoothedVelocitySamples[u];
        }
        m_xSmoothedVelocity *= 1.0f / (uVELOCITYSMOOTHINGFRAMES + 1);

        m_fVelocitySmoothSampleTimer += Asura_Timers::GetGameTimeSlice();
        if (m_fVelocitySmoothSampleTimer >= dvs_fVelocitySmoothSampleTime)
        {
            m_fVelocitySmoothSampleTimer = 0.0f;
            m_axSmoothedVelocitySamples[m_uNextVelocitySmoothSample] = xVelocity;
            m_uNextVelocitySmoothSample++;
            if (m_uNextVelocitySmoothSample >= uVELOCITYSMOOTHINGFRAMES)
            {
                m_uNextVelocitySmoothSample = 0;
            }
        }
    }
}

// match: 0x015313F0
// Sniper2_ClientEntity_PhysicalObject::Render
void Sniper2_ClientEntity_PhysicalObject::Render()
{
    if (m_xAnimProjectData.HasAnyCustomRendersActive())
    {
        Asura_SortedRender::PushCustomRenderer(&m_xAnimProjectData);
        PARENT_ASURA::Render();
        Asura_SortedRender::PopCustomRenderer();
    }
    else
    {
        PARENT_ASURA::Render();
    }
}














































































































































































































































































































































































































































































































































































































































































// match: 0x015314B0
// Sniper2_ClientEntity_PhysicalObject::LOSTest
bool Sniper2_ClientEntity_PhysicalObject::LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData)
{
    if (GetIgnoreForLOS()) return false;

    if (s_bUseIgnoreForAIVisionFlagInLOSTest && m_bIgnoreForAIVisionLOS)
    {
        return false;
    }

    if (GetGuid() == s_uLOSIgnoreGuid)
    {
        return false;
    }

    if (!s_bUsePredictiveLOS)
    {
        return PARENT_ASURA::LOSTest(pxInputData, pxOutputData);
    }


    Asura_Vector_3 xPos(GetCurrentPosition());

    float fDelay = (xPos - s_xPredictiveLOSOrigin).Magnitude() / s_fPredictiveLOSSpeed;

    Asura_Vector_3 xOffset = GetSmoothedVelocity() * fDelay;

    if (IsDead())
    {

        xOffset.Zero();
    }




    if (GetAnimation() && GetAnimation()->GetSkin() && GetAnimation()->GetSkin()->IsSkinnedModel())
    {

        if (DetailedLOSTest(pxInputData, pxOutputData, xOffset))
        {

            s_xLastPredictiveLOSHitEntityPos = xPos + xOffset;
            return true;
        }


        return false;
    }




    Asura_LOS_InputData xRelativeLOS(*pxInputData);
    xRelativeLOS.m_xOrigin -= xOffset;


    if (PARENT_ASURA::LOSTest(&xRelativeLOS, pxOutputData))
    {
        s_xLastPredictiveLOSHitEntityPos = xPos + xOffset;
        return true;
    }


    return false;

}
// match: 0x015319F0
// Sniper2_DetailedLOS_Result::Sniper2_DetailedLOS_Result
Sniper2_DetailedLOS_Result::Sniper2_DetailedLOS_Result()
    : m_xFinalExitPoint(Asura_Maths::ZeroVector3), m_uImpactSurface(0), m_uExitSurface(0), m_iFirstAttachID(-1), m_fFirstAttachDist(LargeFloat), m_iExitAttachID(-1), m_uNumBones(0), m_pbBonesHit(NULL), m_bBoneHit(false), m_uFrameStamp(0)
{
}
// match: 0x01531AD0
// Sniper2_DetailedLOS_Result::~Sniper2_DetailedLOS_Result
Sniper2_DetailedLOS_Result::~Sniper2_DetailedLOS_Result()
{
    delete[] m_pbBonesHit;

    ClearBoneIntersections();
}
// match: 0x01531B50
// Sniper2_DetailedLOS_Result::Reset
void Sniper2_DetailedLOS_Result::Reset(unsigned int uNumBones)
{
    if (!m_pbBonesHit || m_uNumBones != uNumBones)
    {
        delete[] m_pbBonesHit;
        m_uNumBones = uNumBones;
        m_pbBonesHit = new bool[m_uNumBones];
    }

    Asura_Mem::Set(m_pbBonesHit, 0, m_uNumBones);
    m_bBoneHit = false;

    ClearBoneIntersections();

    m_xFinalExitPoint.Zero();
    m_uImpactSurface = 0;
    m_uExitSurface = 0;
    m_iFirstAttachID = -1;
    m_fFirstAttachDist = LargeFloat;
    m_iExitAttachID = -1;

    m_uFrameStamp = Asura_Timers::GetFrameNumber();
}
// match: 0x01531CB0
// Sniper2_DetailedLOS_Result::PruneIntersectionList
void Sniper2_DetailedLOS_Result::PruneIntersectionList()
{


    unsigned int uUnmatchedEntryCount = 0;

    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = m_xBoneIntersections.BeginIteration();

    while (!xIterator.IsDone())
    {
        Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent = xIterator.GetData();
        bool bDeleteEntry = false;
        if (pxCurrent == NULL)
        {

            ASURA_ASSERT(pxCurrent, "Blank entry in bone surface intersection list, this should not be possible.");
            bDeleteEntry = true;
        }
        else if (!pxCurrent->m_bIsExit)
        {

            if (uUnmatchedEntryCount > 0)
            {
                bDeleteEntry = true;
            }
            uUnmatchedEntryCount++;

        }
        else
        {
            ASURA_ASSERT(uUnmatchedEntryCount > 0, "Bone exit without matching bone impact.");
            if (uUnmatchedEntryCount > 0)
            {
                if (--uUnmatchedEntryCount)

                {
                    bDeleteEntry = true;
                }
            }
        }

        if (bDeleteEntry)
        {
            delete pxCurrent;
            m_xBoneIntersections.Erase(xIterator);
        }
        else
        {
            xIterator.Next();
        }
    }

    ASURA_ASSERT(uUnmatchedEntryCount == 0, "More impacts than exits in bone surface intersection list.");
}
// match: 0x01531F30
// Sniper2_DetailedLOS_Result::GetFirstBoneImpact
const Sniper2_DetailedLOS_BoneSurfaceIntersection *Sniper2_DetailedLOS_Result::GetFirstBoneImpact() const
{
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *const *ppxFirst = m_xBoneIntersections.GetFront();
    if (ppxFirst && *ppxFirst && !(*ppxFirst)->m_bIsExit)
    {
        return *ppxFirst;
    }

    return NULL;
}
// match: 0x01531FC0
// Sniper2_DetailedLOS_Result::GetLastBoneExit
const Sniper2_DetailedLOS_BoneSurfaceIntersection *Sniper2_DetailedLOS_Result::GetLastBoneExit() const
{
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *const *ppxLast = m_xBoneIntersections.GetBack();
    if (ppxLast && *ppxLast && (*ppxLast)->m_bIsExit)
    {
        return *ppxLast;
    }

    return NULL;
}
// match: 0x01532050
// Sniper2_DetailedLOS_Result::BeginBoneIntersectionIteration
Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > Sniper2_DetailedLOS_Result::BeginBoneIntersectionIteration()
{
    return m_xBoneIntersections.BeginIteration();
}
// match: 0x015320B0
// Sniper2_DetailedLOS_Result::BeginBoneIntersectionIteration
Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > Sniper2_DetailedLOS_Result::BeginBoneIntersectionIteration() const
{
    return m_xBoneIntersections.BeginIteration();
}
// match: 0x01532110
// Sniper2_DetailedLOS_Result::AddBoneIntersection
void Sniper2_DetailedLOS_Result::AddBoneIntersection(Sniper2_DetailedLOS_BoneSurfaceIntersection *pxIntersection, Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > &xIterator)
{
    while (!xIterator.IsDone() && (!xIterator.GetData() || pxIntersection->m_fDistanceToIntersection > xIterator.GetData()->m_fDistanceToIntersection))
    {
        xIterator.Next();
    }

    m_xBoneIntersections.Insert(xIterator, pxIntersection);
}
// match: 0x015321C0
// Sniper2_DetailedLOS_Result::ClearBoneIntersections
void Sniper2_DetailedLOS_Result::ClearBoneIntersections()
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > xIterator = m_xBoneIntersections.BeginIteration();

    while (!xIterator.IsDone())
    {
        Sniper2_DetailedLOS_BoneSurfaceIntersection *pxCurrent = xIterator.GetData();

        delete pxCurrent;
        m_xBoneIntersections.Erase(xIterator);
    }
}
// match: 0x01534200
// Sniper2_ClientEntity_PhysicalObject::SetPredictiveLOS
void Sniper2_ClientEntity_PhysicalObject::SetPredictiveLOS(const Asura_Vector_3 &xOrigin, float fSpeed, bool bFullDetail)
{
    s_bUsePredictiveLOS = true;
    s_bFullDetailPredictiveLOS = bFullDetail;
    s_xPredictiveLOSOrigin = xOrigin;
    s_fPredictiveLOSSpeed = fSpeed;
}
// match: 0x01534280
// Sniper2_ClientEntity_PhysicalObject::UnsetPredictiveLOS
void Sniper2_ClientEntity_PhysicalObject::UnsetPredictiveLOS()
{
    s_bUsePredictiveLOS = false;
}
// match: 0x015342C0
// Sniper2_ClientEntity_PhysicalObject::SetLOSIgnoreGuid
void Sniper2_ClientEntity_PhysicalObject::SetLOSIgnoreGuid(unsigned int uIgnore)
{
    s_uLOSIgnoreGuid = uIgnore;
}
// match: 0x01534300
// Sniper2_ClientEntity_PhysicalObject::UnsetLOSIgnoreGuid
void Sniper2_ClientEntity_PhysicalObject::UnsetLOSIgnoreGuid()
{
    s_uLOSIgnoreGuid = 0;
}
// match: 0x01534340
// Sniper2_ClientEntity_PhysicalObject::ReportTagToPlayerTaggingSystem
void Sniper2_ClientEntity_PhysicalObject::ReportTagToPlayerTaggingSystem(const Sniper2_ClientEntity_PhysicalObject *pxPhysObj)
{
    if (Sniper2_Game_Core::GetPlayer() && Sniper2_Game_Core::GetPlayer()->GetTaggingSystem())
    {
        Sniper2_Game_Core::GetPlayer()->GetTaggingSystem()->AddTag(pxPhysObj, false, true);
    }
}































































































































































































// match: 0x01534400
// Sniper2_ClientEntity_PhysicalObject::ReadFromClientCreateStream
void Sniper2_ClientEntity_PhysicalObject::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{

    Asura_Message_PhysicalObject_ClientUpdate xPhysicalObjectClientUpdate;

    xStream >> xPhysicalObjectClientUpdate.m_xOrientation;
    xStream >> xPhysicalObjectClientUpdate.m_xPosition;
    xStream >> xPhysicalObjectClientUpdate.m_fHealth;

    for (int i = 0; i < 3; i++)
    {
        xStream >> xPhysicalObjectClientUpdate.m_auSkinID[i];
    }

    xStream >> xPhysicalObjectClientUpdate.m_uAnimID;
    xStream >> xPhysicalObjectClientUpdate.m_iAnimFlags;
    xStream >> xPhysicalObjectClientUpdate.m_fAnimTimer;
    xStream >> xPhysicalObjectClientUpdate.m_fAnimEndTime;

    xStream >> xPhysicalObjectClientUpdate.m_uPhysicalObjectFlags;

    xStream >> xPhysicalObjectClientUpdate.m_uParentGuid;
    xStream >> xPhysicalObjectClientUpdate.m_uParentMarkerHashID;
    xStream >> xPhysicalObjectClientUpdate.m_uBlueprintHashID;
    xStream >> xPhysicalObjectClientUpdate.m_sTextureAnimSpeed;
    xStream >> xPhysicalObjectClientUpdate.m_ucTextureAnimSequence;

    if (GetClientControlsSkinAndAnim())
    {


        xPhysicalObjectClientUpdate.m_uParentGuid = ASURA_GUID_UNREGISTERED;
        xPhysicalObjectClientUpdate.m_uParentMarkerHashID = 0;
    }



    unsigned int uBPTypeHash;
    xStream >> uBPTypeHash;
    SetBlueprintTypeHashID(uBPTypeHash);

    PARENT_ASURA::ProcessClientUpdate(&xPhysicalObjectClientUpdate, fServerTime, true, ASURA_MSG_CLIENTUPDATE);

    bool bIgnoreForSurfaceReorientation;
    xStream >> bIgnoreForSurfaceReorientation;
    SetIgnoreForSurfaceReorientation(bIgnoreForSurfaceReorientation);



    bool bIsDestructible;
    xStream >> bIsDestructible;
    m_bIsDestructible = bIsDestructible;
    xStream >> m_uCFXHash;
    xStream >> m_uSurfaceTypeHash;
    xStream >> m_uAllegianceBPHashID;

    bool bHasBrain = false;
    xStream >> bHasBrain;

    if (bHasBrain)
    {
        if (GetMovementSystem() == NULL)
        {
            InitialiseMovementSystem();
        }
    }

    xStream >> m_uBulletCamBlueprintOverride;

    bool bTagged = false;
    xStream >> bTagged;
    m_bTagged = bTagged;

    if (m_bTagged)
    {
        ReportTagToPlayerTaggingSystem(this);
    }

    m_bIgnoreForAIVisionLOS = (xPhysicalObjectClientUpdate.m_uPhysicalObjectFlags & 0x10000) ? true : false;


    SetupDynamicObject(xPhysicalObjectClientUpdate.m_uPhysicalObjectFlags);
}
// match: 0x015348B0
// Sniper2_ClientEntity_PhysicalObject::OnApplyDamage
void Sniper2_ClientEntity_PhysicalObject::OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &xDamage, const bool bJustDied)
{
    if (ShouldCreateDamageEffect(xDamage))
    {
        Asura_Vector_3 xImpactPosition;
        Asura_Vector_3 xImpactDirection;
        Asura_Vector_3 xImpactNormal;

        xDamage.GetPointOfImpact(xImpactPosition);
        xDamage.GetDirection(xImpactDirection);
        xDamage.GetNormal(xImpactNormal);








        Sniper2_CollisionFX_System::RegisterEntityEffectFromLOSTest(xImpactPosition, xImpactDirection, xImpactNormal, xDamage.GetCollisionTypeHash(), xDamage.GetAttackerGuid(), GetGuid(), xDamage.GetSurfaceHash(), xDamage.GetAttachmentID());

    }
}
// match: 0x01534C80
// Sniper2_ClientEntity_PhysicalObject::ApplyExitEffect
void Sniper2_ClientEntity_PhysicalObject::ApplyExitEffect(const Sniper2_EntityDamage_ApplyExit_ToEntity &xExitEffect)
{
    if (ShouldCreateDamageEffect(xExitEffect))
    {
        Asura_Vector_3 xImpactPosition;
        Asura_Vector_3 xImpactDirection;
        Asura_Vector_3 xImpactNormal;

        xExitEffect.GetPointOfImpact(xImpactPosition);
        xExitEffect.GetDirection(xImpactDirection);
        xExitEffect.GetNormal(xImpactNormal);








        Sniper2_CollisionFX_System::RegisterEntityEffectFromLOSTest(xImpactPosition, xImpactDirection, xImpactNormal, xExitEffect.GetCollisionTypeHash(), xExitEffect.GetAttackerGuid(), GetGuid(), xExitEffect.GetSurfaceHash(), -1);

    }
}
// match: 0x01534E70
// Sniper2_ClientEntity_PhysicalObject::GetObjectSpaceMarkerPoint
bool Sniper2_ClientEntity_PhysicalObject::GetObjectSpaceMarkerPoint(const unsigned int uMarkerPointHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientation) const
{
    const Asura_Skin_Instance &xShapeInstance = GetSkinInstance();
    Asura_Animation *pxAnimation = xShapeInstance.GetAnimation();

    if (pxAnimation->GetMarkerLocationFromHash(uMarkerPointHash, pxPosition, pxOrientation, true, -1))
    {
        const Asura_Animation *pxRootAnimation = pxAnimation;

        Asura_Quat xInverseObjectOrientation;


        while (pxRootAnimation->GetParent())
        {
            pxRootAnimation = pxRootAnimation->GetParent();
        }


        xInverseObjectOrientation = pxRootAnimation->GetOrientQuat();
        xInverseObjectOrientation.Invert();


        if (pxOrientation)
        {
            Asura_Quat xObjectSpaceOrientation;
            Asura_Quat xWorldSpaceOrientation;

            xWorldSpaceOrientation.FromMatrix(*pxOrientation);
            xObjectSpaceOrientation = xWorldSpaceOrientation * xInverseObjectOrientation;
            xObjectSpaceOrientation.ToMatrix(*pxOrientation);
        }



        if (!pxPosition)
        {
            return true;
        }
        else
        {
            const Asura_Vector_3 &xObjectPosition = pxRootAnimation->GetPosition();
            Asura_Vector_3 xTempPosition = *pxPosition - xObjectPosition;

            *pxPosition = xInverseObjectOrientation.RotateVector(xTempPosition);
            return true;
        }
    }
    else
    {
        return false;
    }
}
// match: 0x01535150
// Sniper2_ClientEntity_PhysicalObject::GetWorldSpaceMarkerPoint
bool Sniper2_ClientEntity_PhysicalObject::GetWorldSpaceMarkerPoint(const unsigned int uMarkerPointHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientation) const
{
    const Asura_Skin_Instance &xShapeInstance = GetSkinInstance();
    Asura_Animation *pxAnimation = xShapeInstance.GetAnimation();

    return pxAnimation ? pxAnimation->GetMarkerLocationFromHash(uMarkerPointHash, pxPosition, pxOrientation, true, -1) : false;
}
// match: 0x01535210
// Sniper2_ClientEntity_PhysicalObject::GetControllingPhysicsObject
Asura_Physics_Object *Sniper2_ClientEntity_PhysicalObject::GetControllingPhysicsObject() const
{
    if (m_pxDynamicObject)
    {
        return m_pxDynamicObject;
    }

    Sniper2_ServerEntity_PhysicalObject *pxServerEntity = Sniper2_ServerEntity_PhysicalObject::FindEntity(GetGuid());
    if (pxServerEntity)
    {
        return pxServerEntity->GetPhysicsObject();
    }

    return NULL;
}
// match: 0x015352B0
// Sniper2_ClientEntity_PhysicalObject::TeleportTo
void Sniper2_ClientEntity_PhysicalObject::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_pxDynamicObject)
    {
        m_pxDynamicObject->TeleportTo(xPosition);
        m_pxDynamicObject->SetOrientation(xOrientation, false);
        m_pxDynamicObject->ZeroMomentum();
    }

    PARENT_ASURA::TeleportTo(xPosition, xOrientation);
}































































































































































// match: 0x01535370
// Sniper2_ClientEntity_PhysicalObject::GetCurrentPosition
const Asura_Vector_3 &Sniper2_ClientEntity_PhysicalObject::GetCurrentPosition() const
{
    if (GetParentGuid() != ASURA_GUID_UNREGISTERED)
    {
        return PARENT_ASURA::GetCurrentPosition();
    }



    const bool bNoInterpolator = m_pxPosAndOriInterpolator == NULL;



    if (CanCurrentlyUseMoves() && m_pxMovementSystem->IsMoveInProgress())
    {
        const Asura_Move *pxCurrentMove = m_pxMovementSystem->GetCurrentMove();
        if (pxCurrentMove->GetPositionUsage() == Asura_Move::POSITION_SET_DIRECTLY)
        {
            m_pxMovementSystem->GetCurrentMovePosition(m_xCurrentPosition);
            return m_xCurrentPosition;
        }
    }



    if (m_pxDynamicObject == NULL)
    {
        m_xCurrentPosition = PARENT_ASURA::GetCurrentPosition();
    }
    else if (bNoInterpolator)
    {
        m_xCurrentPosition = m_pxDynamicObject->GetPosition();
    }
    else if (!IsRagDollAsleep())
    {


        if (m_uCurrentPositionFrameStamp != Asura_Timers::GetFrameNumber())
        {
            Asura_Vector_3 xLastPos(m_xCurrentPosition);

            m_uCurrentPositionFrameStamp = Asura_Timers::GetFrameNumber();

            m_pxPosAndOriInterpolator->GetCurrentPosition(m_xCurrentPosition, m_xCurrentVelocity);

            if (DoesntUpdateRemotePositionWhenDeadAndIsDead())
            {
                m_xCurrentPosition.x = xLastPos.x;
                m_xCurrentPosition.z = xLastPos.z;
            }
        }
    }

    return m_xCurrentPosition;
}
// match: 0x01535780
// Sniper2_ClientEntity_PhysicalObject::GetCurrentOrientation
const Asura_Matrix_3x3 &Sniper2_ClientEntity_PhysicalObject::GetCurrentOrientation() const
{
    if (GetParentGuid() != ASURA_GUID_UNREGISTERED)
    {
        return PARENT_ASURA::GetCurrentOrientation();
    }



    const bool bNoInterpolator = m_pxPosAndOriInterpolator == NULL || IsLocalPlayer();



    if (CanCurrentlyUseMoves() && m_pxMovementSystem->IsMoveInProgress())
    {
        const Asura_Move *pxCurrentMove = m_pxMovementSystem->GetCurrentMove();
        if (pxCurrentMove->GetOrientationUsage() == Asura_Move::ORIENTATION_SET_DIRECTLY)
        {
            m_pxMovementSystem->GetCurrentMoveOrientation(m_xCurrentOrientation);
            return m_xCurrentOrientation;
        }
    }



    if (m_pxDynamicObject == NULL)
    {
        m_xCurrentOrientation = PARENT_ASURA::GetCurrentOrientation();
    }
    else if (bNoInterpolator)
    {
        m_xCurrentOrientation = m_pxDynamicObject->GetOrientation();
    }
    else if (!IsRagDollAsleep())
    {


        if (m_uCurrentOrientationFrameStamp != Asura_Timers::GetFrameNumber())
        {
            m_uCurrentOrientationFrameStamp = Asura_Timers::GetFrameNumber();

            m_pxPosAndOriInterpolator->GetCurrentOrientation(m_xCurrentOrientation);
        }
    }

    return m_xCurrentOrientation;
}
// match: 0x01535AF0
// Sniper2_ClientEntity_PhysicalObject::GetCurrentVelocity
void Sniper2_ClientEntity_PhysicalObject::GetCurrentVelocity(Asura_Vector_3 &xVelocity) const
{



    const bool bNoInterpolator = m_pxPosAndOriInterpolator == NULL;



    if (CanCurrentlyUseMoves() && m_pxMovementSystem->IsMoveInProgress())
    {
        const Asura_Move *pxCurrentMove = m_pxMovementSystem->GetCurrentMove();
        if (pxCurrentMove->GetPositionUsage() == Asura_Move::POSITION_SET_DIRECTLY)
        {
            m_pxMovementSystem->GetCurrentMoveVelocity(xVelocity);
            return;
        }
    }



    if (m_pxDynamicObject == NULL)
    {
        PARENT_ASURA::GetCurrentVelocity(xVelocity);
    }
    else if (bNoInterpolator)
    {
        xVelocity = m_pxDynamicObject->GetLinVelocity();
    }
    else if (!IsRagDollAsleep())
    {


        if (m_uCurrentPositionFrameStamp != Asura_Timers::GetFrameNumber())
        {
            Asura_Vector_3 xLastPos(m_xCurrentPosition);

            m_uCurrentPositionFrameStamp = Asura_Timers::GetFrameNumber();

            m_pxPosAndOriInterpolator->GetCurrentPosition(m_xCurrentPosition, m_xCurrentVelocity);

            if (DoesntUpdateRemotePositionWhenDeadAndIsDead())
            {
                m_xCurrentPosition.x = xLastPos.x;
                m_xCurrentPosition.z = xLastPos.z;
            }
        }

        xVelocity = m_xCurrentVelocity;
    }
}
// match: 0x01535E60
// Sniper2_ClientEntity_PhysicalObject::SetIgnoreForSurfaceReorientation
void Sniper2_ClientEntity_PhysicalObject::SetIgnoreForSurfaceReorientation(bool bIgnore)
{
    m_bIgnoreForSurfaceReorientation = bIgnore;

    if (m_pxDynamicObject)
    {
        if (m_bIgnoreForSurfaceReorientation)
        {
            m_pxDynamicObject->SetPolyFlagsToReturnForActorCollision(m_pxDynamicObject->GetPolyFlagsToReturnForActorCollision() | 0x80);
        }
        else
        {
            m_pxDynamicObject->SetPolyFlagsToReturnForActorCollision(m_pxDynamicObject->GetPolyFlagsToReturnForActorCollision() & ~0x80);
        }
    }
}
// match: 0x01535F30
// Sniper2_ClientEntity_PhysicalObject::CanUseForSurfaceReorientation
bool Sniper2_ClientEntity_PhysicalObject::CanUseForSurfaceReorientation(unsigned int uGuid)
{
    const Sniper2_ClientEntity_PhysicalObject *const pxPhysicalObject = FindEntity(uGuid, true);
    if (pxPhysicalObject)
    {
        return !pxPhysicalObject->IsIgnoredForSurfaceReorientation();
    }

    const Sniper2_ClientEntity_Container *const pxContainerObject = Sniper2_ClientEntity_Container::FindEntity(uGuid);
    if (pxContainerObject)
    {
        return !pxContainerObject->IsIgnoredForSurfaceReorientation();
    }

    return false;
}

// match: 0x01536060
// Sniper2_ClientEntity_PhysicalObject::PostCreateInitialise
void Sniper2_ClientEntity_PhysicalObject::PostCreateInitialise()
{
    m_bIsInitialised = true;
    if (GetSkinInstance().GetAnimation() == NULL)
    {
        SetInvisibleFlag(true);
    }

    if (Sniper2_Settings::IsMultiPlayer() && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY)
    {
        int iRemainingEnemies = Sniper2_Multiplayer_Game::GetRemainingHostileAI();

        if (iRemainingEnemies <= Sniper2_Multiplayer_Game::GetKillTallyAutoTagThreshold() && iRemainingEnemies > 0 && !HasBeenTagged() && IsHostileToPlayer(true))
        {
            ReportTagToPlayerTaggingSystem(this);
        }
    }

    PARENT_ASURA::PostCreateInitialise();
}



// match: 0x01536240
// Sniper2_ClientEntity_PhysicalObject::GetDoBulletCam
bool Sniper2_ClientEntity_PhysicalObject::GetDoBulletCam() const
{
    return GetBulletCamBlueprintHash() != 0;
}
// match: 0x015362A0
// Sniper2_ClientEntity_PhysicalObject::PlaySoundEvent
bool Sniper2_ClientEntity_PhysicalObject::PlaySoundEvent(unsigned int uHashID, float fVol, int *pxHandle, const Asura_Vector_3 *pxSoundPos)
{
    unsigned int uSoundEvent = uHashID;

    if (uSoundEvent)
    {
        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEvent);
        if (pxEvent)
        {
            Asura_Sound_Event_System::PlayEvent(pxEvent, pxHandle, pxSoundPos ? pxSoundPos : &GetCurrentPosition(), fVol, GetGuid(), 1.0f);
            return true;
        }
    }
    return false;
}
// match: 0x015363C0
// Sniper2_ClientEntity_PhysicalObject::InitialiseMovementSystem
bool Sniper2_ClientEntity_PhysicalObject::InitialiseMovementSystem()
{
    if (m_pxMovementSystem == NULL)
    {
        m_pxMovementSystem = new Sniper2_PhysicalObjectMovement_System(*this);

        if (m_pxMovementSystem == NULL)
        {
            ASURA_ASSERT(false, "Failed to create movement-system for this client-side actor.");
            return false;
        }
        else
        {
            new Asura_Move_AnimTemplateAnim<Asura_Move>(*m_pxMovementSystem);
        }
    }

    return true;
}
// match: 0x01536770
// Sniper2_ClientEntity_PhysicalObject::CreateAnimSequenceHandler
Axon_GS2_AnimSequenceData_Handler *Sniper2_ClientEntity_PhysicalObject::CreateAnimSequenceHandler()
{
    return new Sniper2_GS2_AnimSequenceData_Handler;
}
// match: 0x01536820
// Sniper2_ClientEntity_PhysicalObject::GetAnimation
Asura_Animation *Sniper2_ClientEntity_PhysicalObject::GetAnimation() const
{
    return GetAnimationHandler() ? GetAnimationHandler()->GetAnimation() : PARENT_ASURA::GetAnimation();
}
