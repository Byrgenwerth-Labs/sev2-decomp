#include "Knowledge/SenseTypes/Sniper2_Sense_Vision_Actor.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Knowledge/Sniper2_Knowledge_Settings.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_StringBuffer.h"
#include "Debugging/Asura_Assert.h"
#include "Interface/Asura_CommandConsole.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_AddKnowledge.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_RemoveKnowledge.h"
#include "Entity/StaticMessages/Rewards/Asura_Message_TriggerRewardEvent.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad_Infantry.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_BrainInterface.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"


// data: 0x01A3368C
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A33690
static const wchar_t *szCONSOLE_VARNAME_AIACTORRENDERFRUSTA = L"AI.Actor.Render.Frusta";
// data: 0x01A33694
static float dbg_fCappedPropagationKnowledgeTime = 240.0f;
// data: 0x01A33698
static float dbg_fMagicJustBelowThresholdValue = 5.0f;
// data: 0x01E62740
static bool g_bRenderFrusta = false;
// data: 0x01E62741
static bool dvs_bBoundingBoxOnly = false;

















































// match: 0x014CF4A0
Sniper2_Sense_Vision_Actor::Sniper2_ActorThreatInfo::Sniper2_ActorThreatInfo()
    : m_uActorGuid(ASURA_GUID_UNREGISTERED), m_uActorCarriedGuid(ASURA_GUID_UNREGISTERED), m_usClassification(0), m_xFootPosition(Asura_Maths::ZeroVector3), m_xEyePosition(Asura_Maths::ZeroVector3), m_xDirection(Asura_Maths::ZeroVector3), m_fDistance(0.0f), m_xVelocity(Asura_Maths::ZeroVector3), m_uAllegianceBP(0), m_fPlayerLightValue(0.0f), m_uFlags(0)
{
}
// match: 0x014CF5A0
void Sniper2_Sense_Vision_Actor::Sniper2_ActorThreatInfo::Initialise(const Sniper2_ServerEntity_Actor *pxThreatActor, const Asura_Vector_3 &xOurPosition)
{
    if (pxThreatActor != NULL)
    {
        m_uActorGuid = pxThreatActor->GetGuid();
        m_usClassification = pxThreatActor->GetClassification();
        m_xFootPosition = pxThreatActor->GetPosition();

        if (!pxThreatActor->GetMarkerLocationFromHash(0x2FBC62, &m_xEyePosition, NULL, true, -1, true))
        {
            m_xEyePosition = m_xFootPosition;
            m_xEyePosition.y -= 1.0f;
        }

        m_xDirection = m_xEyePosition - xOurPosition;
        m_fDistance = m_xDirection.Normalise();
        m_xVelocity = pxThreatActor->GetVelocity();

        m_uAllegianceBP = pxThreatActor->GetAllegianceBPHashID();

        m_bDead = pxThreatActor->IsDead();
        m_bProne = pxThreatActor->IsProned();
        m_bCrouched = pxThreatActor->IsCrouching();

        if (pxThreatActor->IsPlayer())
        {
            m_bInvisible = Sniper2_Cheat_System::IsCheatActive(0xB902289B);
            m_bIsPlayer = true;
        }
        else
        {
            m_bInvisible = false;
            m_bIsPlayer = false;
        }

        if (m_bIsPlayer)
        {
            m_fPlayerLightValue = pxThreatActor->GetPlayerLightValue();
        }


        const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(m_uActorGuid);
        if (pxClient != NULL)
        {

            m_uActorCarriedGuid = pxClient->GetCarryingBodyGuid();

            Sniper2_CoverState eCoverState = pxClient->GetCoverState(false);





            m_bInCover = eCoverState != SNIPER2_COVER_NONE && eCoverState != SNIPER2_COVER_EMERGED_TOP && eCoverState != SNIPER2_COVER_EMERGED_LEFT && eCoverState != SNIPER2_COVER_EMERGED_RIGHT && eCoverState != SNIPER2_COVER_END_EXIT && eCoverState != SNIPER2_COVER_BEGIN_ENTER;
        }
    }
}







// match: 0x014CFB70
void Sniper2_Sense_Vision_Actor::AddConsoleCmdsAndVars()
{

    Asura_CommandConsole::AddVar(szCONSOLE_VARNAME_AIACTORRENDERFRUSTA, &g_bRenderFrusta);



    Asura_CommandConsole::AddVar(L"AI.LOS.BBOnly", &dvs_bBoundingBoxOnly);

}
// match: 0x014CFBE0
Sniper2_Sense_Vision_Actor::Sniper2_Sense_Vision_Actor(Sniper2_Knowledge_System_Actor *pxKnowledge)
    : PARENT(pxKnowledge)
{

    m_fTanFovX = m_fTanFovYUp = m_fTanFovYDown = 3.07768345f;
    m_fRange = 100.0f;
}
// match: 0x014CFD10
Sniper2_Sense_Vision_Actor::~Sniper2_Sense_Vision_Actor()
{
}

