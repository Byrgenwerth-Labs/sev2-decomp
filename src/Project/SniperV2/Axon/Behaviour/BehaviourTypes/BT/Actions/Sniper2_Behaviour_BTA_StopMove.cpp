#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_StopMove.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_StopMove.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"


























// match: 0x01496A50
Sniper2_Behaviour_BTA_StopMove::Sniper2_Behaviour_BTA_StopMove(Axon_Brain &xBrain) : Axon_Behaviour_BTA_Base(1035u, xBrain)
{
}
// match: 0x01496B30
Sniper2_Behaviour_BTA_StopMove::~Sniper2_Behaviour_BTA_StopMove()
{
}
// match: 0x01496B90
bool Sniper2_Behaviour_BTA_StopMove::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 1035u) || PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01496C20
void Sniper2_Behaviour_BTA_StopMove::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uCURRENT_CHUNK_VERSION> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(0u, 0xFFFFFFFFu))
    {
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x01496CE0
void Sniper2_Behaviour_BTA_StopMove::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01496D50
bool Sniper2_Behaviour_BTA_StopMove::Activate()
{
    bool bOk = PARENT::Activate();
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(1035u))
    {
        SetFinished(true);
        SetInError(true);
        return false;
    }

    const Sniper2_BehaviourParams_BTA_StopMove &xSMParams = static_cast<const Sniper2_BehaviourParams_BTA_StopMove &>(xParams);
    const Sniper2_ClientEntity_Actor *pxClientOwner = GetProjectBrain().GetClientActor();
    if (pxClientOwner != NULL &&
        pxClientOwner->GetMovementSystem() != NULL &&
        pxClientOwner->GetMovementSystem()->GetCurrentMove() != NULL &&
        pxClientOwner->GetMovementSystem()->GetCurrentMove()->GetHash() == xSMParams.m_uMoveID)
    {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(187, sizeof(Asura_Msg_Move), 0, NULL);
        if (pxMessage != NULL)
        {
            const unsigned int uOwnerGuid = GetBrain().GetOwnerGuid();
            Asura_Msg_Move *pxData = static_cast<Asura_Msg_Move *>(pxMessage->GetData());
            if (pxData != NULL)
            {
                pxData->ClearFlags();
                pxData->SetMoveID(xSMParams.m_uMoveID);
                pxData->SetIgnoredByOwner(false);
            }
            pxMessage->SetToGuid(uOwnerGuid);
            pxMessage->SetFromGuid(uOwnerGuid);
            Asura_Network::Send(pxMessage, true, true);
        }
    }

    SetFinished(true);
    return bOk;
}
