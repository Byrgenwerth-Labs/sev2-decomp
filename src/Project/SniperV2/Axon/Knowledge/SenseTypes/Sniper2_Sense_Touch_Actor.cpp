#include "Knowledge/SenseTypes/Sniper2_Sense_Touch_Actor.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ServerEntity_Turret.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_Settings.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Asura_Physics_Object.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"






























// match: 0x014CD960
Sniper2_Sense_Touch_Actor::Sniper2_Sense_Touch_Actor(Sniper2_Knowledge_System_Actor *pxKnowledgeSystem)
    : PARENT(pxKnowledgeSystem), m_fPlayerBehindUsTime(0.0f)
{
    m_fSensitivity = 1.0f;
}
// match: 0x014CDAB0
void Sniper2_Sense_Touch_Actor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion;
    xStream >> iChunkVersion;

    ASURA_ASSERTF(iChunkVersion <= ChunkData::CURRENT_VERSION, "ReadFromChunkStream - unhandled chunk version (%d)", iChunkVersion);

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014CDBD0
void Sniper2_Sense_Touch_Actor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<int>(ChunkData::CURRENT_VERSION);


    PARENT::WriteToChunkStream(xStream);

}
// match: 0x014CDC40
void Sniper2_Sense_Touch_Actor::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    PARENT::InitialiseFromBlueprint(xBlueprint);
}
// match: 0x014CDCA0
void Sniper2_Sense_Touch_Actor::Update(const float fTimeslice)
{
    SetTouchDuration(GetActorKnowledgeSystem()->GetSettings().GetMaxAgeForTouch());


    Asura_Hashed_List_Deleter_It<Sniper2_Knowledge> xTouchIter(&m_xTouchList);
    while (!xTouchIter.Done())
    {
        Sniper2_Knowledge *pxKnowledge = xTouchIter.GetCurrent();
        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxKnowledge->GetGuid());
        if (pxActor == NULL || pxActor->IsDead())
        {
            xTouchIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxKnowledge);
        }
        else
        {
            xTouchIter.Next();
        }
    }

    PARENT::Update(fTimeslice);

    FindTouchedEnemies();
}
// match: 0x014CDEA0
bool Sniper2_Sense_Touch_Actor::HandleMessage(const Asura_Message *pxMessage)
{
    return PARENT::HandleMessage(pxMessage);
}
// match: 0x014CDF00
bool Sniper2_Sense_Touch_Actor::ShouldCullTouch(const unsigned int uGuid)
{
    Sniper2_ServerEntity_Actor *pxThreat = Sniper2_ServerEntity_Actor::FindEntity(uGuid);
    if (pxThreat == NULL)
    {
        Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(uGuid);
        if (pxTurret != NULL)
        {
            pxThreat = Sniper2_ServerEntity_Actor::FindEntity(pxTurret->GetOccupierGuid());
        }
    }

    if (pxThreat == NULL) return true;

    Axon_Project_Brain &xBrain = static_cast<Axon_Project_Brain &>(GetActorKnowledgeSystem()->GetBrain());

    if (pxThreat->GetAllegianceBPHashID() == xBrain.GetActor().GetAllegianceBPHashID())
    {
        return true;
    }

    return PARENT::ShouldCullTouch(uGuid);
}
// match: 0x014CE010
Sniper2_Knowledge_System_Actor *Sniper2_Sense_Touch_Actor::GetActorKnowledgeSystem()
{
    return static_cast<Sniper2_Knowledge_System_Actor *>(GetKnowledgeSystem());
}
// match: 0x014CE060
void Sniper2_Sense_Touch_Actor::FindTouchedEnemies()
{
    Sniper2_ServerEntity_Actor &xOwnerActor = GetActorKnowledgeSystem()->GetOwnerActor();

    const Asura_Physics_ObjectCollisionReport *pxCollisionReports = xOwnerActor.GetPhysicsObject() ? xOwnerActor.GetPhysicsObject()->GetObjectCollisionReportList() : NULL;
    while (pxCollisionReports != NULL)
    {
        Sniper2_ServerEntity_Actor *pxEntity = Sniper2_ServerEntity_Actor::FindEntity(pxCollisionReports->GetEntityGuid());
        if (pxEntity != NULL)
        {
            if (!ShouldCullTouch(pxCollisionReports->GetEntityGuid()))
            {
                AddTouchToKnowledge(pxEntity, xOwnerActor);
            }
        }

        pxCollisionReports = pxCollisionReports->GetNextReport();
    }
}


// match: 0x014CE1E0
void Sniper2_Sense_Touch_Actor::AddTouchToKnowledge(const Sniper2_ServerEntity_Actor *const pxTargetEntity, const Sniper2_ServerEntity_Actor &xOwnerActor)
{
    ASURA_ASSERT(pxTargetEntity, "AddTouchToKnowledge() - passed in an invalid Threat ServerActor Ptr.");
    if (pxTargetEntity == NULL) return;

    Asura_Vector_3 xDirection = pxTargetEntity->GetPosition() - xOwnerActor.GetPosition();
    float fDistToThreat = xDirection.Normalise();

    AddTouchData(pxTargetEntity->GetGuid(), pxTargetEntity->GetClassification(), 0.0f, pxTargetEntity->GetPosition(), xDirection, DAMAGE_TYPE_DAMAGE, fDistToThreat);
}
// match: 0x014CE4B0
Sniper2_Knowledge *Sniper2_Sense_Touch_Actor::CalculateBestTouchKnowledge()
{
    Sniper2_ServerEntity_Actor &xOurActor = GetActorKnowledgeSystem()->GetOwnerActor();

    Sniper2_Knowledge *pxBestKnowledge = NULL;
    float fClosestThreatSQ = LargeFloat;

    for (Asura_Hashed_List_It<Sniper2_Knowledge> xIt(GetList(), true); !xIt.Done(); xIt.Next())
    {
        Sniper2_Knowledge *pxKnowledge = xIt.GetCurrent();

        if (pxBestKnowledge == NULL)
        {
            pxBestKnowledge = pxKnowledge;
        }
        else if (pxBestKnowledge->m_uTypeInformation == 0 && pxKnowledge->m_uTypeInformation != 0)
        {


            pxBestKnowledge = pxKnowledge;
            fClosestThreatSQ = LargeFloat;
        }
        else if (pxBestKnowledge->m_uTypeInformation == pxKnowledge->m_uTypeInformation)
        {

            float fDistanceSQ = (pxKnowledge->m_xPosition - xOurActor.GetPosition()).MagnitudeSquared();
            if (fClosestThreatSQ > fDistanceSQ)
            {
                fClosestThreatSQ = fDistanceSQ;
                pxBestKnowledge = pxKnowledge;
            }
        }
    }

    return pxBestKnowledge;
}
// match: 0x014CE6A0
void Sniper2_Sense_Touch_Actor::TargetingPrioritiesChanged()
{
    for (Asura_Hashed_List_It<Sniper2_Knowledge> xIt(GetList(), true); !xIt.Done(); xIt.Next())
    {
        Sniper2_Knowledge *pxKnowledge = xIt.GetCurrent();

        if (pxKnowledge != NULL)
        {
            pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxKnowledge->m_uSourceGuid);
        }
    }
}
// match: 0x014CE7B0
void Sniper2_Sense_Touch_Actor::AddNewKnowledgeToList(Sniper2_Knowledge *pxKnowledge)
{



    if (pxKnowledge == NULL) return;
    if (GetList()->FindEntity(pxKnowledge->GetGuid(), true) != NULL) return;
    m_xTouchList.AddToList(pxKnowledge, true);
}