// match: 0x014CFD70
void Sniper2_Sense_Vision_Actor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion;
    xStream >> iChunkVersion;

    ASURA_ASSERT(iChunkVersion <= ChunkData::CURRENT_CHUNK_VERSION, "Unsupported chunk version");

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014CFE80
void Sniper2_Sense_Vision_Actor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << ChunkData::CURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x014CFEF0
void Sniper2_Sense_Vision_Actor::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{






    PARENT::InitialiseFromBlueprint(xBlueprint);

    SetFieldOfView(0);
}
// match: 0x014CFF60
bool Sniper2_Sense_Vision_Actor::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage->GetMsgID() == SNIPER2_MSGID_ADD_KNOWLEDGE)
    {
        const Sniper2_Message_AddKnowledge *pxData = static_cast<const Sniper2_Message_AddKnowledge *>(pxMessage->GetData());
        if (pxData != NULL && pxData->GetSenseType() == AXON_SENSE_TYPE_VISION)
        {


            const unsigned int uResolvedGuid = GetActorKnowledgeSystem()->GetResolvedGuid(pxData->GetSourceGuid());

            unsigned short usClassification = 0;
            Asura_Vector_3 xPosition(Asura_Maths::ZeroVector3);
            Asura_Vector_3 xEyePosition(Asura_Maths::ZeroVector3);
            Asura_Vector_3 xUsToThreatVec(Asura_Maths::ZeroVector3);
            float fUsToThreatDist = LargeFloat;


            if (GetActorKnowledgeSystem()->GetClassificationAndPositions(uResolvedGuid, usClassification, xPosition, xEyePosition, xUsToThreatVec, fUsToThreatDist))
            {
                Sniper2_Knowledge *pxExistingKnowledge = m_xVisionList.FindEntity(uResolvedGuid, true);
                if (pxExistingKnowledge != NULL)
                {
                    pxExistingKnowledge->m_uTypeInformation = pxData->GetKnowledgeType();
                    pxExistingKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
                    pxExistingKnowledge->m_fAge = 0.0f;
                    pxExistingKnowledge->m_fAgeSinceCurrent = 0.0f;

                    pxExistingKnowledge->m_fThreatValue = pxData->GetThreatValue();
                    pxExistingKnowledge->m_xPosition = xEyePosition;
                    pxExistingKnowledge->m_xFootPosition = xPosition;
                    pxExistingKnowledge->m_xDirection = xUsToThreatVec;
                    pxExistingKnowledge->m_fDistance = fUsToThreatDist;
                    pxExistingKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                    pxExistingKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(uResolvedGuid);
                }
                else
                {
                    Sniper2_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
                    if (pxKnowledge != NULL)
                    {
                        pxKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Sniper2_Knowledge>::GetNewKnowledgeID();
                        pxKnowledge->m_uSourceGuid = uResolvedGuid;
                        pxKnowledge->m_uSourceClassification = usClassification;
                        pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_VISION;
                        pxKnowledge->m_uTypeInformation = pxData->GetKnowledgeType();
                        pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
                        pxKnowledge->m_fAge = 0.0f;
                        pxKnowledge->m_fAgeSinceCurrent = 0.0f;
                        pxKnowledge->m_fAgeForOwnKnowledge = LargeFloat;
                        pxKnowledge->m_fThreatValue = pxData->GetThreatValue();
                        pxKnowledge->m_xPosition = xEyePosition;
                        pxKnowledge->m_xFootPosition = xPosition;
                        pxKnowledge->m_xDirection = xUsToThreatVec;
                        pxKnowledge->m_fDistance = fUsToThreatDist;
                        pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                        pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(uResolvedGuid);
                        pxKnowledge->m_uPropagatedFrom = ASURA_GUID_UNREGISTERED;


                        m_xVisionList.AddToList(pxKnowledge, true);
                    }
                }
            }

            return true;
        }
    }
    else if (pxMessage->GetMsgID() == SNIPER2_MSGID_REMOVE_KNOWLEDGE)
    {
        const Sniper2_Message_RemoveKnowledge *pxData = static_cast<const Sniper2_Message_RemoveKnowledge *>(pxMessage->GetData());
        if (pxData != NULL && pxData->GetSenseType() == AXON_SENSE_TYPE_VISION)
        {
            const unsigned int uGuidToRemoveFromKnowledge = GetActorKnowledgeSystem()->GetResolvedGuid(pxData->GetSourceGuid());

            Sniper2_Knowledge *pxKnowledge = m_xVisionList.FindEntity(uGuidToRemoveFromKnowledge, true);
            if (pxKnowledge != NULL)
            {
                m_xVisionList.RemoveFromList(pxKnowledge);
                GetActorKnowledgeSystem()->DestroyKnowledge(pxKnowledge);
            }
            return true;
        }
    }

    return false;
}


