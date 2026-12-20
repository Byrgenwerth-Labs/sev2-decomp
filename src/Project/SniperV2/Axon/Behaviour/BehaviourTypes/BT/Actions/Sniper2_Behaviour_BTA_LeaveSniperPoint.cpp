#include "Sniper2_Behaviour_BTA_LeaveSniperPoint.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"

























// match: 0x0148AF60
Sniper2_Behaviour_BTA_LeaveSniperPoint::Sniper2_Behaviour_BTA_LeaveSniperPoint(Axon_Project_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_LEAVESNIPERPOINT, xBrain)
{
}



// match: 0x0148B090
bool Sniper2_Behaviour_BTA_LeaveSniperPoint::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_LEAVESNIPERPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x0148B110
void Sniper2_Behaviour_BTA_LeaveSniperPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_LeaveSniperPoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x0148B240
void Sniper2_Behaviour_BTA_LeaveSniperPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}


// match: 0x0148B2B0
bool Sniper2_Behaviour_BTA_LeaveSniperPoint::Activate()
{
    bool bOk = Axon_Behaviour::Activate();
    if (!bOk) {
        SetInError(true);
    }

    GetProjectBrain().SetCurrentSniperPointGuid(999u);
    SetFinished(true);

    return bOk;
}

// match: 0x0148B3A0
void Sniper2_Behaviour_BTA_LeaveSniperPoint::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", GetParams().GetName());

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
