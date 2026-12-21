#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing_Actor.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Knowledge/Sniper2_Knowledge_Settings.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ServerEntity_Turret.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_AddKnowledge.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_RemoveKnowledge.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad_Infantry.h"
#include "Core/Axon_Project_System.h"
// guess: a static of this unit: the PDB gives a copy to this module and Sniper2_Sense_Vision_Actor.obj only, and every header both read is read by other modules too
// data: 0x01A334DC
static float dbg_fCappedPropagationKnowledgeTime = 240.0f;

































// match: 0x014C9270
Sniper2_Sense_Hearing_Actor::Sniper2_Sense_Hearing_Actor(Sniper2_Knowledge_System_Actor *pxKnowledgeSystem)
    : PARENT(pxKnowledgeSystem)
{
    m_fSensitivity = 1.0f;
}
// match: 0x014C93B0
void Sniper2_Sense_Hearing_Actor::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    PARENT::InitialiseFromBlueprint(xBlueprint);


}
// match: 0x014C9410
void Sniper2_Sense_Hearing_Actor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    PARENT::ReadFromChunkStream(xStream);

    ASURA_ASSERTF(iVersion == ChunkData::CURRENT_CHUNK_VERSION, "ReadFromChunkStream() - unhandled chunk version (%d)", iVersion);
}
// match: 0x014C9530
void Sniper2_Sense_Hearing_Actor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << ChunkData::CURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x014C95A0
bool Sniper2_Sense_Hearing_Actor::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage->GetMsgID() == SNIPER2_MSGID_ADD_KNOWLEDGE)
    {
        const Sniper2_Message_AddKnowledge *pxData = static_cast<const Sniper2_Message_AddKnowledge *>(pxMessage->GetData());
        if (pxData != NULL && pxData->GetSenseType() == AXON_SENSE_TYPE_HEARING)
        {
            const unsigned int uResolvedGuid = GetActorKnowledgeSystem()->GetResolvedGuid(pxData->GetSourceGuid());

            unsigned short usClassification = 0;
            Asura_Vector_3 xPosition(Asura_Maths::ZeroVector3);
            Asura_Vector_3 xEyePosition(Asura_Maths::ZeroVector3);
            Asura_Vector_3 xUsToThreatVec(Asura_Maths::ZeroVector3);
            float fUsToThreatDist = LargeFloat;


            if (GetActorKnowledgeSystem()->GetClassificationAndPositions(uResolvedGuid, usClassification, xPosition, xEyePosition, xUsToThreatVec, fUsToThreatDist))
            {
                Sniper2_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
                if (pxKnowledge != NULL)
                {
                    pxKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Sniper2_Knowledge>::GetNewKnowledgeID();
                    pxKnowledge->m_uSourceGuid = uResolvedGuid;
                    pxKnowledge->m_uSourceClassification = usClassification;
                    pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_HEARING;
                    pxKnowledge->m_uTypeInformation = pxData->GetKnowledgeType();
                    pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
                    pxKnowledge->m_fAge = 0.0f;
                    pxKnowledge->m_fAgeSinceCurrent = 0.0f;
                    pxKnowledge->m_fAgeForOwnKnowledge = LargeFloat;
                    pxKnowledge->m_fThreatValue = pxData->GetThreatValue();
                    pxKnowledge->m_xPosition = GetPositionOffsetForSoundType(xPosition, pxKnowledge->m_uTypeInformation);
                    pxKnowledge->m_xFootPosition = xPosition;
                    pxKnowledge->m_xDirection = xUsToThreatVec;
                    pxKnowledge->m_fDistance = fUsToThreatDist;
                    pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                    pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(uResolvedGuid);
                    pxKnowledge->m_uPropagatedFrom = ASURA_GUID_UNREGISTERED;


                    GetList()->AddToList(pxKnowledge, true);
                }
            }

            return true;
        }
    }
    else
    if (pxMessage->GetMsgID() == SNIPER2_MSGID_REMOVE_KNOWLEDGE)
    {
        const Sniper2_Message_RemoveKnowledge *pxData = static_cast<const Sniper2_Message_RemoveKnowledge *>(pxMessage->GetData());
        if (pxData != NULL && pxData->GetSenseType() == AXON_SENSE_TYPE_HEARING)
        {
            const unsigned int uGuidToRemoveFromKnowledge = GetActorKnowledgeSystem()->GetResolvedGuid(pxData->GetSourceGuid());

            Asura_List_It<Sniper2_Knowledge> xKnowledgeIt(GetList());
            while (!xKnowledgeIt.Done())
            {
                Sniper2_Knowledge *pxKnowledge = xKnowledgeIt.GetCurrent();
                if (pxKnowledge != NULL && pxKnowledge->m_uSourceGuid == uGuidToRemoveFromKnowledge)
                {
                    GetActorKnowledgeSystem()->DestroyKnowledge(pxKnowledge);
                    xKnowledgeIt.DeleteCurrent();
                }
                else
                {
                    xKnowledgeIt.Next();
                }
            }
            return true;
        }
    }

    return PARENT::HandleMessage(pxMessage);
}
// match: 0x014C9C20
// Sniper2_Sense_Hearing_Actor::Update
void Sniper2_Sense_Hearing_Actor::Update(const float fTimeslice)
{
    if (!GetActorKnowledgeSystem()) return;

    GetActorKnowledgeSystem()->UpdatePositionAndDirection(m_xPosition, m_xDirection);

    const bool bShouldDiscardOldKnowledge = GetActorKnowledgeSystem()->ShouldDiscardOldKnowledge();

    Asura_List_It<Sniper2_Knowledge> xExistingKnowledgeIt(GetList());
    while (!xExistingKnowledgeIt.Done())
    {
        Sniper2_Knowledge *pxExistingKnowledge = xExistingKnowledgeIt.GetCurrent();
        if (pxExistingKnowledge != NULL)
        {
            pxExistingKnowledge->m_fThreatValue = -1.0f;
        }
        xExistingKnowledgeIt.Next();
    }

    Asura_ConstIterator_List<Asura_Collection_LinkedList<Axon_Project_Sound_Registry::ProjectSoundEntry *>, Axon_Project_Sound_Registry::ProjectSoundEntry *, Asura_CollectionNode_DoublyLinkedList_Base<Axon_Project_Sound_Registry::ProjectSoundEntry *> > xSoundEntryIter = Axon_Project_System::GetProjectSoundRegistry()->GetEntries().BeginIteration();
    while (xSoundEntryIter.IsIterating())
    {
        const Axon_Project_Sound_Registry::ProjectSoundEntry *pxEntry = xSoundEntryIter.GetData();
        xSoundEntryIter.Next();
        if (ShouldCullSound(pxEntry))
        {
            continue;
        }

        Asura_Vector_3 xDirection = pxEntry->m_xPosition - m_xPosition;
        const float fDistance = xDirection.Normalise();

        Sniper2_Knowledge *pxExistingKnowledge = FindExistingKnowledgeForUpdate(pxEntry->m_uSourceGuid, pxEntry->m_uSoundType, pxEntry->m_uProjectData);
        if (pxExistingKnowledge != NULL)
        {
            pxExistingKnowledge->m_fAge = 0.0f;
            pxExistingKnowledge->m_fAgeSinceCurrent = 0.0f;
            pxExistingKnowledge->m_fAgeForOwnKnowledge = 0.0f;
            pxExistingKnowledge->m_fThreatValue = 0.0f;
            pxExistingKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
            pxExistingKnowledge->m_uPropagatedFrom = ASURA_GUID_UNREGISTERED;
            pxExistingKnowledge->m_uActualSource = pxEntry->m_uActualEntity;

            pxExistingKnowledge->m_xPosition = GetPositionOffsetForSoundType(pxEntry->m_xPosition, pxEntry->m_uSoundType);
            pxExistingKnowledge->m_xFootPosition = pxEntry->m_xPosition;
            pxExistingKnowledge->m_fDistance = fDistance;
            pxExistingKnowledge->m_xDirection = xDirection;

            if (pxExistingKnowledge->m_uPropagatedFrom == ASURA_GUID_UNREGISTERED && (pxExistingKnowledge->m_uTypeInformation == AXON_SOUND_TYPE_GUNFIRE || pxExistingKnowledge->m_uTypeInformation == SNIPER2_SOUND_TYPE_SNIPER_FIRE) && ((pxExistingKnowledge->m_fAgeForOwnKnowledge > GetActorKnowledgeSystem()->GetSettings().GetKnowledgePropagationTime() && dbg_fCappedPropagationKnowledgeTime > pxExistingKnowledge->m_fAgeForOwnKnowledge) || (pxExistingKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT && pxExistingKnowledge->m_fAgeSinceCurrent > GetActorKnowledgeSystem()->GetSettings().GetKnowledgePropagationTime())))
            {
                Sniper2_ServerEntity_Squad_Infantry *pxSquad = GetActorKnowledgeSystem()->GetProjectBrain().GetSquad();
                if (pxSquad != NULL && pxSquad->IsValidTarget(pxExistingKnowledge))
                {
                    pxSquad->AddTargetKnowledge(pxExistingKnowledge, GetActorKnowledgeSystem()->GetOwnerActor().GetGuid());
                }
            }
        }
        else
        {
            Sniper2_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
            if (pxKnowledge != NULL)
            {
                pxKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Sniper2_Knowledge>::GetNewKnowledgeID();
                pxKnowledge->m_uSourceGuid = pxEntry->m_uSourceGuid;
                pxKnowledge->m_uSourceClassification = pxEntry->m_uClassification;
                pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_HEARING;
                pxKnowledge->m_uTypeInformation = pxEntry->m_uSoundType;
                pxKnowledge->m_fAge = 0.0f;
                pxKnowledge->m_fAgeSinceCurrent = 0.0f;
                pxKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                pxKnowledge->m_xPosition = GetPositionOffsetForSoundType(pxEntry->m_xPosition, pxEntry->m_uSoundType);
                pxKnowledge->m_xFootPosition = pxEntry->m_xPosition;
                pxKnowledge->m_xDirection = xDirection;
                pxKnowledge->m_fDistance = fDistance;
                pxKnowledge->m_fTimer = 0.0f;
                pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                pxKnowledge->m_fThreatValue = 0.0f;
                pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxEntry->m_uSourceGuid);
                pxKnowledge->m_uPropagatedFrom = ASURA_GUID_UNREGISTERED;
                pxKnowledge->m_uSourceUniqueID = pxEntry->m_uProjectData;
                pxKnowledge->m_uActualSource = pxEntry->m_uActualEntity;
                m_xSoundList.AddToList(pxKnowledge, true);
                if (pxKnowledge->m_uTypeInformation == AXON_SOUND_TYPE_EXPLOSION)
                {
                    GetActorKnowledgeSystem()->GetProjectBrain().GetActor().PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_EXPLOSION);
                }
            }
        }
    }

    xExistingKnowledgeIt.Restart();
    while (!xExistingKnowledgeIt.Done())
    {
        bool bNextRequired = true;
        Sniper2_Knowledge *pxExistingKnowledge = xExistingKnowledgeIt.GetCurrent();
        if (pxExistingKnowledge != NULL && pxExistingKnowledge->m_fThreatValue == -1.0f)
        {
            pxExistingKnowledge->m_fAge += fTimeslice;
            pxExistingKnowledge->m_fAgeSinceCurrent += fTimeslice;
            pxExistingKnowledge->m_fAgeForOwnKnowledge += fTimeslice;

            if (pxExistingKnowledge->m_uStateInformation != Sniper2_Knowledge::STATE_INFO_DONT_CARE)
            {
                pxExistingKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
            }

            bool bDestroyKnowledgeForDeadActor = false;
            Sniper2_ServerEntity_Actor *pxSourceActor = Sniper2_ServerEntity_Actor::FindEntity(pxExistingKnowledge->m_uSourceGuid);
            if (pxSourceActor != NULL && pxSourceActor->IsDead())
            {
                bDestroyKnowledgeForDeadActor = true;
            }

            pxExistingKnowledge->m_fThreatValue = 0.0f;
            const bool bDestroyOldKnowledge = bShouldDiscardOldKnowledge && pxExistingKnowledge->m_fAge > GetActorKnowledgeSystem()->GetSettings().GetMaxAgeForHearing();
            if (bDestroyOldKnowledge || bDestroyKnowledgeForDeadActor)
            {
                xExistingKnowledgeIt.DeleteCurrent();
                m_pxKnowledgeSystem->DestroyKnowledge(pxExistingKnowledge);
                bNextRequired = false;
            }

            if (pxExistingKnowledge != NULL && pxExistingKnowledge->m_uPropagatedFrom == ASURA_GUID_UNREGISTERED && (pxExistingKnowledge->m_uTypeInformation == AXON_SOUND_TYPE_GUNFIRE || pxExistingKnowledge->m_uTypeInformation == SNIPER2_SOUND_TYPE_SNIPER_FIRE) && ((pxExistingKnowledge->m_fAgeForOwnKnowledge > GetActorKnowledgeSystem()->GetSettings().GetKnowledgePropagationTime() && dbg_fCappedPropagationKnowledgeTime > pxExistingKnowledge->m_fAgeForOwnKnowledge) || (pxExistingKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT && pxExistingKnowledge->m_fAgeSinceCurrent > GetActorKnowledgeSystem()->GetSettings().GetKnowledgePropagationTime())))
            {
                Sniper2_ServerEntity_Squad_Infantry *pxSquad = GetActorKnowledgeSystem()->GetProjectBrain().GetSquad();
                if (pxSquad != NULL && pxSquad->IsValidTarget(pxExistingKnowledge))
                {
                    pxSquad->AddTargetKnowledge(pxExistingKnowledge, GetActorKnowledgeSystem()->GetOwnerActor().GetGuid());
                }
            }
        }
        if (bNextRequired) xExistingKnowledgeIt.Next();
    }
}



