// match: 0x014D0510
void Sniper2_Sense_Vision_Actor::Update(const float fTimeslice)
{
    Sniper2_Knowledge_System_Actor *pxKnowledgeSystem = GetActorKnowledgeSystem();
    ASURA_ASSERT(pxKnowledgeSystem, "Someone really should change this pointer to a reference if there's no way it can be NULL...\n");

    if (pxKnowledgeSystem == NULL) return;

    pxKnowledgeSystem->UpdatePositionAndDirection(m_xPosition, m_xDirection);

    const bool bShouldDiscardOldKnowledge = pxKnowledgeSystem->ShouldDiscardOldKnowledge();



    unsigned int uCurrentTarget = ASURA_GUID_UNREGISTERED;
    if (pxKnowledgeSystem->GetProjectBrain().GetAlertState() == SNIPER2_ALERT_STATE_AGGRESSIVE)
    {
        Sniper2_Knowledge *pxCurrentBestKnowledge = pxKnowledgeSystem->GetBestKnowledge();
        if (pxCurrentBestKnowledge != NULL)
        {
            uCurrentTarget = pxCurrentBestKnowledge->m_uSourceGuid;
        }
    }

    PARENT::Update(fTimeslice);

    Sniper2_ServerEntity_Actor &xOurActor = pxKnowledgeSystem->GetOwnerActor();


    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_Actor> xIt(Sniper2_ServerEntity_Actor::GetList(), true); !xIt.Done(); xIt.Next())
    {
        const Sniper2_ServerEntity_Actor *const pxThreatActor = xIt.GetCurrent();


        if (pxThreatActor == NULL || !pxThreatActor->IsEntityActive()) continue;
        if (pxThreatActor->GetGuid() == xOurActor.GetGuid()) continue;




        if (pxThreatActor->GetAllegianceBPHashID() == xOurActor.GetAllegianceBPHashID() && !pxThreatActor->IsDead()) continue;


        Sniper2_ActorThreatInfo xThreatInfo;
        xThreatInfo.Initialise(pxThreatActor, m_xPosition);
        if (uCurrentTarget == xThreatInfo.m_uActorGuid)
        {
            xThreatInfo.m_bCurrentTarget = true;
        }


        Sniper2_Knowledge *pxExistingKnowledge = m_xVisionList.FindEntity(xThreatInfo.m_uActorGuid, true);
        if (pxExistingKnowledge != NULL)
        {

            pxExistingKnowledge->m_fAge += fTimeslice;
            pxExistingKnowledge->m_fAgeSinceCurrent += fTimeslice;
            pxExistingKnowledge->m_fAgeForOwnKnowledge += fTimeslice;

            switch (pxExistingKnowledge->m_uStateInformation)
            {
                case Sniper2_Knowledge::STATE_INFO_NOT_SET:
                {


                    UpdateKnowledgeNotSet(pxExistingKnowledge, xThreatInfo);
                    break;
                }
                case Sniper2_Knowledge::STATE_INFO_CURRENT:
                {

                    UpdateKnowledgeCanSee(pxExistingKnowledge, xThreatInfo);
                    break;
                }
                case Sniper2_Knowledge::STATE_INFO_HISTORICAL:
                {

                    UpdateKnowledgeCantSee(pxExistingKnowledge, xThreatInfo);
                    break;
                }
                case Sniper2_Knowledge::STATE_INFO_DONT_CARE:
                {



                    if (pxExistingKnowledge->m_uTypeInformation != TYPE_INFO_DEAD)
                    {
                        m_xVisionList.RemoveFromList(pxExistingKnowledge);
                        GetActorKnowledgeSystem()->DestroyKnowledge(pxExistingKnowledge);

                        pxExistingKnowledge = NULL;


                        Sniper2_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
                        UpdateKnowledgeNew(pxKnowledge, xThreatInfo);
                    }
                    break;
                }
                default:
                {

                    ASURA_ASSERT(0, "Unhandled vision knowledge type!\n");
                }
            }





















            if (pxExistingKnowledge != NULL && pxExistingKnowledge->m_uPropagatedFrom == ASURA_GUID_UNREGISTERED && ((pxExistingKnowledge->m_fAgeForOwnKnowledge > pxKnowledgeSystem->GetSettings().GetKnowledgePropagationTime() && dbg_fCappedPropagationKnowledgeTime > pxExistingKnowledge->m_fAgeForOwnKnowledge) || (pxExistingKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT && pxExistingKnowledge->m_fAgeSinceCurrent > pxKnowledgeSystem->GetSettings().GetKnowledgePropagationTime())))
            {
                Sniper2_ServerEntity_Squad_Infantry *pxSquad = pxKnowledgeSystem->GetProjectBrain().GetInterface().GetSquad();
                if (pxSquad != NULL && pxSquad->IsValidTarget(pxExistingKnowledge))
                {







                    pxSquad->AddTargetKnowledge(pxExistingKnowledge, xOurActor.GetGuid());
                }
            }





            if (pxExistingKnowledge != NULL && bShouldDiscardOldKnowledge && pxExistingKnowledge->m_fAge > pxKnowledgeSystem->GetSettings().GetMaxAgeForVision())
            {
                m_xVisionList.RemoveFromList(pxExistingKnowledge);
                GetActorKnowledgeSystem()->DestroyKnowledge(pxExistingKnowledge);
            }
        }
        else
        {

            Sniper2_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
            UpdateKnowledgeNew(pxKnowledge, xThreatInfo);
        }
    }
}
// match: 0x014D0C70
void Sniper2_Sense_Vision_Actor::PerFrameUpdate(const float fTimeslice)
{
    PARENT::PerFrameUpdate(fTimeslice);

    Sniper2_Knowledge_System_Actor *pxKnowledgeSystem = GetActorKnowledgeSystem();
    if (pxKnowledgeSystem == NULL) return;

    pxKnowledgeSystem->UpdatePositionAndDirection(m_xPosition, m_xDirection);

    Asura_Vector_3 xOurPosition(m_xPosition);

    Asura_Hashed_List_It<Sniper2_Knowledge> xIt(GetList(), true);
    while (!xIt.Done())
    {
        Sniper2_Knowledge *pxKnowledge = xIt.GetCurrent();



        if (pxKnowledge != NULL && pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT)
        {
            Sniper2_ServerEntity_Actor *pxThreatActor = Sniper2_ServerEntity_Actor::FindEntity(pxKnowledge->m_uSourceGuid);
            if (pxThreatActor != NULL)
            {
                Sniper2_ActorThreatInfo xThreatInfo;
                xThreatInfo.Initialise(pxThreatActor, xOurPosition);

                if (xThreatInfo.m_bDead)
                {
                    pxKnowledge->m_uTypeInformation = TYPE_INFO_DEAD;
                    pxKnowledge->m_fThreatValue = 0.0f;
                    pxKnowledge->m_fAge = 0.0f;
                }
                else if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT)
                {


                    const float fNewScore = ScoreActor(xThreatInfo, pxKnowledge);


                    pxKnowledge->m_fThreatValue = fNewScore;
                    pxKnowledge->m_xPosition = xThreatInfo.m_xEyePosition;
                    pxKnowledge->m_xFootPosition = xThreatInfo.m_xFootPosition;
                    pxKnowledge->m_fDistance = xThreatInfo.m_fDistance;
                    pxKnowledge->m_xDirection = xThreatInfo.m_xDirection;
                    pxKnowledge->m_fAge = 0.0f;
                    pxKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                }
            }
        }




































        xIt.Next();
    }
}



