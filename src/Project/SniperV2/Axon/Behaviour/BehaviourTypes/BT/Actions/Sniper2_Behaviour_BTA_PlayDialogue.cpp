#include "Sniper2_Behaviour_BTA_PlayDialogue.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_PlayDialogue.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Core/Axon_Sound_Registry.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing.h"




























// match: 0x0148E010
Sniper2_Behaviour_BTA_PlayDialogue::Sniper2_Behaviour_BTA_PlayDialogue(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_PLAY_DIALOGUE, xBrain)
{
}

// match: 0x0148E0F0
Sniper2_Behaviour_BTA_PlayDialogue::~Sniper2_Behaviour_BTA_PlayDialogue()
{
}

// match: 0x0148E150
bool Sniper2_Behaviour_BTA_PlayDialogue::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_PLAY_DIALOGUE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x0148E1D0
void Sniper2_Behaviour_BTA_PlayDialogue::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_PlayDialogue::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
    else { // RULE-EXCEPTION: R17, the target's $LN labels are one higher than without this else (match.exe --diff: $LN base +1) and lines 72-77 are a gap in its line table
    }



}

// match: 0x0148E300
void Sniper2_Behaviour_BTA_PlayDialogue::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}

// match: 0x0148E370
bool Sniper2_Behaviour_BTA_PlayDialogue::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    const Axon_BehaviourParams &xParams = GetParams();
    Asura_Any_Type xAnyType;

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_PLAY_DIALOGUE)) {

        const Sniper2_BehaviourParams_BTA_PlayDialogue &xPDParams = static_cast<const Sniper2_BehaviourParams_BTA_PlayDialogue &>(xParams);

        Asura_Enum_Wrapper xEnumValue;

        if (xPDParams.m_xDialogueTypeValue.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Enum_Wrapper>(xEnumValue)) {

            m_eDialogueType = static_cast<SNIPER2_DIALOGUE_TYPE>(xEnumValue.GetValue());
        }
        else {


            bOk = false;
        }
    }

    ChooseAndPlayDialogueEventTypeFromReadValue();

    SetFinished(true);

    SetInError(!bOk);

    return bOk;
}

// match: 0x0148E530
void Sniper2_Behaviour_BTA_PlayDialogue::ChooseAndPlayDialogueEventTypeFromReadValue()
{

    Sniper2_ServerEntity_Actor &xOurActor = GetProjectBrain().GetActor();

    switch (m_eDialogueType) {



    case SNIPER2_DIALOGUE_TYPE_HEARDFOOTSTEP:
        ProcessHeardFootStep();
        break;


    case SNIPER2_DIALOGUE_TYPE_HEARDPLAYERROCK:
        ProcessHeardRock();
        break;


    case SNIPER2_DIALOGUE_TYPE_HEARDSHOT:
        ProcessHeardShot();

        break;


    case SNIPER2_DIALOGUE_TYPE_SPOTENEMY:
        ProcessSpottedEnemy();

        break;


    case SNIPER2_DIALOGUE_TYPE_AGG_CHATTER:
        ProcessAggressiveChatter();

        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_START_FIRING:
        ProcessStartFiring();

        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_BECOME_ALERT:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_BECOME_ALERT);

        break;


    case SNIPER2_DIALOGUE_TYPE_ALERT_CHATTER:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_ALERT_CHATTER);
        break;


    case SNIPER2_DIALOGUE_TYPE_ALERT_FIND_PLAYER:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_ALERT_FIND_PLAYER);

        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_GRENADE:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_GRENADE);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_EXPLOSION:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_EXPLOSION);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_SPOTALLYCORPSE:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_SPOT_ALLY_CORPSE);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_SPOTALLYDEATH:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_SPOT_ALLY_DEATH);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_CHOSERESCUEALLY:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_CHOSE_RESCUE_ALLY);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_RESCUEALLY:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_RESCUE_ALLY);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_SEARCHFORPLAYER:
        ProcessSearchForPlayer();
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_SEARCH_FOR_PLAYER);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_INCAPACITATED:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_INCAPACITATED);
        break;


    case SNIPER2_DIALOGUE_TYPE_PASS_RETURNTOPASSIVE:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_RETURN_TO_PASSIVE);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_THROWGRENADE:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_THROW_GRENADE);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_RELOAD:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_RELOAD);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_PAIN:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_PAIN);
        break;


    case SNIPER2_DIALOGUE_TYPE_OTHER_DEATH:
        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_DEATH);
        break;

    default:
        break;
    }
}