// match: 0x014CA830
bool Sniper2_Sense_Hearing_Actor::ShouldCullOnRange(unsigned int uSoundType, float fDistanceToSoundSquared)
{
    const float fRange = GetActorKnowledgeSystem()->GetSettings().GetRangeForSoundType(uSoundType);
    if (fDistanceToSoundSquared > fRange * fRange) return true;
    return false;
}
// match: 0x014CA8C0
bool Sniper2_Sense_Hearing_Actor::ShouldCullOnSource(unsigned int uSoundType, unsigned int uSourceGuid)
{
    if (uSoundType != SNIPER2_SOUND_TYPE_GRENADE && uSourceGuid == GetActorKnowledgeSystem()->GetOwnerActor().GetGuid()) return true;





    Sniper2_ServerEntity_PhysicalObject *pxPhysObj = Sniper2_ServerEntity_Actor::FindEntity(uSourceGuid);
    if (pxPhysObj == NULL)
    {
        Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(uSourceGuid);
        if (pxTurret != NULL)
        {
            pxPhysObj = Sniper2_ServerEntity_Actor::FindEntity(pxTurret->GetOccupierGuid());
        }
        else
        {

            pxPhysObj = Sniper2_ServerEntity_Vehicle::FindEntity(uSourceGuid);
        }
    }

    if (pxPhysObj != NULL)
    {
        if (uSoundType != SNIPER2_SOUND_TYPE_GRENADE)
        {
            if (pxPhysObj->GetAllegianceBPHashID() == GetActorKnowledgeSystem()->GetOwnerActor().GetAllegianceBPHashID())
            {
                return true;
            }
        }
    }

    return false;
}

