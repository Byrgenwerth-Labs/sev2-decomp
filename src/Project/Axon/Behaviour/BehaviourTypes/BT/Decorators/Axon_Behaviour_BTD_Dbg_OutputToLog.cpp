#include "Axon_Behaviour_BTD_Dbg_OutputToLog.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Dbg_OutputToLog.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"




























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

        xStream >> m_axOutputStrings[PARAMS_TYPE::EVENT_ONENTRY];
    }
}

// match: 0x01845690
void Axon_Behaviour_BTD_Dbg_OutputToLog::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << static_cast<unsigned int>(PARAMS_TYPE::EVENT_NUMEVENTS);
    for (unsigned int u = 0; u < PARAMS_TYPE::EVENT_NUMEVENTS; ++u) {

        xStream << m_axOutputStrings[u];
    }
}

// match: 0x01845740
void Axon_Behaviour_BTD_Dbg_OutputToLog::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);

    ASURA_ASSERT(pxParams->IsBaseOrDerivativeOf( AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_LOG ), "Axon_Behaviour_BTD_Dbg_OutputToLog::HandleParams - bad params type");

    const PARAMS_TYPE *pxOTLParams = static_cast<const PARAMS_TYPE *>(pxParams);
    for (unsigned int u = 0; u < PARAMS_TYPE::EVENT_NUMEVENTS; ++u) {
        m_axOutputStrings[u] = pxOTLParams->m_axOutputStrings[u];
    }
}
// match: 0x01845870
bool Axon_Behaviour_BTD_Dbg_OutputToLog::Activate()
{
    if (!PARENT::Activate()) {

        return false;
    }


    m_axOutputStrings[PARAMS_TYPE::EVENT_ONENTRY].IsBlank();



    if (!GetChild()) {

        SetFinished(true);
        return true;
    } else if (!GetChild()->Activate()) {

        SetFinished(true);
        SetInError(true);
        return false;
    } else if (GetChild()->IsFinished()) {

        if (GetChild()->IsInError()) {

            m_axOutputStrings[PARAMS_TYPE::EVENT_ONFAILURE].IsBlank();


            SetInError(true);
        } else {

            m_axOutputStrings[PARAMS_TYPE::EVENT_ONSUCCESS].IsBlank();
        }




        SetFinished(true);
    }


    return true;
}



// match: 0x018459E0
void Axon_Behaviour_BTD_Dbg_OutputToLog::Deactivate()
{
    m_axOutputStrings[PARAMS_TYPE::EVENT_ONEXIT].IsBlank();



    PARENT::Deactivate();
}

// match: 0x01845A40
void Axon_Behaviour_BTD_Dbg_OutputToLog::Update(const float fTimeslice)
{
    PARENT::Update(fTimeslice);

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

            m_axOutputStrings[PARAMS_TYPE::EVENT_ONFAILURE].IsBlank();


            SetInError(true);
        } else {

            m_axOutputStrings[PARAMS_TYPE::EVENT_ONSUCCESS].IsBlank();
        }




        SetFinished(true);
    }

}
// match: 0x01845B50
void Axon_Behaviour_BTD_Dbg_OutputToLog::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "D: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
