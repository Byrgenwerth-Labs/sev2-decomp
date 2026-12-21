#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_PlayMove.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_PlayMove.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Core/Axon_Project_Move_Registry.h"
#include "Core/Axon_System.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"























// match: 0x0148FE20
Sniper2_Behaviour_BTA_PlayMove::Sniper2_Behaviour_BTA_PlayMove(Axon_Brain &xBrain)
    : Axon_Behaviour_BTA_PlayMove(xBrain)
{
}
// match: 0x0148FF00
Sniper2_Behaviour_BTA_PlayMove::~Sniper2_Behaviour_BTA_PlayMove()
{
}
// match: 0x0148FF60
bool Sniper2_Behaviour_BTA_PlayMove::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0148FFE0
void Sniper2_Behaviour_BTA_PlayMove::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_PlayMove::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
    else // RULE-EXCEPTION: R17, emits no code; without it the relocation CRC fails ($LN base +1, match.exe CRC solver); lines 68..71 have no line entries
    {
        return;
    }
}
// match: 0x01490110
void Sniper2_Behaviour_BTA_PlayMove::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01490180
void Sniper2_Behaviour_BTA_PlayMove::Deactivate()
{
    Axon_Behaviour::Deactivate();




    Asura_ClientEntity_PhysicalObject *pxClientOwner = GetProjectBrain().GetClientActor();
    if (pxClientOwner == NULL)
    {
        return;
    }




    if (pxClientOwner->GetMovementSystem() && pxClientOwner->GetMovementSystem()->GetCurrentMove() && pxClientOwner->GetMovementSystem()->GetCurrentMove()->GetHash() == GetMoveHashID())
    {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_ABORT, sizeof(Asura_Msg_Move), 0, NULL);
        if (pxMessage != NULL)
        {
            const unsigned int uOwnerGuid = GetBrain().GetOwnerGuid();
            Asura_Msg_Move *pxData = static_cast<Asura_Msg_Move *>(pxMessage->GetData());

            if (pxData != NULL)
            {
                pxData->ClearFlags();
                pxData->SetMoveID(GetMoveHashID());
                pxData->SetIgnoredByOwner(false);
            }

            pxMessage->SetToGuid(uOwnerGuid);
            pxMessage->SetFromGuid(uOwnerGuid);
            Asura_Network::Send(pxMessage, true, true);
        }
    }

}

// match: 0x014903E0
bool Sniper2_Behaviour_BTA_PlayMove::UpdateMessageData()
{
    bool bOk = Axon_Behaviour_BTA_PlayMove::UpdateMessageData();

    Axon_Move_Registry *const pxMoveRegistry = Axon_System::GetMoveRegistry();
    ASURA_ASSERT(pxMoveRegistry, "Axon System MoveRegistary is NULL and we're trying to start a move");

    if (GetMoveMsgData())
    {
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_PLAY_MOVE))
        {
            const Sniper2_BehaviourParams_BTA_PlayMove &xPAParams = static_cast<const Sniper2_BehaviourParams_BTA_PlayMove &>(xParams);
            if (xPAParams.m_pxRuntimeData != NULL && pxMoveRegistry != NULL)
            {
                Sniper2_Move_DescNode *pxMoveDescNode = static_cast<Sniper2_Move_DescNode *>(pxMoveRegistry->GetMoveDescNodeByHash(xPAParams.m_uMoveHashID));
                if (pxMoveDescNode != NULL)
                {
                    return pxMoveDescNode->UpdateMessageData(*this, GetMoveMsgData(), xPAParams.m_pxRuntimeData);
                }
            }
        }
    }
    return bOk;
}
