#include "Sniper2_Behaviour_BTA_ReactToGrenade.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_Movement.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves_AI.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ServerProjectile_GenericProjectile.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing_Actor.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01A32300
static float dbg_fDistanceToCare = 15.0f;
// data: 0x01A32304
static const char *s_aszStateNames[9] = {
    "RTG_STATE_LOOK",
    "RTG_STATE_BARK",
    "RTG_STATE_RUN",
    "RTG_STATE_ANALYSE",
    "RTG_STATE_COWER",
    "RTG_STATE_REACT",
    "RTG_STATE_RECOVER",
    "RTG_STATE_WAITFORRECOVERY",
    "RTG_NUM_STATES"
};
// data: 0x01A32328
static float dbg_fCosTolerance = 0.998628974f;































// match: 0x01490630
// Sniper2_Behaviour_BTA_ReactToGrenade::Sniper2_Behaviour_BTA_ReactToGrenade
Sniper2_Behaviour_BTA_ReactToGrenade::Sniper2_Behaviour_BTA_ReactToGrenade(Axon_Brain &xBrain)
    : Axon_Behaviour_BTA_Base(SNIPER2_BEHAVIOUR_TYPE_BTA_REACTTOGRENADE, xBrain), m_eState(RTG_NUM_STATES), m_uGrenadeReactingTo(ASURA_GUID_UNREGISTERED), m_fLookAtTimer(0.0f), m_pxAStarFunctor(NULL), m_pxRefineFunctor(NULL), m_xDirectionToAvoid(Asura_Maths::ZeroVector3)
{
}
// match: 0x014907C0
bool Sniper2_Behaviour_BTA_ReactToGrenade::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_REACTTOGRENADE) ? true : Axon_Behaviour_BTA_Base::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x01490840
void Sniper2_Behaviour_BTA_ReactToGrenade::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_ReactToGrenade::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    Axon_Behaviour_BTA_Base::ReadFromChunkStream(xStream);

    Asura_ReadFromStream_Enum_Wrapper<State> xWrapper(m_eState);
    xReadHelper.Read(1u, xWrapper);
    xReadHelper.Read(1u, m_uGrenadeReactingTo);
    xReadHelper.Read(2u, m_xDirectionToAvoid);
}

// match: 0x014909F0
void Sniper2_Behaviour_BTA_ReactToGrenade::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_Behaviour_BTA_Base::WriteToChunkStream(xStream);

    Asura_WriteToStream_Enum_Wrapper<State> xWrapper(m_eState);
    xStream << xWrapper;
    xStream << m_uGrenadeReactingTo;
    xStream << m_xDirectionToAvoid;
}
// match: 0x01490AE0
bool Sniper2_Behaviour_BTA_ReactToGrenade::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_REACTTOGRENADE)) {


        return false;
    }



    m_uGrenadeReactingTo = ASURA_GUID_UNREGISTERED;
    m_eState = RTG_NUM_STATES;

    if (!bOk) {

        SetFinished(true);
        SetInError(true);
    }

    return bOk;
}
// match: 0x01490BD0
void Sniper2_Behaviour_BTA_ReactToGrenade::Deactivate()
{
    Axon_Behaviour::Deactivate();


    Sniper2_Behaviour_Movement *pxMovement = static_cast<Sniper2_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
    if (pxMovement != NULL) {

        pxMovement->AsynchStopWork();
    }

    Cleanup();
}

