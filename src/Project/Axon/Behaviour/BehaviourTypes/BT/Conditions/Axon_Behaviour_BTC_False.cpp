#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_False.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"

























// match: 0x01837FE0
Axon_Behaviour_BTC_False::Axon_Behaviour_BTC_False(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_FALSE, xBrain)
{
}

// match: 0x01838110
bool Axon_Behaviour_BTC_False::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_FALSE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01838190
void Axon_Behaviour_BTC_False::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_False::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x018382C0
void Axon_Behaviour_BTC_False::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x01838330
void Axon_Behaviour_BTC_False::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}


// match: 0x01838430
bool Axon_Behaviour_BTC_False::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    return false;
}
