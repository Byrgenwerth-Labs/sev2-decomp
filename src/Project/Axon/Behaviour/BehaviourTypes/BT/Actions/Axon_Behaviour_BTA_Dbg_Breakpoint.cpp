#include "Axon_Behaviour_BTA_Dbg_Breakpoint.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Core/Axon_Messages.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Font_System.h"




























// match: 0x01815180
Axon_Behaviour_BTA_Dbg_Breakpoint::Axon_Behaviour_BTA_Dbg_Breakpoint(Axon_Brain &xBrain) : PARENT(AXON_BEHAVIOUR_TYPE_BTA_DBG_BREAKPOINT, xBrain)
{
}
// match: 0x018152F0
bool Axon_Behaviour_BTA_Dbg_Breakpoint::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_DBG_BREAKPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01815370
void Axon_Behaviour_BTA_Dbg_Breakpoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_Dbg_Breakpoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x018154A0
void Axon_Behaviour_BTA_Dbg_Breakpoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01815510
bool Axon_Behaviour_BTA_Dbg_Breakpoint::Activate()
{
    if (!Axon_Behaviour::Activate())
    {
        return false;
    }


    if (GetBrain().GetBreakpointsDisabled())
    {
        SetFinished(true);
    }
    else
    {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_SET_PAUSED, sizeof(Axon_Msg_Set_Paused), 0, NULL);
        if (pxMessage != NULL)
        {
            Axon_Msg_Set_Paused *pxSPMessage = static_cast<Axon_Msg_Set_Paused *>(pxMessage->GetData());
            pxSPMessage->m_bPause = true;
            GetBrain().DoHandleMessage(pxMessage);
            Asura_Network::DestroyMessage(pxMessage);
        }

        GetBrain().AddHeadDebugText("Hit breakpoint", 0.5f, 999.0f, 0xFFFFFFFFu, 0u);
    }








    return true;
}

// match: 0x018156A0
void Axon_Behaviour_BTA_Dbg_Breakpoint::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x01815790
void Axon_Behaviour_BTA_Dbg_Breakpoint::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);


    SetFinished(true);
}
