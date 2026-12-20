#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Dbg_OutputToLog.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Dbg_OutputToLog.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"




























// match: 0x018452E0
Axon_Behaviour_BTD_Dbg_OutputToLog::Axon_Behaviour_BTD_Dbg_OutputToLog(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_DBG_OUTPUT_TO_LOG, xBrain)
{
}

// match: 0x01845450
bool Axon_Behaviour_BTD_Dbg_OutputToLog::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_DBG_OUTPUT_TO_LOG) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018454D0
void Axon_Behaviour_BTD_Dbg_OutputToLog::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_Dbg_OutputToLog::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 1) {
        unsigned int uNumEvents;
        xStream >> uNumEvents;
        for (unsigned int u = 0; u < uNumEvents; ++u) {
            xStream >> m_axOutputStrings[u];
        }
    } else if (uVersion == 0) {
        xStream >> m_axOutputStrings[0];
    }
}



// match: 0x01845690
void Axon_Behaviour_BTD_Dbg_OutputToLog::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << 4u;
    for (unsigned int u = 0; u < 4u; ++u) {
        xStream << m_axOutputStrings[u];
    }
}







// match: 0x01845740
void Axon_Behaviour_BTD_Dbg_OutputToLog::HandleParams(const Axon_BehaviourParams *pxParams)
{
    Axon_Behaviour_BT_Base::HandleParams(pxParams);

    ASURA_ASSERT(pxParams->IsBaseOrDerivativeOf( AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_LOG ), "Axon_Behaviour_BTD_Dbg_OutputToLog::HandleParams - bad params type");
    const Axon_BehaviourParams_BTD_Dbg_OutputToLog *pxOTLParams = static_cast<const Axon_BehaviourParams_BTD_Dbg_OutputToLog *>(pxParams);
    for (unsigned int u = 0; u < 4u; ++u) {
        m_axOutputStrings[u] = pxOTLParams->m_axOutputStrings[u];
    }
}

// match: 0x01845870
bool Axon_Behaviour_BTD_Dbg_OutputToLog::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    if (!m_axOutputStrings[0].IsBlank()) { // RULE-EXCEPTION: R17, empty debug-log branch emitted in target
    }

    if (!GetChild()) {
        SetFinished(true);
        return true;
    } else {
        if (!GetChild()->Activate()) {
            SetFinished(true);
            SetInError(true);
            return false;
        } else {
            if (GetChild()->IsFinished()) {
                if (GetChild()->IsInError()) {
                    if (!m_axOutputStrings[3].IsBlank()) { // RULE-EXCEPTION: R17, empty debug-log branch emitted in target
                    }
                    SetInError(true);
                } else {
                    if (!m_axOutputStrings[2].IsBlank()) { // RULE-EXCEPTION: R17, empty debug-log branch emitted in target
                    }
                }
                SetFinished(true);
            }
        }
    }

    return true;
}

// match: 0x018459E0
void Axon_Behaviour_BTD_Dbg_OutputToLog::Deactivate()
{
    if (!m_axOutputStrings[1].IsBlank()) { // RULE-EXCEPTION: R17, empty debug-log branch emitted in target
    }
    Axon_Behaviour::Deactivate();
}

// match: 0x01845A40
void Axon_Behaviour_BTD_Dbg_OutputToLog::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);
    if (IsFinished()) {
        return;
    }
    if (!GetChild()) {
        SetInError(true);
        SetFinished(true);
        return;
    }

    if (GetChild()->IsFinished()) {
        if (GetChild()->IsInError()) {
            if (!m_axOutputStrings[3].IsBlank()) { // RULE-EXCEPTION: R17, empty debug-log branch emitted in target
            }
            SetInError(true);
        } else {
            if (!m_axOutputStrings[2].IsBlank()) { // RULE-EXCEPTION: R17, empty debug-log branch emitted in target
            }
        }
        SetFinished(true);
    }
}

// match: 0x01845B50
void Axon_Behaviour_BTD_Dbg_OutputToLog::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "D: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
