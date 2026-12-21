#include "Axon_Behaviour_BTA_PlayMove.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_PlayMove.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/Axon_System.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"



























// match: 0x0181EC40
// Axon_Behaviour_BTA_PlayMove::Axon_Behaviour_BTA_PlayMove
Axon_Behaviour_BTA_PlayMove::Axon_Behaviour_BTA_PlayMove(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE, xBrain), m_uMoveHashID(0u), m_pxMoveMsg(NULL), m_bDeleteMoveMsg(false)
{
    SetRequestUpdateOnFinish(true);
}
// match: 0x0181ED50
Axon_Behaviour_BTA_PlayMove::~Axon_Behaviour_BTA_PlayMove()
{
    if (m_bDeleteMoveMsg) {

        delete m_pxMoveMsg;
    }
}
// match: 0x0181EDE0
bool Axon_Behaviour_BTA_PlayMove::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0181EE60
void Axon_Behaviour_BTA_PlayMove::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_PlayMove::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }
    else {

        if (uVersion == 1) {
            bool bReadMoveMsg;
            xStream >> m_uMoveHashID;
            bReadMoveMsg = false;
            xStream >> bReadMoveMsg;
            if (bReadMoveMsg) {

                Axon_Move_DescNode *pxMoveDescNode = Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(m_uMoveHashID);
                ASURA_ASSERTF(pxMoveDescNode, "ReadFromChunkStream() - Failed to get move (%u) from MoveRegistry. This can cause chunk errors.", m_uMoveHashID);
                if (pxMoveDescNode != NULL) {

                    m_bDeleteMoveMsg = true;
                    m_pxMoveMsg = pxMoveDescNode->CreateMoveMessage();
                    pxMoveDescNode->ReadFromChunkStream(m_pxMoveMsg, xStream);
                }
            }
        }
        else if (uVersion == 2 || uVersion == 3) {
            bool bReadMoveMsg;
            xStream >> m_uMoveHashID;
            bReadMoveMsg = false;
            xStream >> bReadMoveMsg;
            if (bReadMoveMsg) {

                unsigned int uMsgSize = 0;
                xStream >> uMsgSize;
                Axon_Move_DescNode *pxMoveDescNode = Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(m_uMoveHashID);
                if (pxMoveDescNode != NULL) {

                    m_bDeleteMoveMsg = true;
                    m_pxMoveMsg = pxMoveDescNode->CreateMoveMessage();
                    pxMoveDescNode->ReadFromChunkStream(m_pxMoveMsg, xStream);
                }
                else {

                    ASURA_ASSERTF(false, "ReadFromChunkStream() - Failed to get move (%u) from MoveRegistry. SKipping forward %u bytes to hopefully save the chunk. Has the move been removed.", m_uMoveHashID, uMsgSize);
                    xStream.Skip(uMsgSize);
                }
            }
        }

        if (uVersion < 3) {

            SetRequestUpdateOnFinish(true);
        }
    }
}
// match: 0x0181F2C0
void Axon_Behaviour_BTA_PlayMove::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
    Axon_Move_DescNode *pxMoveDescNode;

    xStream << m_uMoveHashID;
    pxMoveDescNode = Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(m_uMoveHashID);
    if (m_pxMoveMsg != NULL && pxMoveDescNode != NULL) {
        unsigned int uMsgSize;
        xStream << true;
        uMsgSize = pxMoveDescNode->GetSizeOfChunkData(m_pxMoveMsg);
        xStream << uMsgSize;
        pxMoveDescNode->WriteToChunkStream(m_pxMoveMsg, xStream);

        return;
    }
    xStream << false;

}
// match: 0x0181F3E0
void Axon_Behaviour_BTA_PlayMove::HandleParams(const Axon_BehaviourParams *pxParams)
{
    Axon_Behaviour_BT_Base::HandleParams(pxParams);

    if (pxParams->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE)) {

        const Axon_BehaviourParams_BTA_PlayMove *pxPAParams = static_cast<const Axon_BehaviourParams_BTA_PlayMove *>(pxParams);
        m_uMoveHashID = pxPAParams->m_uMoveHashID;
        m_pxMoveMsg = pxPAParams->m_pxMsgMove;
    }
}
// match: 0x0181F490
bool Axon_Behaviour_BTA_PlayMove::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    bool bCanBeInterrupted;
    if (!GetCanBeInterrupted(bCanBeInterrupted)) {

        return false;
    }

    if (!StartMove()) {

        SetFinished(true);
        return false;
    }

    return true;
}
// match: 0x0181F580
bool Axon_Behaviour_BTA_PlayMove::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_MOVE_ABORT:




        SetFinished(true);
        SetInError(true);
    }




    return Axon_Behaviour::HandleMessage(pxMessage);
}

