#include "Axon_Behaviour_BTA_Idle.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"



























// match: 0x01819760
Axon_Behaviour_BTA_Idle::Axon_Behaviour_BTA_Idle(Axon_Brain &xBrain) : PARENT(AXON_BEHAVIOUR_TYPE_BTA_IDLE, xBrain)
{
}
// match: 0x01819890
bool Axon_Behaviour_BTA_Idle::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_IDLE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01819910
void Axon_Behaviour_BTA_Idle::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_Idle::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1) { // RULE-EXCEPTION: R17, original has an explicit empty branch for version 1
    } else if (uVersion == 0) {
        float fDummy;
        xStream >> fDummy;
        xStream >> fDummy;
    }
}




// match: 0x01819A80
void Axon_Behaviour_BTA_Idle::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}


// match: 0x01819AF0
void Axon_Behaviour_BTA_Idle::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s", GetParams().GetName());

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