// match: 0x0148E7F0
void Sniper2_Behaviour_BTA_PlayDialogue::ProcessHeardFootStep()
{
    if (!GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()) {

        return;
    }

    Sniper2_ServerEntity_Actor &xOurActor = GetProjectBrain().GetActor();
    SNIPER2_AI_ALERT_STATE eAlertState = GetProjectBrain().GetAlertState();


    if (GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->m_uTypeInformation == AXON_SOUND_TYPE_FOOTSTEP || GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->m_uTypeInformation == SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP) {

        if (GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {

            unsigned int uKnowledgeGuid = GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->GetGuid();

            Sniper2_ServerEntity_Actor *pxKnowledgeActor = Sniper2_ServerEntity_Actor::FindEntity(uKnowledgeGuid);

            if (pxKnowledgeActor != NULL) {

                if (pxKnowledgeActor->IsPlayer()) {

                    switch (eAlertState) {

                        case SNIPER2_ALERT_STATE_PASSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_PLAYER_FOOTSTEP); break;
                        case SNIPER2_ALERT_STATE_SUSPICIOUS: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_PLAYER_FOOTSTEP); break;
                        case SNIPER2_ALERT_STATE_AGGRESSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_AGG_HEARD_PLAYER_FOOTSTEP);
                    }
                }
            }
        }
    }

}

// match: 0x0148E9D0
void Sniper2_Behaviour_BTA_PlayDialogue::ProcessHeardRock()
{
    if (!GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()) {

        return;
    }

    Sniper2_ServerEntity_Actor &xOurActor = GetProjectBrain().GetActor();
    SNIPER2_AI_ALERT_STATE eAlertState = GetProjectBrain().GetAlertState();

    if (GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->m_uTypeInformation == SNIPER2_SOUND_TYPE_THROWN_OBJECT) {

        if (GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {

            unsigned int uKnowledgeGuid = GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->GetGuid();

            Sniper2_ServerEntity_Actor *pxKnowledgeActor = Sniper2_ServerEntity_Actor::FindEntity(uKnowledgeGuid);

            if (pxKnowledgeActor != NULL) {

                if (pxKnowledgeActor->IsPlayer()) {

                    switch (eAlertState) {

                        case SNIPER2_ALERT_STATE_PASSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_PLAYER_ROCK); break;
                        case SNIPER2_ALERT_STATE_SUSPICIOUS: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_PLAYER_ROCK); break;
                        case SNIPER2_ALERT_STATE_AGGRESSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_AGG_HEARD_PLAYER_ROCK);
                    }
                }
            }
        }
    }

}

