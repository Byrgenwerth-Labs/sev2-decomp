









































#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision_Actor.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing_Actor.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Touch_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_BrainInterface.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad.h"
#include "Core/Asura_Timers.h"
#include "Rendering/Asura_Render.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
// data: 0x01A33340
static float dbg_fTimeForKnowledgeToBeHistoricalBeforeDialogueConsidered = 2.0f;

// match: 0x014BF970
// Sniper2_Knowledge_System_Actor::Sniper2_Knowledge_System_Actor
Sniper2_Knowledge_System_Actor::Sniper2_Knowledge_System_Actor(Axon_Project_Brain &xBrain)
    : Sniper2_Knowledge_System(xBrain), m_pxBestThreatKnowledge(NULL), m_pxBestHearingKnowledge(NULL), m_pxForcedTargetKnowledge(NULL), m_uLastKnowledgeIDThatPlayedDialogue(0u), m_bLastKnowledgeThatPlayedDialogueWasHistorical(false)
{
}
// match: 0x014BFAC0
Sniper2_Knowledge_System_Actor::~Sniper2_Knowledge_System_Actor()
{
    if (m_pxForcedTargetKnowledge != NULL) {
        DestroyKnowledge(m_pxForcedTargetKnowledge);
        m_pxForcedTargetKnowledge = NULL;
    }
}

// match: 0x014BFB50
void Sniper2_Knowledge_System_Actor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u, ~0u)) {

        ASURA_ASSERT(false, "Unsupported chunk version");
    }

    bool bKnowledgeSaved;
    xReadHelper.Read<bool>(0u, bKnowledgeSaved, false);
    if (bKnowledgeSaved) {
        bool bForcedTargetKnowledge;
        xReadHelper.Read<bool>(0u, bForcedTargetKnowledge, false);
        if (bForcedTargetKnowledge) {
            if (m_pxForcedTargetKnowledge != NULL) {
                DestroyKnowledge(m_pxForcedTargetKnowledge);
            }
            m_pxForcedTargetKnowledge = CreateKnowledge();
            if (m_pxForcedTargetKnowledge != NULL) {
                m_pxForcedTargetKnowledge->ReadFromChunkStream(xStream);
            }
        } else {
            bool bSavedOutEntireHearing;
            bool bShouldReadBestKnowledge = true;
            xReadHelper.Read<bool>(0u, bSavedOutEntireHearing, false);
            if (bSavedOutEntireHearing) {


















                ASURA_ASSERT(GetActorHearingSense(), "Unable to find hearing sense to read from chunk stream... bad things will happen.");
                if (GetActorHearingSense()) {
                    GetActorHearingSense()->ReadFromChunkStream(xStream);
                }
                xReadHelper.Read<bool>(0u, bShouldReadBestKnowledge, true);
            }

            if (bShouldReadBestKnowledge) {
                Sniper2_Knowledge *pxNewBestKnowledge = CreateKnowledge();
                if (pxNewBestKnowledge != NULL) {
                    pxNewBestKnowledge->ReadFromChunkStream(xStream);
                    switch (pxNewBestKnowledge->m_iSenseID) {
                    case 0:
                    {
                        if (GetActorVisionSense()) {
                            Sniper2_Knowledge *pxExisting = GetActorVisionSense()->GetVisionKnowledgeOfActor(pxNewBestKnowledge->GetGuid());
                            if (pxExisting == NULL) {
                                GetActorVisionSense()->AddNewKnowledgeToList(pxNewBestKnowledge);
                                DestroyKnowledge(pxNewBestKnowledge);
                            } else {
                                unsigned int uKnowledgeID = pxExisting->m_uKnowledgeID;
                                *pxExisting = *pxNewBestKnowledge;
                                pxExisting->m_uKnowledgeID = uKnowledgeID;
                                DestroyKnowledge(pxNewBestKnowledge);
                            }
                        }
                        break;
                    }

                    case 1:
                    {
                        if (GetActorHearingSense()) {
                            Sniper2_Knowledge *pxExisting = GetActorHearingSense()->FindExistingKnowledge(pxNewBestKnowledge->GetGuid(), pxNewBestKnowledge->m_uTypeInformation, pxNewBestKnowledge->m_uSourceUniqueID);
                            if (pxExisting == NULL) {
                                GetActorHearingSense()->AddNewKnowledgeToList(pxNewBestKnowledge);
                                DestroyKnowledge(pxNewBestKnowledge);
                            } else {
                                unsigned int uKnowledgeID = pxExisting->m_uKnowledgeID;
                                *pxExisting = *pxNewBestKnowledge;
                                pxExisting->m_uKnowledgeID = uKnowledgeID;
                                DestroyKnowledge(pxNewBestKnowledge);
                            }
                        }
                        break;
                    }

                    case 2:
                    {
                        if (GetActorTouchSense()) {
                            Sniper2_Knowledge *pxExisting = GetActorTouchSense()->GetList() ? GetActorTouchSense()->GetList()->FindEntity(pxNewBestKnowledge->GetGuid(), true) : NULL;
                            if (pxExisting == NULL) {
                                GetActorTouchSense()->AddNewKnowledgeToList(pxNewBestKnowledge);
                            } else {
                                unsigned int uKnowledgeID = pxExisting->m_uKnowledgeID;
                                *pxExisting = *pxNewBestKnowledge;
                                pxExisting->m_uKnowledgeID = uKnowledgeID;
                                DestroyKnowledge(pxNewBestKnowledge);
                            }
                        }
                        break;
                    }

                    default:
                    {























                        ASURA_ASSERTF(0, "Unknown sense type in knowledge: %d\n", pxNewBestKnowledge->m_iSenseID);
                        break;
                    }
                    }
                }
            }
        }
    }
    xStream >> m_xTargetingData;
}