// match: 0x014CAA10
Sniper2_Knowledge_System_Actor *Sniper2_Sense_Hearing_Actor::GetActorKnowledgeSystem()
{
    return static_cast<Sniper2_Knowledge_System_Actor *>(m_pxKnowledgeSystem);
}
// match: 0x014CAA50
// Sniper2_Sense_Hearing_Actor::CalculateBestHearingKnowledge
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::CalculateBestHearingKnowledge()
{
    Sniper2_Knowledge *pxBestKnowledge = NULL;

    for (Asura_List_It<Sniper2_Knowledge> xIt(GetList()); !xIt.Done(); xIt.Next())
    {
        Sniper2_Knowledge *pxKnowledge = xIt.GetCurrent();

        if (pxKnowledge->m_uTypeInformation == AXON_SOUND_TYPE_RICOCHET || pxKnowledge->m_uTypeInformation == SNIPER2_SOUND_TYPE_SNIPER_RICOCHET)
        {
            continue;
        }

        if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_DONT_CARE)
        {
            continue;
        }

        if (GetActorKnowledgeSystem()->ShouldIgnoreKnowledge(pxKnowledge))
        {
            continue;
        }

        if (pxBestKnowledge == NULL)
        {
            pxBestKnowledge = pxKnowledge;
        }
        else if (pxBestKnowledge->m_bPriorityTarget != pxKnowledge->m_bPriorityTarget)
        {
            pxBestKnowledge = pxBestKnowledge->m_bPriorityTarget ? pxBestKnowledge : pxKnowledge;
        }
        else if (pxBestKnowledge->m_uTypeInformation != pxKnowledge->m_uTypeInformation)
        {
            switch (pxKnowledge->m_uTypeInformation)
            {
            case AXON_SOUND_TYPE_GUNFIRE:
            case SNIPER2_SOUND_TYPE_SNIPER_FIRE:
                if (pxBestKnowledge->m_uTypeInformation != AXON_SOUND_TYPE_GUNFIRE && pxBestKnowledge->m_uTypeInformation != SNIPER2_SOUND_TYPE_SNIPER_FIRE)
                {
                    pxBestKnowledge = pxKnowledge;
                }
                else
                {
                    if (pxBestKnowledge->m_fAge > pxKnowledge->m_fAge)
                    {
                        pxBestKnowledge = pxKnowledge;
                    }
                }
                break;

            default:
                if (pxBestKnowledge->m_uTypeInformation != AXON_SOUND_TYPE_GUNFIRE && pxBestKnowledge->m_uTypeInformation != SNIPER2_SOUND_TYPE_SNIPER_FIRE)
                {
                    if (pxBestKnowledge->m_fAge > pxKnowledge->m_fAge)
                    {
                        pxBestKnowledge = pxKnowledge;
                    }
                }
                break;
            }
        }
        else if (pxBestKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_HISTORICAL && pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT)
        {
            pxBestKnowledge = pxKnowledge;
        }
        else
        {
            if (pxBestKnowledge->m_fAge > pxKnowledge->m_fAge)
            {
                pxBestKnowledge = pxKnowledge;
            }
        }
    }

    if (pxBestKnowledge == NULL)
    {
        return GetMostRecentRicochet();
    }

    return pxBestKnowledge;
}


















