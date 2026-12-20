#include "Axon_Behaviour_BTC_True.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"


























// match: 0x01841150
Axon_Behaviour_BTC_True::Axon_Behaviour_BTC_True(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_TRUE, xBrain)
{
}
// match: 0x01841280
bool Axon_Behaviour_BTC_True::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_TRUE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01841300
void Axon_Behaviour_BTC_True::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_True::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x01841430
void Axon_Behaviour_BTC_True::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}


// match: 0x018414A0
void Axon_Behaviour_BTC_True::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}




// match: 0x018415A0
bool Axon_Behaviour_BTC_True::CheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    return true;
}