// match: 0x014C06E0
void Sniper2_Knowledge_System_Actor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    if (m_pxForcedTargetKnowledge != NULL) {
        xStream << true;
        xStream << true;
        m_pxForcedTargetKnowledge->WriteToChunkStream(xStream);
    } else if (GetBestKnowledge()) {
        xStream << true;
        xStream << false;
        if (GetProjectBrain().GetInitiallyAlerted() && GetActorHearingSense()) {
            xStream << true;
            GetActorHearingSense()->WriteToChunkStream(xStream);
            if (GetBestKnowledge()->m_iSenseID != 1) {
                xStream << true;
                GetBestKnowledge()->WriteToChunkStream(xStream);
            } else {
                xStream << false;
            }
        } else {
            xStream << false;
            GetBestKnowledge()->WriteToChunkStream(xStream);
        }
    } else {
        xStream << false;
    }
    xStream << m_xTargetingData;
}






















// match: 0x014C0B50
// Sniper2_Knowledge_System_Actor::Update
void Sniper2_Knowledge_System_Actor::Update(const float fTimeslice)
{
    Sniper2_Knowledge_System::Update(fTimeslice);
    UpdateForcedTargetKnowledge(fTimeslice);
    UpdateBestKnowledge(fTimeslice);
} // pdbx: the closing brace's line entry is line 277

// match: 0x014C0C00
// Sniper2_Knowledge_System_Actor::Shutdown
void Sniper2_Knowledge_System_Actor::Shutdown()
{
    Sniper2_Knowledge_System::Shutdown();
    m_pxBestThreatKnowledge = NULL;
} // pdbx: the closing brace's line entry is line 285



// match: 0x014C0C60
void Sniper2_Knowledge_System_Actor::UpdateBestKnowledge(const float fTimeslice)
{
    m_pxBestThreatKnowledge = NULL;
    Sniper2_Knowledge *pxSquadTargetKnowledge = NULL;
    Asura_Guid_Wrapper uSquadTargetGuid(999u);
    Asura_Any_Type xTargetGuid;
    Asura_Enum_Wrapper xCurrentRole(3, 0x443025F7);
    Asura_Any_Type xRole;

    if (GetBrain().GetProperty(0x175A5BC7, xRole, Asura_Any_Type::s_xEmpty) &&
        xRole.CopyTo<Asura_Enum_Wrapper>(xCurrentRole) &&
        (xCurrentRole.GetValue() == 0 || xCurrentRole.GetValue() == 1 || xCurrentRole.GetValue() == 4) &&
        GetBrain().GetProperty(0x29E3E387, xTargetGuid, Asura_Any_Type::s_xEmpty) &&
        xTargetGuid.CopyTo<Asura_Guid_Wrapper>(uSquadTargetGuid) &&
        uSquadTargetGuid.operator unsigned int() != 999u) {
        pxSquadTargetKnowledge = GetKnowledgeOfActor(uSquadTargetGuid.m_uGuid);
    }

    Sniper2_Knowledge *pxBestVisionKnowledge = GetActorVisionSense() ? GetActorVisionSense()->CalculateBestVisionKnowledge() : NULL;
    Sniper2_Knowledge *pxBestTouchKnowledge = GetActorTouchSense() ? GetActorTouchSense()->CalculateBestTouchKnowledge() : NULL;
    Sniper2_Knowledge *pxBestHearingKnowledge = GetActorHearingSense() ? GetActorHearingSense()->CalculateBestHearingKnowledge() : NULL;
    m_pxBestHearingKnowledge = pxBestHearingKnowledge;
    if (m_pxForcedTargetKnowledge != NULL) {
        m_pxBestThreatKnowledge = m_pxForcedTargetKnowledge;
    } else if (pxSquadTargetKnowledge != NULL) {
        m_pxBestThreatKnowledge = pxSquadTargetKnowledge;
    } else {
        m_pxBestThreatKnowledge = EvaluateBestKnowledge(pxBestVisionKnowledge, pxBestHearingKnowledge, pxBestTouchKnowledge);
    }
    CheckForDialogueEvent(pxBestVisionKnowledge, pxBestHearingKnowledge, pxBestTouchKnowledge);
}
