// match: 0x014CACF0
void Sniper2_Sense_Hearing_Actor::TargetingPrioritiesChanged()
{
    for (Asura_List_It<Sniper2_Knowledge> xIt(GetList()); !xIt.Done(); xIt.Next())
    {
        Sniper2_Knowledge *pxKnowledge = xIt.GetCurrent();
        if (pxKnowledge != NULL)
        {
            pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxKnowledge->m_uSourceGuid);
        }
    }
}


// match: 0x014CADE0
// Sniper2_Sense_Hearing_Actor::FindExistingKnowledgeForUpdate
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::FindExistingKnowledgeForUpdate(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID)
{
    if (uSoundType == SNIPER2_SOUND_TYPE_SNIPER_FIRE)
    {
        return FindExistingKnowledge(uSourceGuid, uSoundType, uUniqueID);
    }
    else if (uSoundType == AXON_SOUND_TYPE_GUNFIRE)
    {
        for (Asura_List_It<Sniper2_Knowledge> xSoundListIter(GetList()); !xSoundListIter.Done(); xSoundListIter.Next())
        {
            Sniper2_Knowledge *pxCurrent = xSoundListIter.GetCurrent();
            if (pxCurrent != NULL && pxCurrent->GetGuid() == uSourceGuid && pxCurrent->m_uTypeInformation == AXON_SOUND_TYPE_GUNFIRE)
            {
                return pxCurrent;
            }
        }
    }
    else if (uSoundType == SNIPER2_SOUND_TYPE_GRENADE)
    {
        for (Asura_List_It<Sniper2_Knowledge> xSoundListIter(GetList()); !xSoundListIter.Done(); xSoundListIter.Next())
        {
            Sniper2_Knowledge *pxCurrent = xSoundListIter.GetCurrent();
            if (pxCurrent != NULL && pxCurrent->m_uTypeInformation == SNIPER2_SOUND_TYPE_GRENADE)
            {
                return pxCurrent;
            }
        }
    }
    else if (uSoundType == SNIPER2_SOUND_TYPE_SNIPER_RICOCHET || uSoundType == AXON_SOUND_TYPE_RICOCHET)
    {
        for (Asura_List_It<Sniper2_Knowledge> xSoundListIter(GetList()); !xSoundListIter.Done(); xSoundListIter.Next())
        {
            Sniper2_Knowledge *pxCurrent = xSoundListIter.GetCurrent();
            if (pxCurrent != NULL && (pxCurrent->m_uTypeInformation == AXON_SOUND_TYPE_RICOCHET || pxCurrent->m_uTypeInformation == SNIPER2_SOUND_TYPE_SNIPER_RICOCHET))
            {
                return pxCurrent;
            }
        }
    }
    else
    {
        for (Asura_List_It<Sniper2_Knowledge> xSoundListIter(GetList()); !xSoundListIter.Done(); xSoundListIter.Next())
        {
            Sniper2_Knowledge *pxCurrent = xSoundListIter.GetCurrent();
            if (pxCurrent != NULL)
            {
                if (pxCurrent->GetGuid() != uSourceGuid)
                {
                    continue;
                }
                else
                {
                    if (pxCurrent->m_uTypeInformation == SNIPER2_SOUND_TYPE_SNIPER_FIRE || pxCurrent->m_uTypeInformation == AXON_SOUND_TYPE_GUNFIRE || pxCurrent->m_uTypeInformation == SNIPER2_SOUND_TYPE_GRENADE || pxCurrent->m_uTypeInformation == SNIPER2_SOUND_TYPE_SNIPER_RICOCHET || pxCurrent->m_uTypeInformation == AXON_SOUND_TYPE_RICOCHET)
                    {
                        continue;
                    }
                    else
                    {
                        return pxCurrent;
                    }
                }
            }
        }
    }

    return NULL;
}








