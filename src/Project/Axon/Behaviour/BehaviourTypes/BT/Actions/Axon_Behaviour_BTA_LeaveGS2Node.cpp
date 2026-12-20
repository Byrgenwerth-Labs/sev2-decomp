#include "Axon_Behaviour_BTA_LeaveGS2Node.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_LeaveGS2Node.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Take_Link.h"
#include "Network/Asura_GUID.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"

























// match: 0x01819BE0
Axon_Behaviour_BTA_LeaveGS2Node::Axon_Behaviour_BTA_LeaveGS2Node(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_LEAVE_GS2_NODE, xBrain)
{
}
// match: 0x01819D10
bool Axon_Behaviour_BTA_LeaveGS2Node::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_LEAVE_GS2_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01819D90
void Axon_Behaviour_BTA_LeaveGS2Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_LeaveGS2Node::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x01819EC0
void Axon_Behaviour_BTA_LeaveGS2Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01819F30
bool Axon_Behaviour_BTA_LeaveGS2Node::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_LEAVE_GS2_NODE)) {
        return false;
    }

    bool bOk = true;
    const Axon_BehaviourParams_BTA_LeaveGS2Node &xLGNParams = static_cast<const Axon_BehaviourParams_BTA_LeaveGS2Node &>(xParams);

    Asura_Message *pxMessage;
    Asura_Any_Type xAnyType;
    Asura_GuidAndUserData xGnT;

    if (xLGNParams.m_xLinkGuid.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) &&
        xAnyType.CopyTo<Asura_GuidAndUserData>(xGnT) &&
        xGnT.m_uGuid != ASURA_GUID_UNREGISTERED) {
        pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_GS2_TAKE_LINK, sizeof(Axon_Msg_GS2_Take_Link), 0, NULL);
        if (pxMessage != NULL) {
            Axon_Msg_GS2_Take_Link *pxTLData = static_cast<Axon_Msg_GS2_Take_Link *>(pxMessage->GetData());
            pxTLData->SetLinkGuid(xGnT.m_uGuid);
            GetBrain().DoHandleMessage(pxMessage);
            Asura_Network::DestroyMessage(pxMessage);
        } else {
            bOk = false;
        }
    }

    pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_GS2_LEAVE_NODE, 0, 0, NULL);
    if (pxMessage != NULL) {
        GetBrain().DoHandleMessage(pxMessage);
        Asura_Network::DestroyMessage(pxMessage);
    } else {
        bOk = false;
    }

    return bOk;
}

















// match: 0x0181A1C0
void Axon_Behaviour_BTA_LeaveGS2Node::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