// match: 0x01490C70
void Sniper2_Behaviour_BTA_ReactToGrenade::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    if (IsFinished()) return;

    bool bIncapacitated = GetProjectBrain().GetActor().GetStance() == SNIPER2_INCAPACITATED;
    if (bIncapacitated) return;

    Sniper2_ServerProjectile_GenericProjectile *pxProjectileReactingTo = NULL;
    if (m_uGrenadeReactingTo == ASURA_GUID_UNREGISTERED) {




        Sniper2_Sense_Hearing_Actor *pxHearing = GetProjectBrain().GetActorKnowledgeSystem() != NULL ? GetProjectBrain().GetActorKnowledgeSystem()->GetActorHearingSense() : NULL;

        if (pxHearing != NULL) {

            Sniper2_Knowledge *pxKnowledge = pxHearing->GetMostRecentSoundByType(SNIPER2_SOUND_TYPE_GRENADE);
            if (pxKnowledge != NULL) {

                Asura_Vector_3 xOwnerPosition;
                GetProjectBrain().GetPosition(xOwnerPosition, 0u);
                if ((xOwnerPosition - pxKnowledge->m_xFootPosition).MagnitudeSquared() < dbg_fDistanceToCare * dbg_fDistanceToCare) {


                    Sniper2_ServerProjectile_GenericProjectile *pxProjectile = Sniper2_ServerProjectile_GenericProjectile::FindEntity(pxKnowledge->m_uActualSource);
                    if (pxProjectile != NULL && pxProjectile->IsAvoidedByAI()) {





                        pxProjectileReactingTo = pxProjectile;
                        m_uGrenadeReactingTo = pxProjectile->GetGuid();
                        SetState(RTG_STATE_ANALYSE);
                        m_fLookAtTimer = 0.0f;
                        GetProjectBrain().SetReactingToGrenade(true);
                    }
                }
            }
        }
    }



    if (m_uGrenadeReactingTo == ASURA_GUID_UNREGISTERED) return;


    if (pxProjectileReactingTo == NULL) {

        pxProjectileReactingTo = Sniper2_ServerProjectile_GenericProjectile::FindEntity(m_uGrenadeReactingTo);
    }











    while (m_eState != RTG_NUM_STATES) {


        State eCurrentState = m_eState;

        switch (m_eState) {
        case RTG_STATE_ANALYSE:


            Analyse(fTimeslice);
            break;
        case RTG_STATE_LOOK:



            LookAt(fTimeslice);
            break;
        case RTG_STATE_RECOVER:



            Recover(fTimeslice);
            break;
        case RTG_STATE_WAITFORRECOVERY:



            WaitForRecovery(fTimeslice);
            break;
        case RTG_STATE_COWER:



            Cower(fTimeslice);
            break;
        case RTG_STATE_REACT:



            React(fTimeslice);
            break;
        default:
            break;










        }
        if (eCurrentState == m_eState) {

            return;
        }
    }
}
// match: 0x014910A0
Axon_Project_Brain &Sniper2_Behaviour_BTA_ReactToGrenade::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}

// match: 0x014910F0
void Sniper2_Behaviour_BTA_ReactToGrenade::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);





    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s: %s", GetParams().GetName(), s_aszStateNames[m_eState]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}