// match: 0x014CB150
// Sniper2_Sense_Hearing_Actor::FindExistingKnowledge
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::FindExistingKnowledge(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID)
{
    Sniper2_Knowledge *pxBestKnowledge = NULL;

    Asura_List_It<Sniper2_Knowledge> xSoundListIter(GetList());
    for (; !xSoundListIter.Done(); xSoundListIter.Next())
    {
        Sniper2_Knowledge *pxKnowledge = xSoundListIter.GetCurrent();

        if (pxKnowledge != NULL && (uSourceGuid == ASURA_GUID_UNREGISTERED || pxKnowledge->m_uSourceGuid == uSourceGuid) && (uSoundType == 0 || pxKnowledge->m_uTypeInformation == uSoundType) && (uUniqueID == 0 || pxKnowledge->m_uSourceUniqueID == uUniqueID))
        {
            if (uSoundType == 0 && (pxKnowledge->m_uTypeInformation == AXON_SOUND_TYPE_RICOCHET || pxKnowledge->m_uTypeInformation == SNIPER2_SOUND_TYPE_SNIPER_RICOCHET))
            {
                continue;
            }

            if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_DONT_CARE)
            {
                continue;
            }

            if (GetActorKnowledgeSystem()->ShouldIgnoreKnowledge(pxKnowledge))
            {
                continue;
            }

            if (pxBestKnowledge == NULL)
            {
                pxBestKnowledge = pxKnowledge;
            }
            else if (pxBestKnowledge->m_bPriorityTarget != pxKnowledge->m_bPriorityTarget)
            {
                pxBestKnowledge = pxBestKnowledge->m_bPriorityTarget ? pxBestKnowledge : pxKnowledge;
            }
            else if (pxBestKnowledge->m_uTypeInformation != pxKnowledge->m_uTypeInformation)
            {
                switch (pxKnowledge->m_uTypeInformation)
                {
                case AXON_SOUND_TYPE_GUNFIRE:
                case SNIPER2_SOUND_TYPE_SNIPER_FIRE:
                    if (pxBestKnowledge->m_uTypeInformation != AXON_SOUND_TYPE_GUNFIRE && pxBestKnowledge->m_uTypeInformation != SNIPER2_SOUND_TYPE_SNIPER_FIRE)
                    {
                        pxBestKnowledge = pxKnowledge;
                    }
                    else
                    {
                        if (pxBestKnowledge->m_fAge > pxKnowledge->m_fAge)
                        {
                            pxBestKnowledge = pxKnowledge;
                        }
                    }
                    break;

                default:
                    if (pxBestKnowledge->m_uTypeInformation != AXON_SOUND_TYPE_GUNFIRE && pxBestKnowledge->m_uTypeInformation != SNIPER2_SOUND_TYPE_SNIPER_FIRE)
                    {
                        if (pxBestKnowledge->m_fAge > pxKnowledge->m_fAge)
                        {
                            pxBestKnowledge = pxKnowledge;
                        }
                    }
                    break;
                }
            }
            else if (pxBestKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_HISTORICAL && pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT)
            {
                pxBestKnowledge = pxKnowledge;
            }
            else
            {
                if (pxBestKnowledge->m_fAge > pxKnowledge->m_fAge)
                {
                    pxBestKnowledge = pxKnowledge;
                }
            }
        }
    }

    return pxBestKnowledge;
}























