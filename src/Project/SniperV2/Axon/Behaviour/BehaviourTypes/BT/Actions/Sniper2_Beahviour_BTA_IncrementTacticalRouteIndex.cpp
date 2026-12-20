#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Beahviour_BTA_IncrementTacticalRouteIndex.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"



















// match: 0x0147F7A0
Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex::Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex(Axon_Project_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_INCREMNT_TACTICAL_ROUTE_INDEX, xBrain)
    , m_xProjectBrain(xBrain)
{

}


// match: 0x0147FA60
bool Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_INCREMNT_TACTICAL_ROUTE_INDEX) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}


// match: 0x0147FAE0
void Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_MoveTo::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x0147FC10
void Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}


// match: 0x0147FC80
bool Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    if (!bOk) {
        SetInError(true);
    }

    ++m_xProjectBrain.GetTacticalNavData().m_uCurrentRouteSegmentIndex;

    if (m_xProjectBrain.GetTacticalNavData().m_uCurrentRouteSegmentIndex >= m_xProjectBrain.GetTacticalNavData().m_uRouteLength) {
        SetInError(true);
    }

    SetFinished(true);

    return bOk;
}





// match: 0x0147FDA0
void Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2, "A: Increment Tactical Route Index");
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