// match: 0x014D0F60
void Sniper2_Sense_Vision_Actor::UpdateKnowledgeCanSee(Sniper2_Knowledge *&pxKnowledge, const Sniper2_ActorThreatInfo &xThreatInfo)
{
    const float fThreatCanSeeThreshold = GetActorKnowledgeSystem()->GetSettings().GetVisionThreatCanSeeThreshold();



    float fNewScore = ScoreActor(xThreatInfo, pxKnowledge);




    if (xThreatInfo.m_bCurrentTarget && fNewScore < fThreatCanSeeThreshold)
    {
        if (GetActorKnowledgeSystem()->GetSettings().GetVisionCurrentTargetRange() > xThreatInfo.m_fDistance)
        {
            fNewScore = fThreatCanSeeThreshold;
        }
    }



    if (xThreatInfo.m_bDead && xThreatInfo.m_uAllegianceBP != GetActorKnowledgeSystem()->GetProjectBrain().GetActor().GetAllegianceBPHashID())
    {
        m_xVisionList.RemoveFromList(pxKnowledge);
        GetActorKnowledgeSystem()->DestroyKnowledge(pxKnowledge);
    }
    else
    if (fNewScore >= fThreatCanSeeThreshold || (fNewScore > 0.0f && xThreatInfo.m_bDead))
    {
        pxKnowledge->m_fThreatValue = fNewScore;
        if (ShouldCullOnLOS(xThreatInfo))
        {
            pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
        }
        else if (xThreatInfo.m_bDead)
        {
            pxKnowledge->m_uTypeInformation = TYPE_INFO_DEAD;
            pxKnowledge->m_fThreatValue = 0.0f;
            pxKnowledge->m_fAge = 0.0f;
        }
        else
        {

            pxKnowledge->m_xPosition = xThreatInfo.m_xEyePosition;
            pxKnowledge->m_xFootPosition = xThreatInfo.m_xFootPosition;
            pxKnowledge->m_fDistance = xThreatInfo.m_fDistance;
            pxKnowledge->m_xDirection = xThreatInfo.m_xDirection;
            pxKnowledge->m_fAge = 0.0f;
            pxKnowledge->m_fAgeForOwnKnowledge = 0.0f;
        }
    }
    else
    {

        pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
        pxKnowledge->m_fThreatValue = fNewScore;
    }

}


// match: 0x014D1240
void Sniper2_Sense_Vision_Actor::UpdateKnowledgeCantSee(Sniper2_Knowledge *&pxKnowledge, const Sniper2_ActorThreatInfo &xThreatInfo)
{
    const float fThreatCanSeeThreshold = GetActorKnowledgeSystem()->GetSettings().GetVisionThreatCanSeeThreshold();
    const float fMaxTimer = GetActorKnowledgeSystem()->GetSettings().GetVisionThreatCanSeeTimer();



    float fNewScore = ScoreActor(xThreatInfo, pxKnowledge);

    if (pxKnowledge->m_fTimer != fSNIPER2_KNOWLEDGE_INVALID_TIMER)
    {
        if (pxKnowledge->m_fThreatValue > fThreatCanSeeThreshold)
        {
            pxKnowledge->m_fTimer -= pxKnowledge->m_fThreatValue - fThreatCanSeeThreshold;
        }
        else
        {
            pxKnowledge->m_fTimer += fThreatCanSeeThreshold - pxKnowledge->m_fThreatValue;
        }
    }



    if (xThreatInfo.m_bDead && xThreatInfo.m_uAllegianceBP != GetActorKnowledgeSystem()->GetProjectBrain().GetActor().GetAllegianceBPHashID())
    {
        m_xVisionList.RemoveFromList(pxKnowledge);
        GetActorKnowledgeSystem()->DestroyKnowledge(pxKnowledge);

    }
    else
    if (fNewScore >= fThreatCanSeeThreshold || (fNewScore > 0.0f && xThreatInfo.m_bDead))
    {



        if (xThreatInfo.m_bDead)
        {
            pxKnowledge->m_uTypeInformation = TYPE_INFO_DEAD;
            pxKnowledge->m_fThreatValue = 0.0f;
            if (!ShouldCullOnLOS(xThreatInfo))
            {
                pxKnowledge->m_fAge = 0.0f;
                pxKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                pxKnowledge->m_uPropagatedFrom = ASURA_GUID_UNREGISTERED;
            }
        }
        else if (ShouldCullOnLOS(xThreatInfo))
        {
            pxKnowledge->m_fThreatValue = fThreatCanSeeThreshold - dbg_fMagicJustBelowThresholdValue;
            if (pxKnowledge->m_fTimer > fMaxTimer)
            {
                pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
            }
        }
        else
        {
            if (pxKnowledge->m_fTimer == fSNIPER2_KNOWLEDGE_INVALID_TIMER)
            {
                pxKnowledge->m_fTimer = fMaxTimer;
                pxKnowledge->m_fThreatValue = fNewScore;
            }
            else
            {
                pxKnowledge->m_fThreatValue = fNewScore;
                if (pxKnowledge->m_fTimer <= 0.0f)
                {
                    pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                    pxKnowledge->m_xPosition = xThreatInfo.m_xEyePosition;
                    pxKnowledge->m_xFootPosition = xThreatInfo.m_xFootPosition;
                    pxKnowledge->m_fDistance = xThreatInfo.m_fDistance;
                    pxKnowledge->m_xDirection = xThreatInfo.m_xDirection;
                    pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                    pxKnowledge->m_fAge = 0.0f;
                    pxKnowledge->m_fAgeSinceCurrent = 0.0f;
                    pxKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                    pxKnowledge->m_uPropagatedFrom = ASURA_GUID_UNREGISTERED;
                }
                else if (pxKnowledge->m_fTimer > fMaxTimer)
                {
                    pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                }
            }
        }
    }
    else
    {

        pxKnowledge->m_fThreatValue = fNewScore;
        if (pxKnowledge->m_fTimer > fMaxTimer)
        {
            pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
        }
    }
}