// match: 0x01491200
void Sniper2_Behaviour_BTA_ReactToGrenade::LookAt(float fTimeslice)
{


    Sniper2_ClientEntity_Actor *pxClientActor = GetProjectBrain().GetClientActor();
    if (pxClientActor != NULL && pxClientActor->GetMovementSystem() != NULL && pxClientActor->GetMovementSystem()->IsMoveInProgress()) {

        const Asura_Move *pxMove = pxClientActor->GetMovementSystem()->GetCurrentMove();
        if (pxMove != NULL && pxMove->GetHash() == Sniper2_Move_MoveWithTargetPosAndOri::GetStaticHash()) {

            pxClientActor->GetMovementSystem()->AbortCurrentMove(true, false);
            SetState(RTG_STATE_COWER);
            m_fLookAtTimer = 0.0f;
            return;
        }
    }


    Sniper2_ServerProjectile_GenericProjectile *pxProjectile = Sniper2_ServerProjectile_GenericProjectile::FindEntity(m_uGrenadeReactingTo);
    if (pxProjectile != NULL) {



        Asura_Vector_3 xEyesPosition;
        GetBrain().GetPosition(xEyesPosition, 0x2FBC62);

        Asura_Vector_3 xDesiredLookDirection = pxProjectile->GetPosition() - xEyesPosition;
        xDesiredLookDirection.Normalise();

        Asura_Vector_3 xCurrentLookDirection;
        GetBrain().GetLookDirection(xCurrentLookDirection);

        const float fDot = xDesiredLookDirection * xCurrentLookDirection;
        GetBrain().SetLookDirection(xDesiredLookDirection, Axon_Brain::SetParams(false, 1002u));

        m_fLookAtTimer -= fTimeslice;

        if (fDot > dbg_fCosTolerance && 0.0f >= m_fLookAtTimer) {

            SetState(RTG_STATE_COWER);
        }

    } else {

        SetState(RTG_NUM_STATES);
    }
}
// match: 0x01491660
void Sniper2_Behaviour_BTA_ReactToGrenade::Bark(float fTimeslice)
{

    GetProjectBrain().GetActor().PlayDialogue(Sniper2_ServerEntity_Actor::DIALOGUE_TYPE_OTHER_GRENADE);
}
// match: 0x014916D0
void Sniper2_Behaviour_BTA_ReactToGrenade::Recover(float fTimeslice)
{






    Sniper2_ServerProjectile_GenericProjectile *pxProjectile = Sniper2_ServerProjectile_GenericProjectile::FindEntity(m_uGrenadeReactingTo);

    Sniper2_ClientEntity_Actor *pxClientActor = GetProjectBrain().GetClientActor();



    if (pxClientActor != NULL && pxClientActor->GetMovementSystem() != NULL && pxClientActor->GetMovementSystem()->GetCurrentMove() != NULL && pxClientActor->GetMovementSystem()->GetCurrentMove()->GetHash() == Sniper2_Move_GrenadeReaction::GetStaticHash()) {

        return;
    }

    if (pxProjectile == NULL) {

        StartLookAroundMove();
        SetState(RTG_STATE_WAITFORRECOVERY);
    }

}
// match: 0x01491830
void Sniper2_Behaviour_BTA_ReactToGrenade::WaitForRecovery(float fTimeslice)
{
    Sniper2_ClientEntity_Actor *pxClientActor = GetProjectBrain().GetClientActor();



    if (pxClientActor != NULL && pxClientActor->GetMovementSystem() != NULL && pxClientActor->GetMovementSystem()->GetCurrentMove() != NULL && pxClientActor->GetMovementSystem()->GetCurrentMove()->GetHash() == Sniper2_Move_LookAround::GetStaticHash()) {

        return;
    }

    SetState(RTG_NUM_STATES);
}
// match: 0x01491930
void Sniper2_Behaviour_BTA_ReactToGrenade::Analyse(float fTimeslice)
{








    Sniper2_ServerProjectile_GenericProjectile *pxProjectile = Sniper2_ServerProjectile_GenericProjectile::FindEntity(m_uGrenadeReactingTo);
    if (pxProjectile == NULL) {

        SetState(RTG_NUM_STATES);
        return;
    } else { } // RULE-EXCEPTION: R17, without this else and the one at L432 the relocation CRC is $LN base -2 (match.exe --diff); L422-423 have no line entry

    Sniper2_ClientEntity_Actor *pxOwnerClient = GetProjectBrain().GetClientActor();
    const bool bIsDismounting = pxOwnerClient != NULL && pxOwnerClient->IsDismounting();



    if (bIsDismounting || GetProjectBrain().GetActor().GetOccupiedTurretGuid() != ASURA_GUID_UNREGISTERED) {

        return;
    } else { } // RULE-EXCEPTION: R17, without this else and the one at L422 the relocation CRC is $LN base -2 (match.exe --diff); L432-433 have no line entry

    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);

    Asura_Vector_3 xProjectilePosition(pxProjectile->GetPosition());

    Asura_Matrix_3x3 xOwnerOrientation;
    GetBrain().GetOrientation(xOwnerOrientation);
    Asura_Vector_3 xOwnerForward(xOwnerOrientation.e13, 0.0f, xOwnerOrientation.e33);
    xOwnerForward.Normalise();
    Asura_Vector_3 xToGrenade = xProjectilePosition - xOwnerPosition;
    xToGrenade.y = 0.0f;
    xToGrenade.Normalise();

    if (-0.866 > xToGrenade * xOwnerForward) {


        SetState(RTG_STATE_LOOK);

    } else {

        Sniper2_Behaviour_Movement *pxMovement = static_cast<Sniper2_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
        if (pxMovement == NULL) {

            pxMovement = static_cast<Sniper2_Behaviour_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));
            if (pxMovement != NULL) {




                Asura_Navigation::AwayFromPathFindFunctor *pxAwayFromFunctor = static_cast<Asura_Navigation::AwayFromPathFindFunctor *>(GetBrain().CreateNavigationFunctor(51));
                if (pxAwayFromFunctor != NULL) {

                    pxAwayFromFunctor->SetTestParams(GetBrain().GetTestParams());
                    pxAwayFromFunctor->SetAPParams(GetBrain().GetAPParams());
                    pxAwayFromFunctor->SetFromPos(xOwnerPosition);
                    pxAwayFromFunctor->SetAvoidPosAndDistance(pxProjectile->GetPosition(), dbg_fDistanceToCare);

                } else {

                    SetState(RTG_STATE_COWER);
                }

                m_pxAStarFunctor = pxAwayFromFunctor;




                Asura_Navigation::PathStripAndSmoothFunctor *pxRefineFunctor = static_cast<Asura_Navigation::PathStripAndSmoothFunctor *>(GetBrain().CreateNavigationFunctor(511));
                if (pxRefineFunctor != NULL) {

                    pxRefineFunctor->SetTestParams(GetBrain().GetTestParams());
                    pxRefineFunctor->SetAPParams(GetBrain().GetAPParams());
                }

                m_pxRefineFunctor = pxRefineFunctor;

                if (m_pxAStarFunctor != NULL) {

                    pxMovement->AsynchFindPath(*m_pxAStarFunctor, m_pxRefineFunctor);
                }
            }
        }

        if (pxMovement == NULL || pxMovement->IsInError()) {

            SetState(RTG_STATE_COWER);

        } else {

            Asura_Navigation::NavigationFunctor::Status eStatus = pxMovement->GetSearchStatus();
            if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {

                SetState(RTG_STATE_COWER); return;
            }
            if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {

                Asura_Vector_3 xPositionAfter1m(Asura_Maths::ZeroVector3);
                bool bAtDestination = false;
                Asura_Navigation::GetNearestPositionOnPath(pxMovement->GetPath().Front(), pxMovement->GetPath().Front()->Data().m_xPosition, 1.0f, xPositionAfter1m, bAtDestination, NULL);
                if (!bAtDestination) {

                    if ((xPositionAfter1m - xProjectilePosition).MagnitudeSquared() < (xOwnerPosition - xProjectilePosition).MagnitudeSquared()) {


                        SetState(RTG_STATE_COWER);

                    } else {

                        m_xDirectionToAvoid = xPositionAfter1m - xOwnerPosition;
                        m_xDirectionToAvoid.Normalise();
                        SetState(RTG_STATE_REACT);
                    }

                } else {

                    SetState(RTG_STATE_COWER);
                }
            }
        }
    }




}
// match: 0x01492190
void Sniper2_Behaviour_BTA_ReactToGrenade::Cower(float fTimeslice)
{


    Sniper2_ServerProjectile_GenericProjectile *pxProjectile = Sniper2_ServerProjectile_GenericProjectile::FindEntity(m_uGrenadeReactingTo);
    if (pxProjectile == NULL) {

        Cleanup();
        AbortMove();

        return;
    }


    bool bPlayingMove = false;
    Sniper2_ClientEntity_Actor *pxOwnerClient = GetProjectBrain().GetClientActor();



    if (pxOwnerClient != NULL && pxOwnerClient->GetMovementSystem() != NULL && pxOwnerClient->GetMovementSystem()->GetCurrentMove() != NULL && pxOwnerClient->GetMovementSystem()->GetCurrentMove()->GetHash() == Sniper2_Move_GrenadeReaction::GetStaticHash()) {

        bPlayingMove = true;
    }

    if (!bPlayingMove) {

        StartMove();
    }
}
// match: 0x014922D0
void Sniper2_Behaviour_BTA_ReactToGrenade::React(float fTimeslice)
{
    StartMove();
    SetState(RTG_STATE_RECOVER);
}
// match: 0x01492330
void Sniper2_Behaviour_BTA_ReactToGrenade::SetState(Sniper2_Behaviour_BTA_ReactToGrenade::State eNewState)
{
    switch (eNewState) {
    case RTG_STATE_COWER:
    case RTG_STATE_REACT:


        Bark(0.0f);
        break;

    case RTG_NUM_STATES:


        Cleanup();
        break;








    }
    m_eState = eNewState;
}
// match: 0x014923D0
void Sniper2_Behaviour_BTA_ReactToGrenade::StartMove()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Message_GrenadeReaction), 0, NULL);
    if (pxMessage != NULL) {

        Sniper2_Message_GrenadeReaction *pxMsgData = static_cast<Sniper2_Message_GrenadeReaction *>(pxMessage->GetData());

        if (pxMsgData != NULL) {

            pxMsgData->ClearFlags();
            pxMsgData->SetMoveID(Sniper2_Move_GrenadeReaction::GetStaticHash());
            pxMsgData->m_xDirection = m_xDirectionToAvoid;
        }

        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetBrain().GetOwnerGuid());
        Asura_Network::Send(pxMessage, true, true);
    }
}
// match: 0x014924C0
void Sniper2_Behaviour_BTA_ReactToGrenade::StartLookAroundMove()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Msg_MoveStart), 0, NULL);
    if (pxMessage != NULL) {

        Sniper2_Msg_MoveStart *pxMsgData = static_cast<Sniper2_Msg_MoveStart *>(pxMessage->GetData());

        if (pxMsgData != NULL) {

            pxMsgData->ClearFlags();
            pxMsgData->SetMoveID(Sniper2_Move_LookAround::GetStaticHash());
        }

        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetBrain().GetOwnerGuid());
        Asura_Network::Send(pxMessage, true, true);
    }

}
// match: 0x014925A0
void Sniper2_Behaviour_BTA_ReactToGrenade::AbortMove()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_ABORT, sizeof(Asura_Msg_Move), 0, NULL);
    if (pxMessage != NULL) {

        Asura_Msg_Move *pxMsgData = static_cast<Asura_Msg_Move *>(pxMessage->GetData());

        if (pxMsgData != NULL) {

            pxMsgData->ClearFlags();
            pxMsgData->SetMoveID(Sniper2_Move_GrenadeReaction::GetStaticHash());
        }

        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetBrain().GetOwnerGuid());
        Asura_Network::Send(pxMessage, true, true);
    }
}
// match: 0x01492680
void Sniper2_Behaviour_BTA_ReactToGrenade::Cleanup()
{
    m_uGrenadeReactingTo = ASURA_GUID_UNREGISTERED;
    GetProjectBrain().SetReactingToGrenade(false);
    DestroyChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, true, false);
    if (m_pxAStarFunctor != NULL) { GetBrain().DestroyNavigationFunctor(m_pxAStarFunctor); m_pxAStarFunctor = NULL; }
    if (m_pxRefineFunctor != NULL) { GetBrain().DestroyNavigationFunctor(m_pxRefineFunctor); m_pxRefineFunctor = NULL; }
    m_xDirectionToAvoid = Asura_Maths::ZeroVector3;
}
