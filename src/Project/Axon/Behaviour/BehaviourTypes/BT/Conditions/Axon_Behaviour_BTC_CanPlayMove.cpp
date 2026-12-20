#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_CanPlayMove.h"

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_CanPlayMove.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Core/Axon_System.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Rendering/Asura_Font_System.h"



































// match: 0x01834090
Axon_Behaviour_BTC_CanPlayMove::Axon_Behaviour_BTC_CanPlayMove(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_CAN_PLAY_MOVE, xBrain)
    , m_uCanPlayMoveFlags(0u)
{
    m_fCachedCheckConditionTimeStamp = Asura_Timers::GetServerAbsoluteTime();
}
// match: 0x018341E0
bool Axon_Behaviour_BTC_CanPlayMove::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_CAN_PLAY_MOVE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01834260
void Axon_Behaviour_BTC_CanPlayMove::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {


        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_CanPlayMove::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x01834390
void Axon_Behaviour_BTC_CanPlayMove::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}




// match: 0x01834400
void Axon_Behaviour_BTC_CanPlayMove::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_CAN_PLAY_MOVE)) {
        return;
    }
    const Axon_BehaviourParams_BTC_CanPlayMove &xCPMParams = static_cast<const Axon_BehaviourParams_BTC_CanPlayMove &>(xParams);
    Axon_Move_DescNode *pxMoveDescNode = Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(xCPMParams.m_uMoveHashID);
    if (pxMoveDescNode != NULL && pxMoveDescNode->GetMoveName()) {
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s: %s: TV-%s", GetConditionString(), xCPMParams.GetName(), pxMoveDescNode->GetMoveName(), xCPMParams.m_bTrueOrFalse ? "true" : "false");
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        return;
    }
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s: %u", GetConditionString(), xCPMParams.GetName(), xCPMParams.m_uMoveHashID);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}















































// match: 0x01834680
bool Axon_Behaviour_BTC_CanPlayMove::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    if (m_fCachedCheckConditionTimeStamp == Asura_Timers::GetServerAbsoluteTime()) {
        return m_bCachedCheckConditionResult;
    }
    m_bCachedCheckConditionResult = 0;
    m_fCachedCheckConditionTimeStamp = Asura_Timers::GetServerAbsoluteTime();
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_CAN_PLAY_MOVE)) {
        return false;
    }
    const Axon_BehaviourParams_BTC_CanPlayMove &xCPMParams = static_cast<const Axon_BehaviourParams_BTC_CanPlayMove &>(xParams);

    Asura_Any_Type xAnyType;
    Asura_GuidAndUserData xGuidAndType;
    if (xCPMParams.m_xObjectToCheck.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty)) {
        if (xAnyType.CopyTo<Asura_GuidAndUserData>(xGuidAndType)) {
            Asura_ClientEntity_PhysicalObject *pxClientPhysObjToCheck = Asura_ClientEntity_PhysicalObject::FindEntity(xGuidAndType.m_uGuid);
            if (pxClientPhysObjToCheck == NULL || !pxClientPhysObjToCheck->GetMovementSystem()) {
                return false;
            }

            const Asura_Move *pxMove = pxClientPhysObjToCheck->GetMovementSystem()->GetMove(xCPMParams.m_uMoveHashID);
            if (pxMove != NULL) {
                bool bCanBeStarted = pxMove->CanBeStarted(NULL);
                m_bCachedCheckConditionResult = (xCPMParams.m_bTrueOrFalse && bCanBeStarted) ? true : false;
                return m_bCachedCheckConditionResult;
            }
        }
    }
    return false;
}
