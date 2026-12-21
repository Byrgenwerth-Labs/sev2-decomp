#include "Behaviour/BehaviourTypes/BT/Conditions/Sniper2_Behaviour_BTC_ShouldUseTacticalNode.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Behaviour/Axon_BehaviourParams.h"
 

 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
// match: 0x014A7580
// Sniper2_Behaviour_BTC_ShouldUseTacticalNode::Sniper2_Behaviour_BTC_ShouldUseTacticalNode
Sniper2_Behaviour_BTC_ShouldUseTacticalNode::Sniper2_Behaviour_BTC_ShouldUseTacticalNode(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTC_SHOULD_USE_TACTICAL_NODE, xBrain)
{

}

// match: 0x014A7700
// Sniper2_Behaviour_BTC_ShouldUseTacticalNode::IsBaseOrDerivativeOf
bool Sniper2_Behaviour_BTC_ShouldUseTacticalNode::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTC_SHOULD_USE_TACTICAL_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x014A7780
// stop: CRC relocation CRC only: $LN base +1 (ours $LN7..$LN9, target $LN8..$LN10); bytes and lines exact; missing header-inline COMDATs (2 ucIgnore statics, AStar mempool initializer) not compiled at current headers
void Sniper2_Behaviour_BTC_ShouldUseTacticalNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTC_ShouldUseTacticalNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);




}


// match: 0x014A78B0
void Sniper2_Behaviour_BTC_ShouldUseTacticalNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}


// match: 0x014A7920
bool Sniper2_Behaviour_BTC_ShouldUseTacticalNode::CheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    return true;
}



// match: 0x014A7960
void Sniper2_Behaviour_BTC_ShouldUseTacticalNode::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);











    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s", GetConditionString(), GetParams().GetName());

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