// match: 0x014C1080
void Sniper2_Knowledge_System_Actor::UpdateForcedTargetKnowledge(const float fTimeslice)
{

    Asura_Any_Type xCurrentForcedTarget;
    Asura_GuidAndUserData xForcedTarget(999u, 0);
    if (!GetBrain().GetProperty(0xDE3B92CC, xCurrentForcedTarget, Asura_Any_Type::s_xEmpty) ||
        !xCurrentForcedTarget.CopyTo<Asura_GuidAndUserData>(xForcedTarget)) {
        ASURA_ASSERT(false, "Sniper2_Knowledge_System_Actor::UpdateForcedTargetKnowledge - Failed to get Property SNIPER2_ENT_PROP_AI_FORCED_TARGET");
    }
    Asura_Any_Type xAnyType;
    Asura_Vector_3 xForcedTargetPos(Asura_Maths::ZeroVector3);
    Asura_Vector_3 xForcedTargetEyesPos(Asura_Maths::ZeroVector3);
    bool bForcedTargetHasPosition = false;
    bool bForcedTargetHasEyesPosition = false;
    const Asura_Entity_Server *pxForcedTarget = Asura_Entity_Server::FindEntity(xForcedTarget.m_uGuid, true);
    if (pxForcedTarget != NULL) {
        if (pxForcedTarget->GetProperty(0x2A6AF24, xAnyType, Asura_Any_Type::s_xEmpty) &&
            xAnyType.CopyTo<Asura_Vector_3>(xForcedTargetPos)) {
            bForcedTargetHasPosition = true;
        }
        if (pxForcedTarget->GetClassification() == 32769) {
            const Sniper2_ServerEntity_Actor *pxForcedTargetActor = Sniper2_ServerEntity_Actor::FindEntity(xForcedTarget.m_uGuid);
            if (pxForcedTargetActor != NULL) {
                pxForcedTargetActor->GetEyesPosition(xForcedTargetEyesPos, true);
                bForcedTargetHasEyesPosition = true;
            }
        }
    }
    if (m_pxForcedTargetKnowledge == NULL && xForcedTarget.m_uGuid != 999u && bForcedTargetHasPosition) {
        m_pxForcedTargetKnowledge = CreateKnowledge();












        ASURA_ASSERT(m_pxForcedTargetKnowledge, "Sniper2_Knowledge_System_Actor::UpdateForcedTargetKnowledge - Failed to create forced target knowledge");
        if (m_pxForcedTargetKnowledge != NULL) {
            m_pxForcedTargetKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Sniper2_Knowledge>::GetNewKnowledgeID();
            m_pxForcedTargetKnowledge->m_iSenseID = 0;
            m_pxForcedTargetKnowledge->m_uTypeInformation = 1u;
            m_pxForcedTargetKnowledge->m_fThreatValue = 1.0f;
            m_pxForcedTargetKnowledge->m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
            m_pxForcedTargetKnowledge->m_uStateInformation = 1u;
            m_pxForcedTargetKnowledge->m_bPriorityTarget = true;
            m_pxForcedTargetKnowledge->m_uPropagatedFrom = 999u;
            m_pxForcedTargetKnowledge->m_uSourceUniqueID = 0u;
        }
    }
    if (m_pxForcedTargetKnowledge != NULL) {
        if (pxForcedTarget == NULL || xForcedTarget.m_uGuid == 999u || !bForcedTargetHasPosition) {
            DestroyKnowledge(m_pxForcedTargetKnowledge);
            m_pxForcedTargetKnowledge = NULL;
        } else {
            Asura_Vector_3 xOwnerPosition;
            GetBrain().GetPosition(xOwnerPosition, 0x2FBC62);

            m_pxForcedTargetKnowledge->m_uSourceGuid = xForcedTarget.m_uGuid;
            m_pxForcedTargetKnowledge->m_uSourceClassification = static_cast<unsigned short>(xForcedTarget.m_iUserData);
            m_pxForcedTargetKnowledge->m_fAge = 0.0f;
            m_pxForcedTargetKnowledge->m_fAgeSinceCurrent = 0.0f;
            m_pxForcedTargetKnowledge->m_xPosition = bForcedTargetHasEyesPosition ? xForcedTargetEyesPos : xForcedTargetPos;
            m_pxForcedTargetKnowledge->m_xFootPosition = xForcedTargetPos;
            Asura_Vector_3 xDirection = m_pxForcedTargetKnowledge->m_xPosition - xOwnerPosition;
            m_pxForcedTargetKnowledge->m_fDistance = xDirection.Normalise();
            m_pxForcedTargetKnowledge->m_xDirection = xDirection;
        }
    }
}