// match: 0x014CB460
const Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::GetLastInterestingSound()
{
    const Sniper2_Knowledge *pxBestKnowledge = NULL;
    Asura_List_ConstIt<Sniper2_Knowledge> xHearingIter(GetList());
    for (; !xHearingIter.Done(); xHearingIter.Next())
    {
        const Sniper2_Knowledge *pxKnowledge = xHearingIter.GetCurrent();
        if (pxKnowledge != NULL)
        {
            if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_DONT_CARE)
            {
                continue;
            }

            if (pxKnowledge->m_uTypeInformation == SNIPER2_SOUND_TYPE_ENVIRONMENTAL)
            {
                continue;
            }

            if (GetActorKnowledgeSystem()->ShouldIgnoreKnowledge(pxKnowledge))
            {
                continue;
            }

            if (pxBestKnowledge == NULL)
            {
                pxBestKnowledge = pxKnowledge;
            }
            else if (pxBestKnowledge->m_fAge > pxKnowledge->m_fAge)
            {
                pxBestKnowledge = pxKnowledge;
            }
        }
    }
    return pxBestKnowledge;
}
// match: 0x014CB5B0
bool Sniper2_Sense_Hearing_Actor::DoesHaveMoreRecentKnowledgeOf(unsigned int uGuid, float fAge)
{
    Asura_List_ConstIt<Sniper2_Knowledge> xHearingIter(GetList());

    while (!xHearingIter.Done())
    {
        const Sniper2_Knowledge *pxKnowledge = xHearingIter.GetCurrent();

        if (pxKnowledge->GetGuid() == uGuid)
        {
            if (fAge > pxKnowledge->m_fAge)
            {
                return true;
            }
        }

        xHearingIter.Next();
    }

    return false;
}
// match: 0x014CB6B0
// Sniper2_Sense_Hearing_Actor::AddNewKnowledgeToList
void Sniper2_Sense_Hearing_Actor::AddNewKnowledgeToList(Sniper2_Knowledge *pxKnowledge)
{
    Sniper2_Knowledge_System_Actor *pxKnowledgeSystem = GetActorKnowledgeSystem();

    bool bExists = false;

    Sniper2_Knowledge *pxExistingKnowledge = NULL;

    Asura_List_It<Sniper2_Knowledge> xSoundIter(GetList());

    while (!xSoundIter.Done())
    {
        Sniper2_Knowledge *pxIterKnowledge = xSoundIter.GetCurrent();

        if (pxKnowledge->m_uSourceGuid == pxIterKnowledge->m_uSourceGuid)
        {
            pxExistingKnowledge = pxIterKnowledge;
            bExists = true;
            break;
        }

        xSoundIter.Next();
    }

    if (bExists)
    {
        pxExistingKnowledge->m_uSourceGuid = pxKnowledge->GetGuid();
        pxExistingKnowledge->m_uSourceClassification = pxKnowledge->m_uSourceClassification;
        pxExistingKnowledge->m_iSenseID = pxKnowledge->m_iSenseID;
        pxExistingKnowledge->m_uTypeInformation = pxKnowledge->m_uTypeInformation;
        pxExistingKnowledge->m_uStateInformation = pxKnowledge->m_uStateInformation;
        pxExistingKnowledge->m_fAge = 0.0f;
        pxExistingKnowledge->m_fThreatValue = 0.0f;
        pxExistingKnowledge->m_fAgeForOwnKnowledge = pxKnowledge->m_fAgeForOwnKnowledge;
        pxExistingKnowledge->m_xPosition = pxKnowledge->m_xPosition;
        pxExistingKnowledge->m_xFootPosition = pxKnowledge->m_xFootPosition;
        pxExistingKnowledge->m_xDirection = pxKnowledge->m_xPosition - pxKnowledgeSystem->GetOwnerActor().GetPosition();
        pxExistingKnowledge->m_fDistance = pxExistingKnowledge->m_xDirection.Normalise();
        pxExistingKnowledge->m_fTimer = 0.0f;
        pxExistingKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxKnowledge->GetGuid());
        pxExistingKnowledge->m_uPropagatedFrom = pxKnowledge->m_uPropagatedFrom;
    }
    else
    {
        Sniper2_Knowledge *pxNewKnowledge = m_pxKnowledgeSystem->CreateKnowledge();

        if (pxKnowledge != NULL)
        {
            pxNewKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Sniper2_Knowledge>::GetNewKnowledgeID();
            pxNewKnowledge->m_uSourceGuid = pxKnowledge->GetGuid();
            pxNewKnowledge->m_uSourceClassification = pxKnowledge->m_uSourceClassification;
            pxNewKnowledge->m_iSenseID = pxKnowledge->m_iSenseID;
            pxNewKnowledge->m_uTypeInformation = pxKnowledge->m_uTypeInformation;
            pxNewKnowledge->m_uStateInformation = pxKnowledge->m_uStateInformation;
            pxNewKnowledge->m_fAge = 0.0f;
            pxNewKnowledge->m_fThreatValue = 0.0f;
            pxNewKnowledge->m_fAgeForOwnKnowledge = pxKnowledge->m_fAgeForOwnKnowledge;
            pxNewKnowledge->m_xPosition = pxKnowledge->m_xPosition;
            pxNewKnowledge->m_xFootPosition = pxKnowledge->m_xFootPosition;
            pxNewKnowledge->m_xDirection = pxKnowledge->m_xDirection;
            pxNewKnowledge->m_fDistance = pxKnowledge->m_fDistance;
            pxNewKnowledge->m_fTimer = 0.0f;
            pxNewKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxKnowledge->GetGuid());
            pxNewKnowledge->m_uPropagatedFrom = pxKnowledge->m_uPropagatedFrom;

            m_xSoundList.AddToList(pxNewKnowledge, true);
        }
    }
}

