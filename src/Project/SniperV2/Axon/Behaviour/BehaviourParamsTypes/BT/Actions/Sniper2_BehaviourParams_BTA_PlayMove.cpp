#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_PlayMove.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_System.h"
#include "Core/Axon_Project_Move_Registry.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Entity/Container/Asura_ContainerState.h"













































// match: 0x014B0BC0
// Sniper2_BehaviourParams_BTA_PlayMove::Sniper2_BehaviourParams_BTA_PlayMove
Sniper2_BehaviourParams_BTA_PlayMove::Sniper2_BehaviourParams_BTA_PlayMove(const unsigned int uBehaviourType)
    : PARENT(uBehaviourType), m_pxRuntimeData(NULL)
{
}
// match: 0x014B0D40
Sniper2_BehaviourParams_BTA_PlayMove::~Sniper2_BehaviourParams_BTA_PlayMove()
{
    if (m_pxRuntimeData != NULL)
    {
        delete m_pxRuntimeData;
        m_pxRuntimeData = NULL;
    }
}
// match: 0x014B0E20
bool Sniper2_BehaviourParams_BTA_PlayMove::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_PLAY_MOVE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B0EA0
void Sniper2_BehaviourParams_BTA_PlayMove::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion <= uCURRENT_CHUNK_VERSION) {

        Sniper2_Move_DescNode *pxMoveDescNode = static_cast<Sniper2_Move_DescNode *>(Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(m_uMoveHashID));
        if (pxMoveDescNode != NULL) {

            m_pxRuntimeData = pxMoveDescNode->CreateRuntimeData();
            pxMoveDescNode->ReadRuntimeDataFromChunkStream(m_pxRuntimeData, xStream);




        } else {

            ASURA_ASSERTF(false, "ReadFromChunkStream() - Failed to get move (%u) from MoveRegistry. Has the move been removed.", m_uMoveHashID);
        }

    } else {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_PlayMove::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}
// match: 0x014B10C0
void Sniper2_BehaviourParams_BTA_PlayMove::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    Sniper2_Move_DescNode *pxMoveDescNode = static_cast<Sniper2_Move_DescNode *>(Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(m_uMoveHashID));
    if (pxMoveDescNode != NULL) {

        if (pxMoveDescNode->HasRuntimeData()) {

            if (m_pxRuntimeData != NULL) {

                pxMoveDescNode->WriteRuntimeDataToChunkStream(m_pxRuntimeData, xStream);

            } else {

                ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_PlayMove::WriteToChunkStream - runtime data missing for move (%08x) that requires it.", m_uMoveHashID);
            }
        }
    }
    else {

        ASURA_ASSERTF(false, "WriteToChunkStream() - Failed to get move (%u) from MoveRegistry. Has the move been removed.", m_uMoveHashID);
    }
}
