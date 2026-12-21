#include "Axon_Behaviour_BTA_UseGS2.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_UseGS2.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Actor.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Use_Node.h"
#include "Network/Asura_GUID.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"





































// match: 0x01824C60
// Axon_Behaviour_BTA_UseGS2::Axon_Behaviour_BTA_UseGS2
Axon_Behaviour_BTA_UseGS2::Axon_Behaviour_BTA_UseGS2(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_USE_GS2, xBrain), m_uGS2NodeGuid(ASURA_GUID_UNREGISTERED), m_bCreateInline(false), m_bTeleportToNode(false)
{
}
// match: 0x01824DB0
bool Axon_Behaviour_BTA_UseGS2::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_USE_GS2) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01824E30
// stop: relocation CRC 0x7A983B71 vs 0x885B10D2 (0 of 189 lines differ, data CRC exact; $LN base +5: RTC descriptor labels $LN13..$LN24 vs $LN18..$LN29; else-if, else, while, goto, braced/nested blocks tested, none adds the 5 pre-RTC labels without changing bytes or PDB lines)
void Axon_Behaviour_BTA_UseGS2::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_UseGS2::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 5) return;


    if (uVersion == 4) {

        xStream >> m_uGS2NodeGuid;
        xStream >> m_bCreateInline; return;
    }
    if (uVersion == 3) return;


    if (uVersion == 2) {
        bool b; unsigned int u; float f; int i;

        xStream >> b;

        xStream >> u;
        xStream >> u;
        xStream >> u;

        xStream >> f;
        xStream >> b;
        xStream >> u;
        xStream >> b;

        xStream >> i; return;
    }
    if (uVersion == 1) {
        bool b; unsigned int u; float f; int i;

        xStream >> b;

        xStream >> u;
        xStream >> u;

        xStream >> f;
        xStream >> b;
        xStream >> u;
        xStream >> b;

        xStream >> i; return;
    }
    if (uVersion == 0) {
        unsigned int u;

        xStream >> u;
    }
}
// match: 0x01825180
void Axon_Behaviour_BTA_UseGS2::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}

// match: 0x018251F0
void Axon_Behaviour_BTA_UseGS2::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    unsigned int uGS2NodeGuid = ASURA_GUID_UNREGISTERED;
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_USE_GS2)) {


        const Axon_BehaviourParams_BTA_UseGS2 &xUGS2Params = static_cast<const Axon_BehaviourParams_BTA_UseGS2 &>(xParams);

        Asura_Any_Type xAnyType;
        Asura_GuidAndUserData xGnT;
        if (xUGS2Params.m_xGS2Node.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_GuidAndUserData>(xGnT)) {

            uGS2NodeGuid = xGnT.m_uGuid;
        }
    }













    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s: %u", GetParams().GetName(), uGS2NodeGuid);
    xTextPos.y = Asura_Font_System::GetFontHeight() * 0.5f + xTextPos.y;

}





































// match: 0x018253F0
// Axon_Behaviour_BTA_UseGS2::Activate
bool Axon_Behaviour_BTA_UseGS2::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    if (!InitFromParams()) {

        return false;
    }


    if (GetBrain().IsOnThisGS2Object(m_uGS2NodeGuid)) {





        return false;
    }

    bool bOk = false;
    if (m_bCreateInline) {






        bOk = true;

    } else {
        Asura_Message *pxMessage;
        pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_GS2_USE_NODE, sizeof(Axon_Msg_GS2_Use_Node), 0, NULL);
        if (pxMessage != NULL) {
            Axon_Msg_GS2_Use_Node *pxData;
            pxData = static_cast<Axon_Msg_GS2_Use_Node *>(pxMessage->GetData());
            pxData->SetNodeGuid(m_uGS2NodeGuid);
            pxData->SetTeleportToNode(m_bTeleportToNode);
            pxData->SetMustCreateNewGS2Behaviour(true);
            GetBrain().DoHandleMessage(pxMessage);
            Asura_Network::DestroyMessage(pxMessage);

            bOk = true;
        }
    }

    return bOk;
}
// match: 0x01825570
void Axon_Behaviour_BTA_UseGS2::Deactivate()
{
    Axon_Behaviour *pxGS2Child = Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_GS2_ACTOR, false);
    if (pxGS2Child != NULL) {

        UnlinkChild(pxGS2Child);
        GetBrain().DestroyBehaviour(pxGS2Child);
    }

    Axon_Behaviour::Deactivate();
}
// match: 0x01825640
void Axon_Behaviour_BTA_UseGS2::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    if (m_bCreateInline) {

        Axon_Behaviour_GS2Actor *pxGS2Behaviour;
        pxGS2Behaviour = static_cast<Axon_Behaviour_GS2Actor *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_GS2_ACTOR, false));
        if (pxGS2Behaviour == NULL) {

            pxGS2Behaviour = static_cast<Axon_Behaviour_GS2Actor *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_GS2_ACTOR, NULL, true));
            if (pxGS2Behaviour != NULL) {
                Asura_Message *pxMessage;
                pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_GS2_USE_NODE, sizeof(Axon_Msg_GS2_Use_Node), 0, NULL);
                if (pxMessage != NULL) {
                    Axon_Msg_GS2_Use_Node *pxData;
                    pxData = static_cast<Axon_Msg_GS2_Use_Node *>(pxMessage->GetData());
                    pxData->SetNodeGuid(m_uGS2NodeGuid);
                    pxData->SetTeleportToNode(m_bTeleportToNode);
                    pxGS2Behaviour->DoHandleMessage(pxMessage);
                    Asura_Network::DestroyMessage(pxMessage);
                }
            }
        }

        if (pxGS2Behaviour != NULL) {

            SetFinished(pxGS2Behaviour->IsFinished());
            SetInError(pxGS2Behaviour->IsInError());

        } else {

            SetFinished(true);
            SetInError(true);
        }

        return;
    }


    SetFinished(true);

}
// match: 0x018257C0
bool Axon_Behaviour_BTA_UseGS2::InitFromParams()
{
    const Axon_BehaviourParams &xParams = GetParams();

    if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_USE_GS2)) {


        const Axon_BehaviourParams_BTA_UseGS2 &xUGS2Params = static_cast<const Axon_BehaviourParams_BTA_UseGS2 &>(xParams);

        Asura_Any_Type xAnyType;
        Asura_GuidAndUserData xGnT;
        if (xUGS2Params.m_xGS2Node.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_GuidAndUserData>(xGnT)) {

            m_uGS2NodeGuid = xGnT.m_uGuid;
        }
        else {



            return false;
        }

        m_bCreateInline = xUGS2Params.m_bCreateInline;
        m_bTeleportToNode = xUGS2Params.m_bTeleportToNode;

        return true;
    }
    else {

        return false;
    }
}
