#include "Axon_Behaviour_BTD_Stopwatch.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Stopwatch.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "Core/Axon_Brain.h"

































// match: 0x0184A840
// Axon_Behaviour_BTD_Stopwatch::Axon_Behaviour_BTD_Stopwatch
Axon_Behaviour_BTD_Stopwatch::Axon_Behaviour_BTD_Stopwatch(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_STOPWATCH, xBrain)
    , m_fTime(0.0f)
{
}
// match: 0x0184A990
bool Axon_Behaviour_BTD_Stopwatch::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_STOPWATCH) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0184AA10
bool Axon_Behaviour_BTD_Stopwatch::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_STOPWATCH)) {

        return false;
    }


    const Axon_BehaviourParams_BTD_Stopwatch &xSParams = static_cast<const Axon_BehaviourParams_BTD_Stopwatch &>(xParams);
    m_xDestBBVar = xSParams.m_xBlackboardVarRef;
    if (!m_xDestBBVar.IsSet()) {





        return false;
    }

    if (xSParams.m_bResetTimeOnEntry) {

        if (!DoSetBlackboardVar(m_xDestBBVar, 0.0f)) {





            return false;
        }
    }
    else {

        Asura_Any_Type xTime;
        float fTime;
        if (!DoGetBlackboardVar(m_xDestBBVar, xTime) || !xTime.CopyTo<float>(fTime)) {





            return false;
        }
    }

    if (!GetChild()) {

        SetFinished(true);
        return true;
    }
    else if (GetChild()->Activate()) {

        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());
        return true;
    }
    else {

        SetFinished(true);
        SetInError(true);
        return false;
    }
}
// match: 0x0184AD20
void Axon_Behaviour_BTD_Stopwatch::Deactivate()
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_STOPWATCH)) {


        const Axon_BehaviourParams_BTD_Stopwatch &xSParams = static_cast<const Axon_BehaviourParams_BTD_Stopwatch &>(xParams);
        if (xSParams.m_bResetTimeOnExit) {
            // RULE-EXCEPTION: R17, empty if-branch: the PDB gives lines 132-136 no code (a compiled-out block, as the 5-line gaps in Activate and Update), and the target stores !DoSetBlackboardVar() in a temp with no branch
            if (!DoSetBlackboardVar(m_xDestBBVar, 0.0f)) {





            }
        }
    }

    Axon_Behaviour::Deactivate();
}
// match: 0x0184AE40
void Axon_Behaviour_BTD_Stopwatch::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_Stopwatch::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1u) {

        xStream >> m_xDestBBVar.m_uBlackboardTemplateHashID;
        xStream >> m_xDestBBVar.m_uBlackboardVarHashID;
    }
    else if (uVersion == 0u) {
        float fTime;
        xStream >> m_xDestBBVar.m_uBlackboardTemplateHashID;
        xStream >> m_xDestBBVar.m_uBlackboardVarHashID;

        xStream >> fTime;
    }
}
// match: 0x0184AFF0
void Axon_Behaviour_BTD_Stopwatch::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xDestBBVar.m_uBlackboardTemplateHashID;
    xStream << m_xDestBBVar.m_uBlackboardVarHashID;
}
// match: 0x0184B080
void Axon_Behaviour_BTD_Stopwatch::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    Asura_Any_Type xTime;
    float fTime;
    if (!DoGetBlackboardVar(m_xDestBBVar, xTime) || !xTime.CopyTo<float>(fTime)) {





        SetFinished(true);
        SetInError(true);
        return;
    }

    fTime += fTimeslice;

    m_fTime = fTime;


    if (!DoSetBlackboardVar(m_xDestBBVar, fTime)) {





        SetFinished(true);
        SetInError(true);
        return;
    }

    if (GetChild()) {

        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());
    }
    else {

        SetFinished(true);
    }
}

// match: 0x0184B2B0
void Axon_Behaviour_BTD_Stopwatch::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);




    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "D: %s: %0.2f", GetParams().GetName(), m_fTime);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
