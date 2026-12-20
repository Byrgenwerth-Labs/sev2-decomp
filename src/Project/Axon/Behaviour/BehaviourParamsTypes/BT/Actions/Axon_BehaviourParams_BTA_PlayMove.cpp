#include "Axon_BehaviourParams_BTA_PlayMove.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_System.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"










































// match: 0x0185EBB0
Axon_BehaviourParams_BTA_PlayMove::Axon_BehaviourParams_BTA_PlayMove(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_PLAY_MOVE, uBehaviourType)
    , m_uMoveHashID(0)
    , m_pxMsgMove(NULL), m_xCanBeInterrupted(true)
{
    SetRequestUpdateOnFinish(true);








}
// match: 0x0185ED50
Axon_BehaviourParams_BTA_PlayMove::~Axon_BehaviourParams_BTA_PlayMove()
{
    delete m_pxMsgMove;
}
// match: 0x0185EDD0
bool Axon_BehaviourParams_BTA_PlayMove::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_PLAY_MOVE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0185EE50
// stop: relocation CRC only (bytes and referents exact; ucIgnore scope and internal label numbering)
void Axon_BehaviourParams_BTA_PlayMove::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion <= uCURRENT_CHUNK_VERSION) {

        if (uVersion == 0) {

            xStream >> m_uMoveHashID;
            Axon_Move_DescNode *pxMoveDescNode = Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(m_uMoveHashID);
            if (pxMoveDescNode != NULL) {

                m_pxMsgMove = pxMoveDescNode->CreateMoveMessage();
                pxMoveDescNode->ReadFromChunkStream(m_pxMsgMove, xStream);
            }
        }
        else if (uVersion == 1) {
            bool bSavedOutMsg;

            xStream >> m_uMoveHashID;
            bSavedOutMsg = false;
            xStream >> bSavedOutMsg;
            if (bSavedOutMsg) {

                unsigned int uMsgSize = 0;
                xStream >> uMsgSize;
                Axon_Move_DescNode *pxMoveDescNode = Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(m_uMoveHashID);
                if (pxMoveDescNode != NULL) {

                    m_pxMsgMove = pxMoveDescNode->CreateMoveMessage();
                    pxMoveDescNode->ReadFromChunkStream(m_pxMsgMove, xStream);

                }
                else {
                    ASURA_ASSERTF(false, "ReadFromChunkStream() - Failed to get move (%u) from MoveRegistry. SKipping forward %u bytes to hopefully save the chunk. Has the move been removed.", m_uMoveHashID, uMsgSize);
                    xStream.Skip(uMsgSize);
                }
            }
        }
        else if (uVersion >= 2) {

            bool bSavedOutMsg;
            xStream >> m_uMoveHashID;
            bSavedOutMsg = false;
            xStream >> bSavedOutMsg;
            if (bSavedOutMsg) {

                unsigned int uMsgSize = 0;
                xStream >> uMsgSize;
                Axon_Move_DescNode *pxMoveDescNode = Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(m_uMoveHashID);
                if (pxMoveDescNode != NULL) {

                    m_pxMsgMove = pxMoveDescNode->CreateMoveMessage();
                    pxMoveDescNode->ReadFromChunkStream(m_pxMsgMove, xStream);

                }
                else {
                    ASURA_ASSERTF(false, "ReadFromChunkStream() - Failed to get move (%u) from MoveRegistry. SKipping forward %u bytes to hopefully save the chunk. Has the move been removed.", m_uMoveHashID, uMsgSize);
                    xStream.Skip(uMsgSize);
                }
            }
            xStream >> m_xCanBeInterrupted;
        }

        if (uVersion < uCURRENT_CHUNK_VERSION) {

            SetRequestUpdateOnFinish(true);
        }

        return;
    }
    ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_PlayMove::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);

}
// match: 0x0185F3B0
void Axon_BehaviourParams_BTA_PlayMove::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Axon_Move_DescNode *pxMoveDescNode;
    PARENT::WriteToChunkStream(xStream);

    xStream << m_uMoveHashID;
    pxMoveDescNode = Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(m_uMoveHashID);
    if (m_pxMsgMove != NULL && pxMoveDescNode != NULL) {
        unsigned int uMsgSize;
        xStream << true;
        uMsgSize = pxMoveDescNode->GetSizeOfChunkData(m_pxMsgMove);
        xStream << uMsgSize;
        pxMoveDescNode->WriteToChunkStream(m_pxMsgMove, xStream);

    }
    else {
        xStream << false;
    }

    xStream << m_xCanBeInterrupted;
}
