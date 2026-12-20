#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Dbg_OutputToLog.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Dbg_OutputToLog.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "Camera/Asura_Frustum_Planes.h"



























// match: 0x01816030
Axon_Behaviour_BTA_Dbg_OutputToLog::Axon_Behaviour_BTA_Dbg_OutputToLog(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_LOG, xBrain)
{
}

// match: 0x018161C0
bool Axon_Behaviour_BTA_Dbg_OutputToLog::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_LOG) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01816240
void Axon_Behaviour_BTA_Dbg_OutputToLog::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_Dbg_OutputToLog::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 0) {
        xStream >> m_xString;
    }
}


// match: 0x01816390
void Axon_Behaviour_BTA_Dbg_OutputToLog::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xString;
}


// match: 0x01816410
void Axon_Behaviour_BTA_Dbg_OutputToLog::HandleParams(const Axon_BehaviourParams *pxParams)
{
    Axon_Behaviour_BT_Base::HandleParams(pxParams);

    ASURA_ASSERT(pxParams->IsBaseOrDerivativeOf( AXON_BP_TYPE_BTA_DBG_OUTPUT_TO_LOG ), "Axon_Behaviour_BTA_Dbg_OutputToLog::HandleParams - bad params type");
    const Axon_BehaviourParams_BTA_Dbg_OutputToLog *pxOTLParams = static_cast<const Axon_BehaviourParams_BTA_Dbg_OutputToLog *>(pxParams);
    m_xString = pxOTLParams->m_xString;
}

// match: 0x01816500
bool Axon_Behaviour_BTA_Dbg_OutputToLog::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    SetFinished(true);
    return true;
}

// match: 0x01816570
void Axon_Behaviour_BTA_Dbg_OutputToLog::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