// match: 0x014C1760
void Sniper2_Knowledge_System_Actor::CheckForDialogueEvent(Sniper2_Knowledge *pxVisionKnowledge, Sniper2_Knowledge *pxHearingKnowledge, Sniper2_Knowledge *pxTouchKnowledge)
{
    Sniper2_ServerEntity_Actor &xOurActor = GetProjectBrain().GetActor();
    if (m_pxBestThreatKnowledge == NULL) {
        return;
    }

    if (m_pxBestThreatKnowledge->m_uKnowledgeID == m_uLastKnowledgeIDThatPlayedDialogue &&
        m_pxBestThreatKnowledge->m_uStateInformation == 2u &&
        m_pxBestThreatKnowledge->m_fAgeForOwnKnowledge > dbg_fTimeForKnowledgeToBeHistoricalBeforeDialogueConsidered) {
        m_bLastKnowledgeThatPlayedDialogueWasHistorical = true;
    }

    if (m_pxBestThreatKnowledge->m_uStateInformation != 1u) {
        return;
    }

    if (pxHearingKnowledge != NULL && m_pxBestThreatKnowledge == pxHearingKnowledge) {
        Sniper2_ServerEntity_Actor *pxKnowledgeActor = Sniper2_ServerEntity_Actor::FindEntity(m_pxBestThreatKnowledge->GetGuid());
        if (pxKnowledgeActor != NULL) {
            if (m_uLastKnowledgeIDThatPlayedDialogue != pxHearingKnowledge->m_uKnowledgeID || m_bLastKnowledgeThatPlayedDialogueWasHistorical == true) {
                m_uLastKnowledgeIDThatPlayedDialogue = pxHearingKnowledge->m_uKnowledgeID;
                m_bLastKnowledgeThatPlayedDialogueWasHistorical = false;

                switch (pxHearingKnowledge->m_uTypeInformation) {
                case 0x10000:
                case 1:
                    if (pxKnowledgeActor->IsPlayer()) {
                        switch (GetProjectBrain().GetAlertState()) {
                        case SNIPER2_ALERT_STATE_PASSIVE:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_PLAYER_FOOTSTEP);
                            break;
                        case SNIPER2_ALERT_STATE_SUSPICIOUS:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_PLAYER_FOOTSTEP);
                            break;
                        case SNIPER2_ALERT_STATE_AGGRESSIVE:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_AGG_HEARD_PLAYER_FOOTSTEP);
                            break;
                        default:
                            break;
                        }
                    }
                    break;

                case 0x10001:
                    if (pxKnowledgeActor->IsPlayer()) {
                        switch (GetProjectBrain().GetAlertState()) {
                        case SNIPER2_ALERT_STATE_PASSIVE:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_PLAYER_FOOTSTEP);
                            break;
                        case SNIPER2_ALERT_STATE_SUSPICIOUS:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_PLAYER_FOOTSTEP);
                            break;
                        case SNIPER2_ALERT_STATE_AGGRESSIVE:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_AGG_HEARD_PLAYER_FOOTSTEP);
                            break;
                        default:
                            break;
                        }
                    }
                    break;

                case 2:
                    if (pxKnowledgeActor->IsPlayer()) {
                        switch (GetProjectBrain().GetAlertState()) {
                        case SNIPER2_ALERT_STATE_PASSIVE:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_PLAYER_OTHER_SHOT);
                            break;
                        case SNIPER2_ALERT_STATE_SUSPICIOUS:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_PLAYER_OTHER_SHOT);
                            break;
                        default:
                            break;
                        }
                    } else if (GetProjectBrain().GetInitiallyAlerted()) {
                        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_ALRT_HEARD_ENEMY_FIRE);
                        break;
                    } else {
                        switch (GetProjectBrain().GetAlertState()) {
                        case SNIPER2_ALERT_STATE_PASSIVE:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_ENEMY_FIRE);
                            break;
                        case SNIPER2_ALERT_STATE_SUSPICIOUS:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_ENEMY_FIRE);
                            break;
                        default:
                            break;
                        }
                    }
                    break;

                case 0x10002:
                case 0x10003:
                    if (pxKnowledgeActor->IsPlayer()) {
                        switch (GetProjectBrain().GetAlertState()) {
                        case SNIPER2_ALERT_STATE_PASSIVE:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_PLAYER_SNIPER_SHOT);
                            break;
                        case SNIPER2_ALERT_STATE_SUSPICIOUS:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_PLAYER_SNIPER_SHOT);
                            break;
                        default:
                            break;
                        }
                    } else {
                        switch (GetProjectBrain().GetAlertState()) {
                        case SNIPER2_ALERT_STATE_PASSIVE:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_ENEMY_FIRE);
                            break;
                        case SNIPER2_ALERT_STATE_SUSPICIOUS:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_ENEMY_FIRE);
                            break;
                        default:
                            break;
                        }
                    }
                    break;

                case 0x10005:
                    xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_THROW_GRENADE);
                    break;

                case 4:
                    xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_EXPLOSION);
                    break;

                default:
                    break;
                }
            }
        }
    } else if (m_pxBestThreatKnowledge != NULL && pxVisionKnowledge != NULL && m_pxBestThreatKnowledge == pxVisionKnowledge) {
        if (m_uLastKnowledgeIDThatPlayedDialogue != pxVisionKnowledge->m_uKnowledgeID || m_bLastKnowledgeThatPlayedDialogueWasHistorical == true) {
            m_uLastKnowledgeIDThatPlayedDialogue = pxVisionKnowledge->m_uKnowledgeID;
            m_bLastKnowledgeThatPlayedDialogueWasHistorical = false;

            Sniper2_ServerEntity_Actor *pxKnowledgeActor = Sniper2_ServerEntity_Actor::FindEntity(m_pxBestThreatKnowledge->GetGuid());
            if (pxKnowledgeActor != NULL) {
                if (pxKnowledgeActor->IsPlayer()) {
                    float fDistanceSq = (xOurActor.GetPosition() - pxKnowledgeActor->GetPosition()).MagnitudeSquared();
                    const float fShortRangeSq = 100.0f;
                    const float fMidRangeSq = 2500.0f;
                    if (fDistanceSq < fShortRangeSq) {
                        if (GetProjectBrain().GetInitiallyAlerted()) {
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_ALRT_SPOT_PLAYER_NEAR);
                        } else {
                            switch (GetProjectBrain().GetAlertState()) {
                            case SNIPER2_ALERT_STATE_PASSIVE:
                                xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_SPOT_PLAYER_NEAR);
                                break;
                            case SNIPER2_ALERT_STATE_SUSPICIOUS:
                                xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_SPOT_PLAYER_NEAR);
                                break;
                            case SNIPER2_ALERT_STATE_AGGRESSIVE:
                                xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_AGG_SPOT_PLAYER_NEAR);
                                break;
                            default:
                                break;
                            }
                        }
                    } else if (fDistanceSq < fMidRangeSq) {
                        switch (GetProjectBrain().GetAlertState()) {
                        case SNIPER2_ALERT_STATE_PASSIVE:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_SPOT_PLAYER_MID);
                            break;
                        case SNIPER2_ALERT_STATE_SUSPICIOUS:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_SPOT_PLAYER_MID);
                            break;
                        case SNIPER2_ALERT_STATE_AGGRESSIVE:
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_AGG_SPOT_PLAYER_MID);
                            break;
                        default:
                            break;
                        }
                    } else {
                        if (GetProjectBrain().GetInitiallyAlerted()) {
                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_ALRT_SPOT_PLAYER_FAR);
                        } else {
                            switch (GetProjectBrain().GetAlertState()) {
                            case SNIPER2_ALERT_STATE_PASSIVE:
                                xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_SPOT_PLAYER_FAR);
                                break;
                            case SNIPER2_ALERT_STATE_SUSPICIOUS:
                                xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_SPOT_PLAYER_FAR);
                                break;
                            default:
                                break;
                            }
                        }
                    }
                } else if (pxVisionKnowledge->m_uTypeInformation == 3u) {
                    if (pxKnowledgeActor->GetAllegianceBPHashID() == xOurActor.GetAllegianceBPHashID()) {
                        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_SPOT_ALLY_CORPSE);
                    }
                } else {
                    switch (GetProjectBrain().GetAlertState()) {
                    case SNIPER2_ALERT_STATE_PASSIVE:
                        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_SPOT_ENEMY);
                        break;
                    case SNIPER2_ALERT_STATE_SUSPICIOUS:
                        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_SPOT_ENEMY);
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}

