// match: 0x014D1710
void Sniper2_Sense_Vision_Actor::UpdateKnowledgeNotSet(Sniper2_Knowledge *&pxKnowledge, const Sniper2_ActorThreatInfo &xThreatInfo)
{


    if (xThreatInfo.m_bDead && xThreatInfo.m_uAllegianceBP != GetActorKnowledgeSystem()->GetProjectBrain().GetActor().GetAllegianceBPHashID())
    {

        m_xVisionList.RemoveFromList(pxKnowledge);
        GetActorKnowledgeSystem()->DestroyKnowledge(pxKnowledge);
        return;
    }

    const float fThreatCanSeeThreshold = GetActorKnowledgeSystem()->GetSettings().GetVisionThreatCanSeeThreshold();
    const float fMaxTimer = GetActorKnowledgeSystem()->GetSettings().GetVisionThreatCanSeeTimer();



    float fNewScore = ScoreActor(xThreatInfo, pxKnowledge);



    if (pxKnowledge->m_fThreatValue > fThreatCanSeeThreshold)
    {
        pxKnowledge->m_fTimer -= pxKnowledge->m_fThreatValue - fThreatCanSeeThreshold;
    }
    else
    {
        pxKnowledge->m_fTimer += fThreatCanSeeThreshold - pxKnowledge->m_fThreatValue;
    }




    if (fNewScore >= fThreatCanSeeThreshold || (fNewScore > 0.0f && xThreatInfo.m_bDead))
    {



        if (!ShouldCullOnLOS(xThreatInfo))
        {
            if (pxKnowledge->m_fTimer <= 0.0f)
            {
                if (xThreatInfo.m_bDead)
                {
                    pxKnowledge->m_uTypeInformation = TYPE_INFO_DEAD;
                    pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                    pxKnowledge->m_fThreatValue = 0.0f;
                    pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                    pxKnowledge->m_uPropagatedFrom = ASURA_GUID_UNREGISTERED;
                }
                else
                {
                    pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                    pxKnowledge->m_fThreatValue = fNewScore;
                    pxKnowledge->m_xPosition = xThreatInfo.m_xEyePosition;
                    pxKnowledge->m_xFootPosition = xThreatInfo.m_xFootPosition;
                    pxKnowledge->m_fDistance = xThreatInfo.m_fDistance;
                    pxKnowledge->m_xDirection = xThreatInfo.m_xDirection;
                    pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
                    pxKnowledge->m_uPropagatedFrom = ASURA_GUID_UNREGISTERED;
                    pxKnowledge->m_fAge = 0.0f;
                    pxKnowledge->m_fAgeSinceCurrent = 0.0f;
                    pxKnowledge->m_fAgeForOwnKnowledge = 0.0f;
                }
            }
            else
            {
                pxKnowledge->m_fThreatValue = fNewScore;
            }
        }
        else
        {

            pxKnowledge->m_fThreatValue = fThreatCanSeeThreshold - dbg_fMagicJustBelowThresholdValue;
            if (pxKnowledge->m_fTimer > fMaxTimer)
            {
                m_xVisionList.RemoveFromList(pxKnowledge);
                GetActorKnowledgeSystem()->DestroyKnowledge(pxKnowledge);
            }
        }
    }
    else if (pxKnowledge->m_fTimer > fMaxTimer)
    {

        m_xVisionList.RemoveFromList(pxKnowledge);
        GetActorKnowledgeSystem()->DestroyKnowledge(pxKnowledge);
    }
    else
    {
        pxKnowledge->m_fThreatValue = fNewScore;
    }
}




