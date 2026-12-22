#include "Entity/Locations/OrientedNode/LiftNode/Asura_ServerNode_LiftNode.h"
#include "Entity/StaticMessages/Lift/Asura_Message_Lift_Node_SetFlags.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"


























// data: 0x01BA2DB4
Asura_Hashed_List<Asura_ServerNode_LiftNode> Asura_ServerNode_LiftNode::s_xNodeList(7);

// match: 0x00DE9640
Asura_ServerNode_LiftNode::Asura_ServerNode_LiftNode(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerNode_OrientedNode(usClassification, uGuid)
    , m_uLiftNodeFlags(0u)
{
    s_xNodeList.AddToList(this, true);
}
// match: 0x00DE9740
Asura_ServerNode_LiftNode::~Asura_ServerNode_LiftNode()
{
    s_xNodeList.RemoveFromList(this);
}
// match: 0x00DE97B0
Asura_Entity *Asura_ServerNode_LiftNode::Create(unsigned int uGuid)
{
    return new Asura_ServerNode_LiftNode(63, uGuid);
}
// match: 0x00DE9860
// stop: byte-exact (272/272 bytes); relocation CRC differs (ours 0x84D4B433 vs 0xACABCDAF)
bool Asura_ServerNode_LiftNode::HandleMessage(const Asura_Message *pxMessage) {
    if (pxMessage == NULL) {
        return false;
    }
    switch (pxMessage->GetMsgID()) {
    case 72:
        {
            ASURA_ASSERT(pxMessage->GetData(), "message has no data");
            if (pxMessage->GetData()) {
                const Asura_Message_Lift_Node_SetFlags *pxLiftMessage = static_cast<const Asura_Message_Lift_Node_SetFlags *>(pxMessage->GetData());
                if (pxLiftMessage->GetStopHereOff()) {
                    SetStopHere(false);
                } else if (pxLiftMessage->GetStopHereOn()) {
                    SetStopHere(true);
                }
            }
            return true;
        }
    }
    return Asura_ServerEntity_Node::HandleMessage(pxMessage);
}






// match: 0x00DE9AB0
void Asura_ServerNode_LiftNode::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerNode_LiftNode *pxLiftNode = new Asura_ServerNode_LiftNode(63, uGuid);

    if (pxLiftNode != NULL) {

        pxLiftNode->ReadFromChunkStream(xStream);
    }
}
// match: 0x00DE9B80
void Asura_ServerNode_LiftNode::SendOnArrivalMessages(const bool bStoppingHere)
{
    SendMessagesForEvent(11);
    if (bStoppingHere) {

        SendMessagesForEvent(353);
    }
}
// match: 0x00DE9BF0
void Asura_ServerNode_LiftNode::SendOnDepartureMessages()
{
    SendMessagesForEvent(115);
}
// match: 0x00DE9C50
void Asura_ServerNode_LiftNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion <= CURRENT_CHUNK_VERSION) {
        Asura_ServerNode_OrientedNode::ReadFromChunkStream(xStream);
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uLiftNodeFlags);
        xStream >> xFlagsBitfield;
    } else {







        ASURA_ASSERTF(false, "Asura_ServerNode_LiftNode::ReadFromChunkStream - unhandled chunk version (%d)", iVersion);
    }
}
// match: 0x00DE9DC0
void Asura_ServerNode_LiftNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);
    Asura_ServerNode_OrientedNode::WriteToChunkStream(xStream);
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uLiftNodeFlags);
    xFlagsBitfield.Add(m_bStopHere, 1u);
    xFlagsBitfield.Add(m_bBlockWhenOccupied, 1u);
    xFlagsBitfield.Add(m_bBlockWhenUnoccupied, 1u);
    xStream << xFlagsBitfield;
}









// match: 0x00DE9EE0
bool Asura_ServerNode_LiftNode::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == 63) {
        return true;
    }
    return Asura_ServerNode_OrientedNode::IsBaseOrDerivativeOf(usClassification);
}