// match: 0x014C2000
Sniper2_Knowledge *Sniper2_Knowledge_System_Actor::EvaluateBestKnowledge(Sniper2_Knowledge *pxVisionKnowledgeToConsider, Sniper2_Knowledge *pxHearingKnowledgeToConsider, Sniper2_Knowledge *pxTouchKnowledgeToConsider)
{
    Sniper2_Knowledge *pxVisionKnowledge = pxVisionKnowledgeToConsider;
    if (pxVisionKnowledge != NULL && (pxVisionKnowledge->m_uStateInformation == 0u || pxVisionKnowledge->m_uStateInformation == 3u)) {
        pxVisionKnowledge = NULL;
    }

    Sniper2_Knowledge *pxHearingKnowledge = pxHearingKnowledgeToConsider;
    Sniper2_Knowledge *pxTouchKnowledge = pxTouchKnowledgeToConsider;
    Sniper2_Knowledge *pxBestKnowledge = NULL;

    if (pxVisionKnowledge != NULL) {
        if (pxHearingKnowledge != NULL) {
            if (pxVisionKnowledge->m_uTypeInformation == 3u && (pxHearingKnowledge->m_uTypeInformation == 0x10002 || pxHearingKnowledge->m_uTypeInformation == 2u)) {
                pxVisionKnowledge->m_uStateInformation = 3u;
                pxBestKnowledge = pxHearingKnowledge;
            } else {
                const bool bBestHearingIsRicochet = (pxHearingKnowledge->m_uTypeInformation == 3u || pxHearingKnowledge->m_uTypeInformation == 0x10003);
                if (!bBestHearingIsRicochet) {
                    pxBestKnowledge = (pxHearingKnowledge->m_fAge >= pxVisionKnowledge->m_fAge) ? pxVisionKnowledge : pxHearingKnowledge;
                } else {
                    pxBestKnowledge = pxVisionKnowledge;
                }
            }
        } else if (pxTouchKnowledge != NULL) {
            if (pxVisionKnowledge->m_uTypeInformation == 3u && pxTouchKnowledge->m_uTypeInformation != 0u) {
                pxVisionKnowledge->m_uStateInformation = 3u;
                pxBestKnowledge = pxTouchKnowledge;
            } else {
                pxBestKnowledge = (pxTouchKnowledge->m_fAge >= pxVisionKnowledge->m_fAge) ? pxVisionKnowledge : pxTouchKnowledge;
            }
        } else {
            pxBestKnowledge = pxVisionKnowledge;
        }
    } else if (pxHearingKnowledge != NULL) {
        if (pxTouchKnowledge != NULL) {
            if (pxHearingKnowledge->m_uTypeInformation == 0x10002 || pxHearingKnowledge->m_uTypeInformation == 2u) {
                if (pxTouchKnowledge->m_uTypeInformation != 0u) {
                    pxBestKnowledge = (pxTouchKnowledge->m_fAge > pxHearingKnowledge->m_fAge) ? pxHearingKnowledge : pxTouchKnowledge;
                } else {
                    pxBestKnowledge = pxHearingKnowledge;
                }
            } else {
                if (pxTouchKnowledge->m_uTypeInformation != 0u) {
                    pxBestKnowledge = pxTouchKnowledge;
                } else {
                    pxBestKnowledge = (pxTouchKnowledge->m_fAge > pxHearingKnowledge->m_fAge) ? pxHearingKnowledge : pxTouchKnowledge;
                }
            }
        } else {
            pxBestKnowledge = pxHearingKnowledge;
        }
    } else if (pxTouchKnowledge != NULL) {
        pxBestKnowledge = pxTouchKnowledge;
    }

    return pxBestKnowledge;
}









