// match: 0x0148EB90
void Sniper2_Behaviour_BTA_PlayDialogue::ProcessHeardShot()
{
    if (!GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()) {

        return;
    }

    Sniper2_ServerEntity_Actor &xOurActor = GetProjectBrain().GetActor();
    SNIPER2_AI_ALERT_STATE eAlertState = GetProjectBrain().GetAlertState();

    bool bIsAIKnowledge = false;


    if (GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->m_uTypeInformation == SNIPER2_SOUND_TYPE_SNIPER_FIRE || GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->m_uTypeInformation == SNIPER2_SOUND_TYPE_SNIPER_RICOCHET) {

        if (GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {

            unsigned int uKnowledgeGuid = GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->GetGuid();

            Sniper2_ServerEntity_Actor *pxKnowledgeActor = Sniper2_ServerEntity_Actor::FindEntity(uKnowledgeGuid);

            if (pxKnowledgeActor != NULL) {

                if (pxKnowledgeActor->IsPlayer()) {

                    if (GetProjectBrain().GetInitiallyAlerted()) {

                        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_ALRT_HEARD_PLAYER_SNIPER_SHOT);

                    } else {

                        switch (eAlertState) {

                            case SNIPER2_ALERT_STATE_PASSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_PLAYER_SNIPER_SHOT); break;
                            case SNIPER2_ALERT_STATE_SUSPICIOUS: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_PLAYER_SNIPER_SHOT);
                        }
                    }


                } else {

                    bIsAIKnowledge = true;
                }
            }
        }

    } else {
        if (GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->m_uTypeInformation == AXON_SOUND_TYPE_GUNFIRE || GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->m_uTypeInformation == AXON_SOUND_TYPE_RICOCHET) {

            if (GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {

                unsigned int uKnowledgeGuid = GetProjectBrain().GetKnowledgeSystem()->GetBestHearingKnowledge()->GetGuid();

                Sniper2_ServerEntity_Actor *pxKnowledgeActor = Sniper2_ServerEntity_Actor::FindEntity(uKnowledgeGuid);

                if (pxKnowledgeActor != NULL) {

                    if (pxKnowledgeActor->IsPlayer()) {

                        switch (eAlertState) {

                            case SNIPER2_ALERT_STATE_PASSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_PLAYER_OTHER_SHOT); break;
                            case SNIPER2_ALERT_STATE_SUSPICIOUS: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_PLAYER_OTHER_SHOT);
                        }
                    }

                    else {

                        bIsAIKnowledge = true;
                    }
                }
            }
        }
    }
    if (bIsAIKnowledge) {

        if (GetProjectBrain().GetInitiallyAlerted()) {

            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_ALRT_HEARD_ENEMY_FIRE);

        } else {

            switch (eAlertState) {

                case SNIPER2_ALERT_STATE_PASSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_HEARD_ENEMY_FIRE); break;
                case SNIPER2_ALERT_STATE_SUSPICIOUS: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_HEARD_ENEMY_FIRE);
            }
        }
    }

}

// match: 0x0148EF70
void Sniper2_Behaviour_BTA_PlayDialogue::ProcessSpottedEnemy()
{
    if (!GetProjectBrain().GetKnowledgeSystem()->GetBestKnowledge()) {

        return;
    }

    Sniper2_ServerEntity_Actor &xOurActor = GetProjectBrain().GetActor();
    SNIPER2_AI_ALERT_STATE eAlertState = GetProjectBrain().GetAlertState();

    if (GetProjectBrain().GetKnowledgeSystem()->GetBestKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {

        if (GetProjectBrain().GetKnowledgeSystem()->GetBestKnowledge()->m_iSenseID == AXON_SENSE_TYPE_VISION) {

            unsigned int uKnowledgeGuid = GetProjectBrain().GetKnowledgeSystem()->GetBestKnowledge()->GetGuid();

            Sniper2_ServerEntity_Actor *pxKnowledgeActor = Sniper2_ServerEntity_Actor::FindEntity(uKnowledgeGuid);

            if (pxKnowledgeActor != NULL) {

                if (pxKnowledgeActor->IsPlayer()) {

                    float fDistanceSq = (xOurActor.GetPosition() - pxKnowledgeActor->GetPosition()).MagnitudeSquared();

                    const float fShortRangeSq = 100.0f;
                    const float fMidRangeSq = 2500.0f;

                    if (fShortRangeSq > fDistanceSq) {

                        if (GetProjectBrain().GetInitiallyAlerted()) {

                            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_ALRT_SPOT_PLAYER_NEAR);

                        } else {

                            switch (eAlertState) {

                                case SNIPER2_ALERT_STATE_PASSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_SPOT_PLAYER_NEAR); break;
                                case SNIPER2_ALERT_STATE_SUSPICIOUS: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_SPOT_PLAYER_NEAR); break;
                                case SNIPER2_ALERT_STATE_AGGRESSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_AGG_SPOT_PLAYER_NEAR);
                            }
                        }
                    } else {

                        if (fMidRangeSq > fDistanceSq) {

                            switch (eAlertState) {

                                case SNIPER2_ALERT_STATE_PASSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_SPOT_PLAYER_MID); break;
                                case SNIPER2_ALERT_STATE_SUSPICIOUS: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_SPOT_PLAYER_MID); break;
                                case SNIPER2_ALERT_STATE_AGGRESSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_AGG_SPOT_PLAYER_MID);
                            }
                        }

                        else {

                            if (GetProjectBrain().GetInitiallyAlerted()) {

                                xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_ALRT_SPOT_PLAYER_FAR);

                            } else {

                                switch (eAlertState) {

                                    case SNIPER2_ALERT_STATE_PASSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_SPOT_PLAYER_FAR); break;
                                    case SNIPER2_ALERT_STATE_SUSPICIOUS: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_SPOT_PLAYER_FAR);
                                }
                            }
                        }
                    }
                }
                else {

                    if (pxKnowledgeActor != NULL && !pxKnowledgeActor->IsADeadBody()) {

                        switch (eAlertState) {

                            case SNIPER2_ALERT_STATE_PASSIVE: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_PASS_SPOT_ENEMY); break;
                            case SNIPER2_ALERT_STATE_SUSPICIOUS: xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_SPOT_ENEMY);
                        }
                    }
                }
            }
        }
    }

}