// match: 0x0181F620
void Axon_Behaviour_BTA_PlayMove::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s: 0x%x", GetParams().GetName(), m_uMoveHashID);
    xTextPos.y = Asura_Font_System::GetFontHeight() * 0.5f + xTextPos.y;
}

// match: 0x0181F720
bool Axon_Behaviour_BTA_PlayMove::StartMove()
{
    Axon_Move_Registry *const pxMoveRegistry = Axon_System::GetMoveRegistry();

    ASURA_ASSERT(pxMoveRegistry, "Axon System MoveRegistary is NULL and we're trying to start a move");

    if (pxMoveRegistry != NULL) {

        Axon_Move_DescNode *pxMoveDescNode = pxMoveRegistry->GetMoveDescNodeByHash(m_uMoveHashID);

        if (m_pxMoveMsg != NULL && pxMoveDescNode != NULL) {

            unsigned int uMsgSize = pxMoveDescNode->GetSizeOfMoveMessage();
            if (!UpdateMessageData()) {

                SetFinished(true);
                SetInError(true);
                return false;
            }

            m_pxMoveMsg->SetIgnoredByOwner(false);


            Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, uMsgSize, 0, m_pxMoveMsg);
            if (pxMessage != NULL) {

                const unsigned int uOwnerGuid = GetBrain().GetOwnerGuid();
                pxMessage->SetToGuid(uOwnerGuid);
                pxMessage->SetFromGuid(uOwnerGuid);
                Asura_Network::Send(pxMessage, true, true);
                return true;
            }
        }
    }

    return false;
}
// match: 0x0181F900
bool Axon_Behaviour_BTA_PlayMove::CanTerminate() const
{
    bool bCanBeInterrupted = true;
    GetCanBeInterrupted(bCanBeInterrupted);
    return bCanBeInterrupted;
}

// match: 0x0181F9B0
bool Axon_Behaviour_BTA_PlayMove::GetCanBeInterrupted(bool &bCanBeInterrupted) const
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE)) {

        const Axon_BehaviourParams_BTA_PlayMove &xPMParams = static_cast<const Axon_BehaviourParams_BTA_PlayMove &>(xParams);
        bCanBeInterrupted = xPMParams.m_xCanBeInterrupted;
        return true;
    }








    return false;
}

// match: 0x0181FA60
void Axon_Behaviour_BTA_PlayMove::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    bool bCanBeInterrupted;
    if (!GetCanBeInterrupted(bCanBeInterrupted)) {

        SetInError(true);
        SetFinished(true);
        return;
    }

    Asura_ClientEntity_PhysicalObject *pxClientOwner = Asura_ClientEntity_PhysicalObject::FindEntity(GetBrain().GetOwnerGuid());
    if (pxClientOwner == NULL) {

        SetInError(true);
        SetFinished(true);
        return;
    }


    if (!pxClientOwner->GetMovementSystem() || !pxClientOwner->GetMovementSystem()->GetCurrentMove()) {

        SetFinished(true);
    }

}