// match: 0x014C22D0
// Sniper2_Knowledge_System_Actor::UpdatePositionAndDirection
void Sniper2_Knowledge_System_Actor::UpdatePositionAndDirection(Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection)
{
    Asura_Vector_3 xActorPos;
    GetProjectBrain().GetPosition(xActorPos, 0u);
    Asura_Matrix_3x3 xMat;
    GetProjectBrain().GetOrientation(xMat);
    if (!GetProjectBrain().GetInterface().GetMarkerLocationFromHash(0x2FBC62, &xActorPos, &xMat, true, -1)) {
        xActorPos.y = xActorPos.y - 1.20000005f;
    }
    xPosition = xActorPos;
    xDirection = xMat.GetColumn2();
    xDirection.Normalise();
}

// match: 0x014C2480
Sniper2_Sense_Vision *Sniper2_Knowledge_System_Actor::CreateVisionSense()
{
    return new Sniper2_Sense_Vision_Actor(this);
}
// match: 0x014C2530
Sniper2_Sense_Hearing *Sniper2_Knowledge_System_Actor::CreateHearingSense()
{
    return new Sniper2_Sense_Hearing_Actor(this);
}
// match: 0x014C25E0
Sniper2_Sense_Touch *Sniper2_Knowledge_System_Actor::CreateTouchSense()
{
    return new Sniper2_Sense_Touch_Actor(this);
}
// match: 0x014C2690
Sniper2_Sense_Hearing_Actor *Sniper2_Knowledge_System_Actor::GetActorHearingSense()
{
    return static_cast<Sniper2_Sense_Hearing_Actor *>(m_pxHearing);
}
// match: 0x014C26D0
const Sniper2_Sense_Hearing_Actor *Sniper2_Knowledge_System_Actor::GetActorHearingSense() const
{
    return static_cast<const Sniper2_Sense_Hearing_Actor *>(m_pxHearing);
}
// match: 0x014C2710
Sniper2_Sense_Touch_Actor *Sniper2_Knowledge_System_Actor::GetActorTouchSense()
{
    return static_cast<Sniper2_Sense_Touch_Actor *>(m_pxTouch);
}
// match: 0x014C2750
Sniper2_Sense_Vision_Actor *Sniper2_Knowledge_System_Actor::GetActorVisionSense()
{
    return static_cast<Sniper2_Sense_Vision_Actor *>(m_pxVision);
}







// match: 0x014C2790
void Sniper2_Knowledge_System_Actor::AddTouchData(const unsigned int uSourceGuid, const unsigned int uClassification, const float fDamage, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const unsigned int uDamageType, const float fDistance)
{
    Sniper2_Sense_Touch_Actor *pxTouchSense = GetActorTouchSense();
    ASURA_ASSERT(pxTouchSense, "Missing touch sense");
    if (pxTouchSense == NULL) {
        return;
    }
    pxTouchSense->NewTouchData(uSourceGuid, uClassification, fDamage, xPosition, xDirection, uDamageType, fDistance);
}
// match: 0x014C28A0
bool Sniper2_Knowledge_System_Actor::IsInVision(unsigned int uEntityGuid)
{
    return GetActorVisionSense()->IsKnowledgeInList(uEntityGuid);
}
// match: 0x014C2900
unsigned int Sniper2_Knowledge_System_Actor::GetResolvedGuid(const unsigned int uGuid) const
{
    unsigned int uResolvedGuid = uGuid;
    switch (uGuid) {
    case 1000:
    case 1001:
    {
        const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uGuid);
        if (pxPlayerInfo != NULL) {
            uResolvedGuid = pxPlayerInfo->GetPuppetGuid();
        }
        break;
    }
    }
    return uResolvedGuid;
}












// match: 0x014C29B0
bool Sniper2_Knowledge_System_Actor::GetClassificationAndPositions(const unsigned int uGuid, unsigned short &usClassification, Asura_Vector_3 &xPosition, Asura_Vector_3 &xEyePosition, Asura_Vector_3 &xUsToThreatVec, float &fUsToThreatDist) const
{
    Asura_Vector_3 xOurPosition;
    GetBrain().GetPosition(xOurPosition, 0u);
    Asura_Any_Type xObjectPosition(xPosition);
    const Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(uGuid, true);
    if (pxEntity != NULL) {
        if (pxEntity->GetProperty(0x2A6AF24, xObjectPosition, Asura_Any_Type::s_xEmpty)) {
            usClassification = static_cast<unsigned short>(pxEntity->GetClassification());
            xObjectPosition.CopyTo<Asura_Vector_3>(xPosition);
            xUsToThreatVec = xPosition - xOurPosition;
            fUsToThreatDist = xUsToThreatVec.Normalise();
            xEyePosition = xPosition;
            const Sniper2_ServerEntity_Actor *pxServerActor = Sniper2_ServerEntity_Actor::FindEntity(uGuid);
            if (pxServerActor != NULL) {
                pxServerActor->GetEyesPosition(xEyePosition, true);
            }
            return true;
        } else {
            usClassification = 0;
        }
    } else {
        usClassification = 0;
    }
    return false;
}