// match: 0x014D1B50
void Sniper2_Sense_Vision_Actor::UpdateKnowledgeNew(Sniper2_Knowledge *&pxKnowledge, const Sniper2_ActorThreatInfo &xThreatInfo)
{
    const float fThreatCanSeeThreshold = GetActorKnowledgeSystem()->GetSettings().GetVisionThreatCanSeeThreshold();
    const float fMaxTimer = GetActorKnowledgeSystem()->GetSettings().GetVisionThreatCanSeeTimer();

    float fRunningScore = ScoreActor(xThreatInfo, pxKnowledge);
    bool bAddToList = false;

    bool bShouldConsider = false;



    if (fRunningScore >= fThreatCanSeeThreshold || (fRunningScore > 0.0f && xThreatInfo.m_bDead))
    {
        bShouldConsider = true;
    }


    if (xThreatInfo.m_bDead && xThreatInfo.m_uAllegianceBP != GetActorKnowledgeSystem()->GetProjectBrain().GetActor().GetAllegianceBPHashID())
    {
        bShouldConsider = false;
    }

    if (bShouldConsider)
    {

        if (!ShouldCullOnLOS(xThreatInfo))
        {

            pxKnowledge = AddKnowledgeToList(xThreatInfo, pxKnowledge);
            if (pxKnowledge != NULL)
            {
                bAddToList = true;
                pxKnowledge->m_fThreatValue = fRunningScore;
                if (xThreatInfo.m_bDead)
                {
                    pxKnowledge->m_uTypeInformation = TYPE_INFO_DEAD;
                    pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                }






                else
                {

                    pxKnowledge->m_uTypeInformation = TYPE_INFO_ENEMY;
                    pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_NOT_SET;
                    pxKnowledge->m_fTimer = fMaxTimer;

                    if (xThreatInfo.m_bIsPlayer)
                    {
                        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_TRIGGER_REWARD_EVENT, sizeof(Asura_Message_TriggerRewardEvent), 0, NULL);
                        if (pxMessage != NULL)
                        {
                            Asura_Message_TriggerRewardEvent *pxData = static_cast<Asura_Message_TriggerRewardEvent *>(pxMessage->GetData());
                            pxData->SetEventHash(0x88DE0FD1);
                            pxMessage->UseGuaranteedDelivery();
                            pxMessage->SetToGuid(xThreatInfo.m_uActorGuid);
                            if (GetActorKnowledgeSystem())
                            {
                                pxMessage->SetFromGuid(GetActorKnowledgeSystem()->GetBrain().GetOwnerGuid());
                            }

                            Asura_Network::Send(pxMessage, true, true);
                        }
                    }
                }
            }
        }
    }

    if (!bAddToList) m_pxKnowledgeSystem->DestroyKnowledge(pxKnowledge);
}
// match: 0x014D1EA0
float Sniper2_Sense_Vision_Actor::ScoreActor(const Sniper2_ActorThreatInfo &xThreatInfo, Sniper2_Knowledge *pxKnowledge)
{
    Sniper2_Knowledge_System_Actor *pxKnowledgeSystem = GetActorKnowledgeSystem();
    if (pxKnowledgeSystem == NULL) { return 0.0f; }







    float fRunningScore = 0.0f;



    if (xThreatInfo.m_bInvisible)
    {





        return 0.0f;
    }


    Asura_Matrix_3x3 xOrientMatrix;
    Asura_Maths::OrientationFromDirection(xOrientMatrix, m_xDirection);
    Asura_Vector_3 xLocalSpacePoint = xOrientMatrix.ApplyTranspose(xThreatInfo.m_xDirection);
    for (unsigned int u = 0; u < GetActorKnowledgeSystem()->GetSettings().GetNumberOfVisionCones(); u++)
    {
        SetFieldOfView(u);

        if (IsPointInFrustum(xLocalSpacePoint) && m_fRange > xThreatInfo.m_fDistance)
        {
            const float fConeDistanceScore = GetActorKnowledgeSystem()->GetSettings().GetScoreForDistance(u, xThreatInfo.m_fDistance);
            fRunningScore += fConeDistanceScore;
        }







    }



    if (xThreatInfo.m_xVelocity.MagnitudeSquared() > 4.0f)
    {
        const float fScoreForMovement = pxKnowledgeSystem->GetSettings().GetScoreForMovement();
        fRunningScore += fScoreForMovement;
    }






    if (!xThreatInfo.m_bDead)
    {

        float fScoreForVisibility = 0.0f;

        if (xThreatInfo.m_bInCover)
        {
            const float fScoreForCover = pxKnowledgeSystem->GetSettings().GetScoreForCover();
            fScoreForVisibility += fScoreForCover;
        }





        else if (xThreatInfo.m_bCrouched)
        {
            fScoreForVisibility += pxKnowledgeSystem->GetSettings().GetScoreForCrouched();
        }





        else if (xThreatInfo.m_bProne)
        {
            fScoreForVisibility += pxKnowledgeSystem->GetSettings().GetScoreForProne();
        }





        else
        {
            fScoreForVisibility += pxKnowledgeSystem->GetSettings().GetScoreForStanding();
        }






        fRunningScore *= fScoreForVisibility;


        if (xThreatInfo.m_bIsPlayer)
        {
            const float fExponent = pxKnowledgeSystem->GetSettings().GetLightLevelExponent();
            const float fMinThreshold = pxKnowledgeSystem->GetSettings().GetLightLevelMinThreshold();
            const float fMaxThreshold = pxKnowledgeSystem->GetSettings().GetLightLevelMaxThreshold();
            const float fScoreDifference = pxKnowledgeSystem->GetSettings().GetLightLevelScoreDifference();

            const float fPlayerLightValue = xThreatInfo.m_fPlayerLightValue;


            float fPlayerLightValueMappedZeroOneRange;
            if (fPlayerLightValue < fMinThreshold)
            {
                fPlayerLightValueMappedZeroOneRange = 0.0f;
            }
            else if (fPlayerLightValue > fMaxThreshold)
            {
                fPlayerLightValueMappedZeroOneRange = 1.0f;
            }
            else
            {
                ASURA_ASSERT(fMinThreshold < fMaxThreshold, "LightLevel Min Threshold should be less than Max Threshold, please check AI Vision ");

                const float fMaxMinusMin = fMaxThreshold > fMinThreshold ? fMaxThreshold - fMinThreshold : 1.0f;
                fPlayerLightValueMappedZeroOneRange = (fPlayerLightValue - fMinThreshold) / fMaxMinusMin;
            }


            const float fMappedPlayerLightValueToPower = Asura_Maths::Power(fPlayerLightValueMappedZeroOneRange, fExponent);


            const float fPlayerLightScoreToSubtract = (1.0f - fMappedPlayerLightValueToPower) * fScoreDifference;







            fRunningScore -= fPlayerLightScoreToSubtract;


            fRunningScore = Asura_Maths::ClampToRange<float>(fRunningScore, 0.0f, LargeFloat);
        }
    }
    else
    {
        if (xThreatInfo.m_fDistance > 20.0f)
        {
            fRunningScore = -1.0f;
        }
    }

    return fRunningScore;
}
// match: 0x014D2620
Sniper2_Knowledge *Sniper2_Sense_Vision_Actor::AddKnowledgeToList(const Sniper2_ActorThreatInfo &xThreatInfo, Sniper2_Knowledge *pxKnowledge)
{

    if (pxKnowledge != NULL)
    {
        pxKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Sniper2_Knowledge>::GetNewKnowledgeID();
        pxKnowledge->m_uSourceGuid = xThreatInfo.m_uActorGuid;
        pxKnowledge->m_uSourceClassification = xThreatInfo.m_usClassification;
        pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_VISION;
        pxKnowledge->m_uTypeInformation = TYPE_INFO_NOT_SET;
        pxKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_NOT_SET;
        pxKnowledge->m_fAge = 0.0f;
        pxKnowledge->m_fAgeSinceCurrent = 0.0f;
        pxKnowledge->m_fAgeForOwnKnowledge = LargeFloat;
        pxKnowledge->m_fThreatValue = 0.0f;
        pxKnowledge->m_xPosition = xThreatInfo.m_xEyePosition;
        pxKnowledge->m_xFootPosition = xThreatInfo.m_xFootPosition;
        pxKnowledge->m_xDirection = xThreatInfo.m_xDirection;
        pxKnowledge->m_fDistance = xThreatInfo.m_fDistance;
        pxKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
        pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(xThreatInfo.m_uActorGuid);
        pxKnowledge->m_uPropagatedFrom = ASURA_GUID_UNREGISTERED;


        m_xVisionList.AddToList(pxKnowledge, true);
    }
    return pxKnowledge;
}
// match: 0x014D27D0
void Sniper2_Sense_Vision_Actor::AddNewKnowledgeToList(Sniper2_Knowledge *pxKnowledge)
{
    Sniper2_Knowledge_System_Actor *pxKnowledgeSystem = GetActorKnowledgeSystem();

    if (pxKnowledgeSystem == NULL)
    {
        return;
    }

    bool bExists = false;

    Sniper2_Knowledge *pxExistingKnowledge = NULL;

    Asura_Hashed_List_It<Sniper2_Knowledge> xVisionIter(GetList(), true);

    while (!xVisionIter.Done())
    {
        Sniper2_Knowledge *pxIterKnowledge = xVisionIter.GetCurrent();

        if (pxKnowledge->m_uSourceGuid == pxIterKnowledge->m_uSourceGuid)
        {
            pxExistingKnowledge = pxIterKnowledge;
            bExists = true;
            break;
        }

        xVisionIter.Next();
    }

    if (bExists)
    {
        pxExistingKnowledge->m_uSourceGuid = pxKnowledge->GetGuid();
        pxExistingKnowledge->m_uSourceClassification = pxKnowledge->m_uSourceClassification;
        pxExistingKnowledge->m_iSenseID = pxKnowledge->m_iSenseID;
        pxExistingKnowledge->m_uTypeInformation = pxKnowledge->m_uTypeInformation;

        pxExistingKnowledge->m_fAge = pxKnowledge->m_fAge;
        pxExistingKnowledge->m_fAgeSinceCurrent = pxKnowledge->m_fAgeSinceCurrent;
        pxExistingKnowledge->m_fAgeForOwnKnowledge = pxKnowledge->m_fAgeForOwnKnowledge;
        pxExistingKnowledge->m_fThreatValue = 0.0f;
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
            pxNewKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
            pxNewKnowledge->m_fAge = pxKnowledge->m_fAge;
            pxNewKnowledge->m_fAgeSinceCurrent = pxKnowledge->m_fAgeSinceCurrent;
            pxNewKnowledge->m_fAgeForOwnKnowledge = pxKnowledge->m_fAgeForOwnKnowledge;
            pxNewKnowledge->m_fThreatValue = 0.0f;
            pxNewKnowledge->m_xPosition = pxKnowledge->m_xPosition;
            pxNewKnowledge->m_xFootPosition = pxKnowledge->m_xFootPosition;
            pxNewKnowledge->m_xDirection = pxKnowledge->m_xDirection;
            pxNewKnowledge->m_fDistance = pxKnowledge->m_fDistance;
            pxNewKnowledge->m_fTimer = 0.0f;
            pxNewKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxKnowledge->GetGuid());
            pxNewKnowledge->m_uPropagatedFrom = pxKnowledge->m_uPropagatedFrom;


            m_xVisionList.AddToList(pxNewKnowledge, true);
        }
    }
}
// match: 0x014D2C00
void Sniper2_Sense_Vision_Actor::DestroyAllKnowledgeExcept(Sniper2_Knowledge *pxKnowledgeToKeep)
{
    Asura_Hashed_List_Deleter_It<Sniper2_Knowledge> xVisionListIter(&m_xVisionList);
    while (!xVisionListIter.Done())
    {
        Sniper2_Knowledge *pxToDelete = xVisionListIter.GetCurrent();
        if (pxToDelete != NULL)
        {
            if (pxToDelete != pxKnowledgeToKeep)
            {
                xVisionListIter.DeleteCurrent();
                m_pxKnowledgeSystem->DestroyKnowledge(pxToDelete);
            }
            else
            {
                xVisionListIter.Next();
            }
        }
    }
}
// match: 0x014D2D20
bool Sniper2_Sense_Vision_Actor::ShouldCullOnLOS(const Sniper2_ActorThreatInfo &xThreatInfo)
{
    Sniper2_ServerEntity_Actor &xOurActor = GetActorKnowledgeSystem()->GetOwnerActor();






    Asura_LOS_InputData xInputData(m_xPosition, xThreatInfo.m_xDirection, xOurActor.GetGuid(), xThreatInfo.m_fDistance, dvs_bBoundingBoxOnly | xThreatInfo.m_bInCover, 0x8008u);



    Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest(true);

    const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);

    Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest(false);


    const bool bHitEnvironment = pxOutputData->m_bHitEnvironment;



    const bool bHitActorOrBodyCarried = pxOutputData->m_uHitEntity == xThreatInfo.m_uActorGuid || pxOutputData->m_uHitEntity == xThreatInfo.m_uActorCarriedGuid;

    if (!bHitEnvironment && (bHitActorOrBodyCarried || Asura_Maths::Abs(pxOutputData->m_fDistanceToIntersection - xThreatInfo.m_fDistance) < 0.01f))
    {
        return false;
    }
    return true;
}
// match: 0x014D2F50
Sniper2_Knowledge_System_Actor *Sniper2_Sense_Vision_Actor::GetActorKnowledgeSystem()
{
    return static_cast<Sniper2_Knowledge_System_Actor *>(GetKnowledgeSystem());
}
// match: 0x014D2FA0
const Sniper2_Knowledge_System_Actor *Sniper2_Sense_Vision_Actor::GetActorKnowledgeSystem() const
{
    return static_cast<const Sniper2_Knowledge_System_Actor *>(GetKnowledgeSystem());
}
// match: 0x014D2FF0
Sniper2_Knowledge *Sniper2_Sense_Vision_Actor::CalculateBestVisionKnowledge() {
    Sniper2_Knowledge *pxBestKnowledge = NULL;
    for (Asura_Hashed_List_It<Sniper2_Knowledge> xIt(GetList(), true); !xIt.Done(); xIt.Next())
    {
        Sniper2_Knowledge *pxKnowledge = xIt.GetCurrent();



        if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_NOT_SET || pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_DONT_CARE)
        {


            continue;
        }


        if (GetActorKnowledgeSystem()->ShouldIgnoreKnowledge(pxKnowledge))
        {
            continue;
        }




        if (pxKnowledge->m_uTypeInformation == TYPE_INFO_DEAD && GetActorKnowledgeSystem()->GetSettings().ShouldIgnoreDeadBodies())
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
        else
        {
            switch (pxBestKnowledge->m_uTypeInformation)
            {
                case TYPE_INFO_ALLY:
                case TYPE_INFO_DEAD:
                {
                    if (pxKnowledge->m_uTypeInformation == TYPE_INFO_ENEMY)
                    {
                        pxBestKnowledge = pxKnowledge;
                    }
                    else if (pxBestKnowledge->m_uStateInformation > pxKnowledge->m_uStateInformation)
                    {

                        pxBestKnowledge = pxKnowledge;
                    }
                    break;
                }


                case TYPE_INFO_ENEMY:
                {
                    if (pxKnowledge->m_uTypeInformation == TYPE_INFO_DEAD || pxKnowledge->m_uTypeInformation == TYPE_INFO_ALLY)
                    {
                        continue;
                    }
                    else if (pxBestKnowledge->m_uStateInformation > pxKnowledge->m_uStateInformation)
                    {

                        pxBestKnowledge = pxKnowledge;
                    }
                    else if (pxKnowledge->m_fThreatValue > pxBestKnowledge->m_fThreatValue)
                    {
                        pxBestKnowledge = pxKnowledge;
                    }
                    break;
                }

                default:
                {
                    ASURA_ASSERTF(false, "Invalid type variable in vision knowledge %d\n", pxBestKnowledge->m_uTypeInformation);
                }
            }

        }
    }

    return pxBestKnowledge;
}