// match: 0x0148F3F0
void Sniper2_Behaviour_BTA_PlayDialogue::ProcessAggressiveChatter()
{
    if (!GetProjectBrain().GetKnowledgeSystem()->GetBestKnowledge()) {

        return;
    }

    Sniper2_ServerEntity_Actor &xOurActor = GetProjectBrain().GetActor();

    if (GetProjectBrain().GetKnowledgeSystem()->GetBestKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {

        unsigned int uKnowledgeGuid = GetProjectBrain().GetKnowledgeSystem()->GetBestKnowledge()->GetGuid();

        Sniper2_ServerEntity_Actor *pxKnowledgeActor = Sniper2_ServerEntity_Actor::FindEntity(uKnowledgeGuid);

        if (pxKnowledgeActor != NULL && pxKnowledgeActor->IsPlayer()) {

            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_AGG_CHATTER_PLAYER);
            return;
        }

        if (pxKnowledgeActor != NULL && pxKnowledgeActor->IsADeadBody()) {

            return;
        }
    }

    xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_AGG_CHATTER_OTHER);
}

// match: 0x0148F5C0
void Sniper2_Behaviour_BTA_PlayDialogue::ProcessStartFiring()
{
    if (!GetProjectBrain().GetKnowledgeSystem()->GetBestKnowledge()) {

        return;
    }

    Sniper2_ServerEntity_Actor &xOurActor = GetProjectBrain().GetActor();

    if (GetProjectBrain().GetKnowledgeSystem()->GetBestKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {

        unsigned int uKnowledgeGuid = GetProjectBrain().GetKnowledgeSystem()->GetBestKnowledge()->GetGuid();

        Sniper2_ServerEntity_Actor *pxKnowledgeActor = Sniper2_ServerEntity_Actor::FindEntity(uKnowledgeGuid);

        if (pxKnowledgeActor != NULL && pxKnowledgeActor->IsPlayer()) {

            xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_START_FIRING_PLAYER);
            return;
        }

        if (pxKnowledgeActor != NULL && pxKnowledgeActor->IsADeadBody()) {

            return;
        }
    }

    xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_START_FIRING_OTHER);
}

// match: 0x0148F790
void Sniper2_Behaviour_BTA_PlayDialogue::ProcessSearchForPlayer()
{
    SNIPER2_AI_ALERT_STATE eAlertState = GetProjectBrain().GetAlertState();
    Sniper2_ServerEntity_Actor &xOurActor = GetProjectBrain().GetActor();

    if (eAlertState == SNIPER2_ALERT_STATE_SUSPICIOUS) {

        xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_SUSP_SEARCH_FOR_PLAYER);

        return;
    }
    xOurActor.PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_SEARCH_FOR_PLAYER);

}

// match: 0x0148F830
void Sniper2_Behaviour_BTA_PlayDialogue::Deactivate()
{
    Axon_Behaviour::Deactivate();
}
