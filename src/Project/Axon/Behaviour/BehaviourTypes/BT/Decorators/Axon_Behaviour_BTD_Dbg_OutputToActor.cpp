#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Dbg_OutputToActor.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Dbg_OutputToActor.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"

























// match: 0x018447F0
Axon_Behaviour_BTD_Dbg_OutputToActor::Axon_Behaviour_BTD_Dbg_OutputToActor(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_DBG_OUTPUT_TO_ACTOR, xBrain)
{
}
// match: 0x01844920
bool Axon_Behaviour_BTD_Dbg_OutputToActor::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_DBG_OUTPUT_TO_ACTOR) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018449A0
void Axon_Behaviour_BTD_Dbg_OutputToActor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_Dbg_OutputToActor::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x01844AD0
void Axon_Behaviour_BTD_Dbg_OutputToActor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01844B40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Behaviour_BTD_Dbg_OutputToActor::Activate() {
    if (!Axon_Behaviour::Activate())
    {
        return false;
    }


    const PARAMS_TYPE *pxOTAParams = NULL;

    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_ACTOR))
    {
        pxOTAParams = static_cast<const PARAMS_TYPE *>(&xParams);

        if (!pxOTAParams->m_axOutputStrings[PARAMS_TYPE::EVENT_ONENTRY].IsBlank())
        {
            GetBrain().AddHeadDebugText(pxOTAParams->m_axOutputStrings[PARAMS_TYPE::EVENT_ONENTRY].GetString(),
                                        pxOTAParams->m_afDurations[PARAMS_TYPE::EVENT_ONENTRY],
                                        pxOTAParams->m_afRanges[PARAMS_TYPE::EVENT_ONENTRY],
                                        0xFFFFFFFFu, 0u);
        }
    }


    if (!GetChild())
    {
        SetFinished(true);
        return true;
    }
    else if (!GetChild()->Activate())
    {
        SetFinished(true);
        SetInError(true);
        return false;
    }
    else if (GetChild()->IsFinished())
    {
        if (GetChild()->IsInError())
        {

            if (pxOTAParams != NULL && !pxOTAParams->m_axOutputStrings[PARAMS_TYPE::EVENT_ONFAILURE].IsBlank())
            {
                GetBrain().AddHeadDebugText(pxOTAParams->m_axOutputStrings[PARAMS_TYPE::EVENT_ONFAILURE].GetString(),
                                            pxOTAParams->m_afDurations[PARAMS_TYPE::EVENT_ONFAILURE],
                                            pxOTAParams->m_afRanges[PARAMS_TYPE::EVENT_ONFAILURE],
                                            0xFFFFFFFFu, 0u);
            }

            SetInError(true);

        }
        else
        {
            if (pxOTAParams != NULL && !pxOTAParams->m_axOutputStrings[PARAMS_TYPE::EVENT_ONSUCCESS].IsBlank())
            {
                GetBrain().AddHeadDebugText(pxOTAParams->m_axOutputStrings[PARAMS_TYPE::EVENT_ONSUCCESS].GetString(),
                                            pxOTAParams->m_afDurations[PARAMS_TYPE::EVENT_ONSUCCESS],
                                            pxOTAParams->m_afRanges[PARAMS_TYPE::EVENT_ONSUCCESS],
                                            0xFFFFFFFFu, 0u);
            }
        }


        SetFinished(true);
    }

    return true;
}
// match: 0x01844E70
void Axon_Behaviour_BTD_Dbg_OutputToActor::Deactivate()
{

    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_ACTOR))
    {

        const PARAMS_TYPE &xOTAParams = static_cast<const PARAMS_TYPE &>(xParams);

        if (!xOTAParams.m_axOutputStrings[PARAMS_TYPE::EVENT_ONEXIT].IsBlank())
        {
            GetBrain().AddHeadDebugText(xOTAParams.m_axOutputStrings[PARAMS_TYPE::EVENT_ONEXIT].GetString(),
                                        xOTAParams.m_afDurations[PARAMS_TYPE::EVENT_ONEXIT],
                                        xOTAParams.m_afRanges[PARAMS_TYPE::EVENT_ONEXIT],
                                        0xFFFFFFFFu, 0u);
        }
    }


    Axon_Behaviour::Deactivate();
}
// match: 0x01844F90
void Axon_Behaviour_BTD_Dbg_OutputToActor::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (IsFinished())
    {
        return;
    }

    if (!GetChild())
    {
        SetInError(true);
        SetFinished(true);
        return;
    }


    const PARAMS_TYPE *pxOTAParams = NULL;

    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_ACTOR))
    {
        pxOTAParams = static_cast<const PARAMS_TYPE *>(&xParams);
    }


    if (GetChild()->IsFinished())
    {
        if (GetChild()->IsInError())
        {

            if (pxOTAParams != NULL && !pxOTAParams->m_axOutputStrings[PARAMS_TYPE::EVENT_ONFAILURE].IsBlank())
            {
                GetBrain().AddHeadDebugText(pxOTAParams->m_axOutputStrings[PARAMS_TYPE::EVENT_ONFAILURE].GetString(),
                                            pxOTAParams->m_afDurations[PARAMS_TYPE::EVENT_ONFAILURE],
                                            pxOTAParams->m_afRanges[PARAMS_TYPE::EVENT_ONFAILURE],
                                            0xFFFFFFFFu, 0u);
            }

            SetInError(true);

        }
        else
        {
            if (pxOTAParams != NULL && !pxOTAParams->m_axOutputStrings[PARAMS_TYPE::EVENT_ONSUCCESS].IsBlank())
            {
                GetBrain().AddHeadDebugText(pxOTAParams->m_axOutputStrings[PARAMS_TYPE::EVENT_ONSUCCESS].GetString(),
                                            pxOTAParams->m_afDurations[PARAMS_TYPE::EVENT_ONSUCCESS],
                                            pxOTAParams->m_afRanges[PARAMS_TYPE::EVENT_ONSUCCESS],
                                            0xFFFFFFFFu, 0u);
            }
        }


        SetFinished(true);
    }
}

// match: 0x018451F0
void Axon_Behaviour_BTD_Dbg_OutputToActor::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f,
                             GetDebugTextColour(),
                             0x1002,
                             "D: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