// match: 0x014C2BF0
void Sniper2_Knowledge_System_Actor::OnPause()
{
    if (GetBestKnowledge()) {
        if (!GetProjectBrain().GetInitiallyAlerted()) {
            switch (GetBestKnowledge()->m_iSenseID) {
            case 0:
            {
                if (GetActorVisionSense()) {
                    GetActorVisionSense()->DestroyAllKnowledgeExcept(GetBestKnowledge());
                }
                if (GetActorHearingSense()) {
                    GetActorHearingSense()->DestroyAllKnowledge();
                }
                if (GetActorTouchSense()) {
                    GetActorTouchSense()->DestroyAllKnowledge();
                }
                break;
            }

            case 1:
            {
                if (GetActorVisionSense()) {
                    GetActorVisionSense()->DestroyAllKnowledge();
                }
                if (GetActorHearingSense()) {
                    GetActorHearingSense()->DestroyAllKnowledgeExcept(GetBestKnowledge());
                }
                if (GetActorTouchSense()) {
                    GetActorTouchSense()->DestroyAllKnowledge();
                }
                break;
            }

            case 2:
            {
                if (GetActorVisionSense()) {
                    GetActorVisionSense()->DestroyAllKnowledge();
                }
                if (GetActorHearingSense()) {
                    GetActorHearingSense()->DestroyAllKnowledge();
                }
                break;
            }

            default:
            {















                ASURA_ASSERTF(0, "Unknown sense type %d!\n", GetBestKnowledge()->m_iSenseID);
                break;
            }
            }
        }
    }
}
// match: 0x014C2EC0
Sniper2_Knowledge *Sniper2_Knowledge_System_Actor::GetKnowledgeOfActor(const unsigned int uActorGuid)
{
    Sniper2_Knowledge *pxVisionKnowledge = NULL;
    Sniper2_Knowledge *pxHearingKnowledge = NULL;
    Sniper2_Knowledge *pxTouchKnowledge = NULL;
    Sniper2_Sense_Vision_Actor *pxVision = GetActorVisionSense();
    if (pxVision != NULL) {
        pxVisionKnowledge = pxVision->GetVisionKnowledgeOfActor(uActorGuid);
    }
    Sniper2_Sense_Hearing_Actor *pxHearing = GetActorHearingSense();
    if (pxHearing != NULL) {
        pxHearingKnowledge = pxHearing->FindExistingKnowledge(uActorGuid, 0u, 0u);
    }
    Sniper2_Sense_Touch_Actor *pxTouch = GetActorTouchSense();
    if (pxTouch != NULL) {
        pxTouchKnowledge = pxTouch->GetList()->FindEntity(uActorGuid, true);
    }
    return EvaluateBestKnowledge(pxVisionKnowledge, pxHearingKnowledge, pxTouchKnowledge);
}










// match: 0x014C2FF0
void Sniper2_Knowledge_System_Actor::UpdateKnowledgeFromSquad(const Sniper2_SquadTarget *pxTarget)
{
    if (pxTarget == NULL) {
        return;
    }
    if (!GetActorVisionSense() || !GetActorHearingSense()) {
        return;
    }
    bool bAlreadyDoneSpecificSoundLookup = false;
    Sniper2_Knowledge *pxExistingKnowledge = GetKnowledgeOfActor(pxTarget->GetGuid());
    if (pxExistingKnowledge == NULL) {
        return;
    }
    if (pxExistingKnowledge->m_uStateInformation == 1u) {
        return;
    }
    if (Asura_Timers::GetLocalScaledTime() - pxTarget->GetBestKnowledgeTime() > pxExistingKnowledge->m_fAge) {
        return;
    }
    unsigned int uSoundType = 0x10002;
    if (!pxTarget->GetBestKnowledgeSoundID()) {
        uSoundType = 2u;
    }
    if (pxExistingKnowledge->m_iSenseID != pxTarget->GetBestKnowledgeSenseType()) {
        if (!pxTarget->GetBestKnowledgeSenseType()) {
            pxExistingKnowledge = GetActorVisionSense()->GetVisionKnowledgeOfActor(pxTarget->GetGuid());
            if (pxExistingKnowledge == NULL) {
                GetProjectBrain().CreateVisionKnowledgeOfTarget(pxTarget->GetGuid(), pxTarget->GetBestKnowledgePosition(), pxTarget->GetBestKnowledgeFootPosition());
                pxExistingKnowledge = GetActorVisionSense()->GetVisionKnowledgeOfActor(pxTarget->GetGuid());
                if (pxExistingKnowledge == NULL) {
                    return;
                }
            }
        } else {
            pxExistingKnowledge = GetActorHearingSense()->FindExistingKnowledge(pxTarget->GetGuid(), uSoundType, pxTarget->GetBestKnowledgeSoundID());
            bAlreadyDoneSpecificSoundLookup = true;
        }
    }
    if (!pxTarget->GetBestKnowledgeSenseType()) {
        pxExistingKnowledge->m_xPosition = pxTarget->GetBestKnowledgePosition();
        pxExistingKnowledge->m_xFootPosition = pxTarget->GetBestKnowledgeFootPosition();
        pxExistingKnowledge->m_fAge = Asura_Timers::GetLocalScaledTime() - pxTarget->GetBestKnowledgeTime();
        pxExistingKnowledge->m_fAgeSinceCurrent = 0.0f;
        pxExistingKnowledge->m_uPropagatedFrom = pxTarget->GetSourceOfKnowledge();
    } else if (pxTarget->GetBestKnowledgeSenseType() == 1) {
        if (GetActorHearingSense()) {
            Sniper2_Knowledge *pxKnowledgeOfSoundID = bAlreadyDoneSpecificSoundLookup ? pxExistingKnowledge : GetActorHearingSense()->FindExistingKnowledge(pxTarget->GetGuid(), uSoundType, pxTarget->GetBestKnowledgeSoundID());
            if (pxKnowledgeOfSoundID == NULL) {
                GetProjectBrain().CreateHearingKnowledgeOfTarget(pxTarget->GetGuid(), pxTarget->GetBestKnowledgePosition(), uSoundType, pxTarget->GetBestKnowledgeSoundID());
            }
        }
    }
}