// match: 0x014D32F0
void Sniper2_Sense_Vision_Actor::SetFieldOfView(unsigned int uViewConeIndex)
{
    if (GetActorKnowledgeSystem()->GetSettings().GetNumberOfVisionCones() > uViewConeIndex)
    {
        const Sniper2_AI_FOV_Data &xFovData = GetActorKnowledgeSystem()->GetSettings().GetVisionCone(uViewConeIndex);
        m_fTanFovX = xFovData.m_fTanFovX;
        m_fTanFovYUp = xFovData.m_fTanFovYUp;
        m_fTanFovYDown = xFovData.m_fTanFovYDown;
        m_fRange = xFovData.m_fRange;
    }
}
// match: 0x014D33C0
bool Sniper2_Sense_Vision_Actor::IsKnowledgeInList(unsigned int uGuid)
{
    Asura_Hashed_List_ConstIt<Sniper2_Knowledge> xVisionIter(GetList(), true);
    while (!xVisionIter.Done())
    {
        const Sniper2_Knowledge *pxKnowledge = xVisionIter.GetCurrent();

        if (pxKnowledge->GetGuid() == uGuid)
        {
            return true;
        }

        xVisionIter.Next();
    }

    return false;
}
// match: 0x014D34E0
void Sniper2_Sense_Vision_Actor::TargetingPrioritiesChanged()
{
    Asura_Hashed_List_It<Sniper2_Knowledge> xVisionIter(GetList(), true);
    while (!xVisionIter.Done())
    {
        Sniper2_Knowledge *pxKnowledge = xVisionIter.GetCurrent();

        if (pxKnowledge != NULL)
        {
            pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxKnowledge->m_uSourceGuid);
        }

        xVisionIter.Next();
    }
}
// match: 0x014D35E0
Sniper2_Knowledge *Sniper2_Sense_Vision_Actor::GetVisionKnowledgeOfActor(const unsigned int uActorGuid) const
{
    Sniper2_Knowledge *pxFoundKnowledge = m_xVisionList.FindEntity(uActorGuid, true);


    if (pxFoundKnowledge != NULL && pxFoundKnowledge->m_uTypeInformation == TYPE_INFO_DEAD && GetActorKnowledgeSystem()->GetSettings().ShouldIgnoreDeadBodies())
    {
        pxFoundKnowledge = NULL;
    }

    return pxFoundKnowledge;
}