// match: 0x014CBAC0
unsigned int Sniper2_Sense_Hearing_Actor::GetNumberOfSoundsInTime(float fTime, unsigned int uSoundType)
{
    unsigned int uCount = 0;
    Asura_List_It<Sniper2_Knowledge> xSoundIter(GetList());
    while (!xSoundIter.Done())
    {
        Sniper2_Knowledge *pxIterKnowledge = xSoundIter.GetCurrent();

        if (pxIterKnowledge->m_uTypeInformation == uSoundType || uSoundType == 0)
        {
            if (pxIterKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_DONT_CARE)
            { // RULE-EXCEPTION: R17, the target's empty then-branch (jne past a jmp to the Next call) and the line table's gap over this block need it

            }
            else if (fTime > pxIterKnowledge->m_fAge)
            {
                ++uCount;
            }
        }

        xSoundIter.Next();
    }

    return uCount;
}
// match: 0x014CBBE0
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::GetMostRecentRicochet()
{
    Sniper2_Knowledge *pxRegularRicochet = GetMostRecentSoundByType(AXON_SOUND_TYPE_RICOCHET);
    Sniper2_Knowledge *pxSniperRicochet = GetMostRecentSoundByType(SNIPER2_SOUND_TYPE_SNIPER_RICOCHET);
    if (pxRegularRicochet != NULL && pxSniperRicochet != NULL)
    {
        return pxSniperRicochet->m_fAge > pxRegularRicochet->m_fAge ? pxRegularRicochet : pxSniperRicochet;
    }
    else if (pxRegularRicochet != NULL)
    {
        return pxRegularRicochet;
    }
    else if (pxSniperRicochet != NULL)
    {
        return pxSniperRicochet;
    }

    return NULL;
}

