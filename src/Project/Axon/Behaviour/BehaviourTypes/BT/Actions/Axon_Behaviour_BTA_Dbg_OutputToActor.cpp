#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Dbg_OutputToActor.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Dbg_OutputToActor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"




























// match: 0x01815800
Axon_Behaviour_BTA_Dbg_OutputToActor::Axon_Behaviour_BTA_Dbg_OutputToActor(Axon_Brain &xBrain) : Axon_Behaviour_BTA_Base(119u, xBrain), m_fTimeLeft(0.0f)
{
}
// match: 0x01815980
bool Axon_Behaviour_BTA_Dbg_OutputToActor::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 119u) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01815A00
void Axon_Behaviour_BTA_Dbg_OutputToActor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_Dbg_OutputToActor::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1u)
    {
        xStream >> m_fTimeLeft;
    }
}
// match: 0x01815B50
// Axon_Behaviour_BTA_Dbg_OutputToActor::WriteToChunkStream
void Axon_Behaviour_BTA_Dbg_OutputToActor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_fTimeLeft;
}

// match: 0x01815BD0
// Axon_Behaviour_BTA_Dbg_OutputToActor::PostLoadInitialise
void Axon_Behaviour_BTA_Dbg_OutputToActor::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();

    if (m_fTimeLeft > 0.0f)
    {
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(119u))
        {
            const Axon_BehaviourParams_BTA_Dbg_OutputToActor &xOTAParams = static_cast<const Axon_BehaviourParams_BTA_Dbg_OutputToActor &>(xParams);
            GetBrain().AddHeadDebugText(xOTAParams.m_xString, m_fTimeLeft, xOTAParams.m_fRange, 0xFFFFFFFFu, 0u);
        }
    }
}



// match: 0x01815CC0
// Axon_Behaviour_BTA_Dbg_OutputToActor::Activate
bool Axon_Behaviour_BTA_Dbg_OutputToActor::Activate()
{
    if (!PARENT::Activate())
    {
        return false;
    }

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(119u))
    {
        return false;
    }

    const Axon_BehaviourParams_BTA_Dbg_OutputToActor &xOTAParams = static_cast<const Axon_BehaviourParams_BTA_Dbg_OutputToActor &>(xParams);
    m_fTimeLeft = xOTAParams.m_fDuration;
    GetBrain().AddHeadDebugText(xOTAParams.m_xString, xOTAParams.m_fDuration, xOTAParams.m_fRange, 0xFFFFFFFFu, 0u);
    SetFinished(Asura_Maths::Abs(m_fTimeLeft) < 0.1f);
    return true;
}








// match: 0x01815E70
// Axon_Behaviour_BTA_Dbg_OutputToActor::RenderDebugInfo
void Axon_Behaviour_BTA_Dbg_OutputToActor::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}


// match: 0x01815F60
// Axon_Behaviour_BTA_Dbg_OutputToActor::PerFrameUpdate
void Axon_Behaviour_BTA_Dbg_OutputToActor::PerFrameUpdate(const float fTimeslice)
{
    PARENT::PerFrameUpdate(fTimeslice);

    if (m_fTimeLeft > 0.0f)
    {
        m_fTimeLeft -= fTimeslice;
        SetFinished(m_fTimeLeft <= 0.0f);
    }
}