// match: 0x014D3690
void Sniper2_Sense_Vision_Actor::RenderDebugInfo()
{
    Asura_Primitive_Render::SetRenderParams(0.0f, 0, true);
    Asura_Primitive_Render::DrawArrowWorld(m_xPosition, m_xPosition + m_xDirection, 0x8000FF00, 0.05f, 0.0f);

    for (Asura_Hashed_List_It<Sniper2_Knowledge> xIt(GetList(), true); !xIt.Done(); xIt.Next())
    {
        Sniper2_Knowledge *pxKnowledge = xIt.GetCurrent();

        const Sniper2_ServerEntity_Actor *const pxSeenActor = Sniper2_ServerEntity_Actor::FindEntity(pxKnowledge->GetGuid());

        if (pxSeenActor == NULL) continue;









        if (pxSeenActor->IsPlayer())
        {
            unsigned int uColour = 0xFFFFFFFF;
            if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_CURRENT)
            {
                uColour = 0xFFFF0000;
            }
            else if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_HISTORICAL)
            {
                if (pxKnowledge->m_fTimer <= 0.0f || pxKnowledge->m_fTimer == fSNIPER2_KNOWLEDGE_INVALID_TIMER)
                {
                    uColour = 0xFF00FF00;
                }
                else
                {
                    uColour = 0xFFFFFF00;
                }
            }
            else if (pxKnowledge->m_uStateInformation == Sniper2_Knowledge::STATE_INFO_NOT_SET)
            {
                uColour = 0xFFFFFF00;
            }

            Asura_StringBuffer<64> xDisplay("Vis: %.0f\n", ASURA_FORMATSTRING, pxKnowledge->m_fThreatValue);
            Asura_String xThingIReallyWantToDisplay(xDisplay.GetString());
            GetActorKnowledgeSystem()->GetBrain().AddHeadDebugText(xThingIReallyWantToDisplay, 0.3f, 999.0f, uColour, 0x96F5E531);









        }
    }


    if (g_bRenderFrusta && GetActorKnowledgeSystem())
    {
        Sniper2_Knowledge_Settings::RenderFOV(&GetActorKnowledgeSystem()->GetOwnerActor(), false, GetActorKnowledgeSystem()->GetProjectBrain().GetAlertState());
    }

}