// match: 0x014CBCC0
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::GetMostRecentSoundByType(unsigned int uSoundType)
{
    Sniper2_Knowledge *pxBestKnowledge = NULL;
    Asura_List_It<Sniper2_Knowledge> xSoundIter(GetList());
    while (!xSoundIter.Done())
    {
        Sniper2_Knowledge *pxIterKnowledge = xSoundIter.GetCurrent();

        if (pxIterKnowledge->m_uTypeInformation == uSoundType || uSoundType == 0)
        {
            if (pxIterKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_DONT_CARE)
            { // RULE-EXCEPTION: R17, the target's empty then-branch (jne past a jmp to the Next call) and the line table's gap over this block need it

            }
            else if (pxBestKnowledge == NULL)
            {
                pxBestKnowledge = pxIterKnowledge;
            }
            else if (pxBestKnowledge->m_fAge > pxIterKnowledge->m_fAge)
            {
                pxBestKnowledge = pxIterKnowledge;
            }
        }

        xSoundIter.Next();
    }

    return pxBestKnowledge;
}
// match: 0x014CBDF0
void Sniper2_Sense_Hearing_Actor::DestroyAllKnowledgeExcept(Sniper2_Knowledge *pxKnowledgeToKeep)
{
    Asura_List_It<Sniper2_Knowledge> xSoundListIter(&m_xSoundList);
    while (!xSoundListIter.Done())
    {
        Sniper2_Knowledge *pxToDelete = xSoundListIter.GetCurrent();
        if (pxToDelete != NULL)
        {
            if (pxToDelete != pxKnowledgeToKeep)
            {
                xSoundListIter.DeleteCurrent();
                m_pxKnowledgeSystem->DestroyKnowledge(pxToDelete);
            }
            else
            {
                xSoundListIter.Next();
            }
        }
    }
}
