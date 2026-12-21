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
// stop: incomplete: per-frame sound-registry processing, knowledge ageing and squad propagation not yet reconstructed
void Sniper2_Sense_Hearing_Actor::Update(const float fTimeslice)
{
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
// stop: incomplete: best-knowledge selection not yet reconstructed
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::CalculateBestHearingKnowledge() {
    return NULL;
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
// stop: incomplete: existing-knowledge lookup for update not yet reconstructed
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::FindExistingKnowledgeForUpdate(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID)
{
    return NULL;
}







































































// match: 0x014CB150
// stop: incomplete: existing-knowledge lookup and scoring not yet reconstructed
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::FindExistingKnowledge(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID)
{
    return NULL;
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
// stop: incomplete: knowledge update/creation and list insertion not yet reconstructed
void Sniper2_Sense_Hearing_Actor::AddNewKnowledgeToList(Sniper2_Knowledge *pxKnowledge) {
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
