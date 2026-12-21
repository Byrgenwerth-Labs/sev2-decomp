#include "Axon_Behaviour_BTA_ExitGamescene.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_ExitGamescene.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_ExitGamescene.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"

























// match: 0x01816660
Axon_Behaviour_BTA_ExitGamescene::Axon_Behaviour_BTA_ExitGamescene(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_EXIT_GAMESCENE, xBrain)
{
}
// match: 0x01816790
bool Axon_Behaviour_BTA_ExitGamescene::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_EXIT_GAMESCENE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01816810
void Axon_Behaviour_BTA_ExitGamescene::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_ExitGamescene::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x01816940
void Axon_Behaviour_BTA_ExitGamescene::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x018169B0
bool Axon_Behaviour_BTA_ExitGamescene::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_EXIT_GAMESCENE)) {


        const Axon_BehaviourParams_BTA_ExitGamescene &xEGParams = static_cast<const Axon_BehaviourParams_BTA_ExitGamescene &>(xParams);
        Asura_Message *pxMessage;

        pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_GS2_EXIT_GAMESCENE, sizeof(Axon_Msg_GS2_ExitGamescene), 0, NULL);
        if (pxMessage != NULL) {

            Axon_Msg_GS2_ExitGamescene *pxEGData = static_cast<Axon_Msg_GS2_ExitGamescene *>(pxMessage->GetData());
            pxEGData->SetShouldPreserveMomentum(xEGParams.m_bPreserveMomentum);
            GetBrain().DoHandleMessage(pxMessage);
            Asura_Network::DestroyMessage(pxMessage);
            return true;
        }
    }

    return false;
}

// match: 0x01816B20
void Axon_Behaviour_BTA_ExitGamescene::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