// match: 0x014C3590
void Sniper2_Knowledge_System_Actor::RenderDebugInfo()
{
    Sniper2_Knowledge_System::RenderDebugInfo();
    if (GetBestKnowledge()) {
        Asura_Vector_3 xMyEyesPosition;
        GetProjectBrain().GetPosition(xMyEyesPosition, 0x2FBC62);
        const Sniper2_ServerEntity_Actor *const pxThreatActor = Sniper2_ServerEntity_Actor::FindEntity(GetBestKnowledge()->GetGuid());
        if (pxThreatActor != NULL) {
            Asura_Render::RenderLine(xMyEyesPosition, pxThreatActor->GetPosition(), 0xFF0000FF);
        }
    }
}

// pdbx: globals the PDB places in Sniper2_Knowledge_System_Actor.obj (their lines are not recorded):
//   0x019D43F0  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x019D43F4  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x019D43F8  const float LargeFloat;
//   0x019D43FC  const float Pi;
//   0x019D4400  const float fSQRT_2;
//   0x01A332EC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A332F0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A332F4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A332F8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A332FC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A33300  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A33304  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A33308  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A3330C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A33310  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A33314  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A33318  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A3331C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A33320  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A33324  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A33328  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A3332C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A33330  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A33334  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A33338  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A3333C  float dbg_fOverLoadTimeout;
//   0x01A33340  float dbg_fTimeForKnowledgeToBeHistoricalBeforeDialogueConsidered;
//   0x01E62543  unsigned char ucIgnore;
//   0x01E62544  unsigned char ucIgnore;
//   0x01E62548  const float Deg90;
//   0x01E6254C  const float fONE_OVER_SQRT_2;
//   0x01E62550  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;
//   0x01E62554  const float fASURA_PFX_PHYSICS_TIMESLICE;

// pdbx: functions the PDB places in Sniper2_Knowledge_System_Actor.obj whose lines are in other files (or that have none):
//   0x018E1B10  `dynamic initializer for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x014C3780  Asura_Hashed_List<Sniper2_Knowledge>::FindEntity  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:222
//   0x018E19D0  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x018E1AC0  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x014C37E0  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x014C16C0  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x018E1A20  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x014C3720  Axon_Knowledge_System<Sniper2_Knowledge>::RegisterKnowledgeID  c:\sourcecode\asura_root\project\axon\knowledge\axon_knowledge_system.h:112
//   0x014C3850  Axon_Knowledge_System<Sniper2_Knowledge>::DestroyKnowledge  c:\sourcecode\asura_root\project\axon\knowledge\axon_knowledge_system.h:144
//   0x014C0520  Sniper2_Sense_Touch::GetList  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sensetypes\sniper2_sense_touch.h:49
//   0x018E1A70  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
//   0x014C0250  Sniper2_Knowledge::ReadFromChunkStream  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:163
//   0x014C08F0  Sniper2_Knowledge::WriteToChunkStream  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:205
//   0x014C0B10  Sniper2_Knowledge_System::GetBrain  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge_system.h:95
//   0x014BFA10  Sniper2_Knowledge_System_Actor::GetBestKnowledge  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge_system_actor.h:72
//   0x014C0AC0  Sniper2_Knowledge_System_Actor::GetProjectBrain  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge_system_actor.h:112
//   0x014C33D0  Sniper2_SquadTarget::GetBestKnowledgeTime  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\intangible\squad\sniper2_serverentity_squad.h:183
//   0x014C3410  Sniper2_SquadTarget::GetGuid  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\intangible\squad\sniper2_serverentity_squad.h:186
//   0x014C3450  Sniper2_SquadTarget::GetBestKnowledgePosition  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\intangible\squad\sniper2_serverentity_squad.h:187
//   0x014C3490  Sniper2_SquadTarget::GetBestKnowledgeFootPosition  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\intangible\squad\sniper2_serverentity_squad.h:188
//   0x014C34D0  Sniper2_SquadTarget::GetBestKnowledgeSenseType  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\intangible\squad\sniper2_serverentity_squad.h:189
//   0x014C3510  Sniper2_SquadTarget::GetSourceOfKnowledge  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\intangible\squad\sniper2_serverentity_squad.h:190
//   0x014C3550  Sniper2_SquadTarget::GetBestKnowledgeSoundID  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\intangible\squad\sniper2_serverentity_squad.h:191
//   0x014BFA50  Sniper2_Knowledge_System_Actor::`scalar deleting destructor'  (no line entries)
//   0x014C0560  Sniper2_Knowledge::operator=  (no line entries)
//   0x0190CC50  `dynamic atexit destructor for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  (no line entries)
