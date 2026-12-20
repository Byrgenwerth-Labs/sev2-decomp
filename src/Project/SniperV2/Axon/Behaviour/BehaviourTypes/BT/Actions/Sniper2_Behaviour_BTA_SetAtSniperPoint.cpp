#include "Sniper2_Behaviour_BTA_SetAtSniperPoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_SetAtSniperPoint.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"























// match: 0x01495650
Sniper2_Behaviour_BTA_SetAtSniperPoint::Sniper2_Behaviour_BTA_SetAtSniperPoint(Axon_Project_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_SETATSNIPERPOINT, xBrain)
    , m_uSniperPointGuid(ASURA_GUID_UNREGISTERED)
{
}



// match: 0x01495790
bool Sniper2_Behaviour_BTA_SetAtSniperPoint::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_SETATSNIPERPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}


// match: 0x01495810
void Sniper2_Behaviour_BTA_SetAtSniperPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_SetAtSniperPoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x01495940
void Sniper2_Behaviour_BTA_SetAtSniperPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}


// match: 0x014959B0
bool Sniper2_Behaviour_BTA_SetAtSniperPoint::Activate()
{
    bool bOk = PARENT::Activate();

    const Axon_BehaviourParams &xParams = GetParams();
    Asura_Any_Type xAnyType;
    if (xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_SETATSNIPERPOINT))
    {
        const Sniper2_BehaviourParams_BTA_SetAtSniperPoint &xFPBNParams = static_cast<const Sniper2_BehaviourParams_BTA_SetAtSniperPoint &>(xParams);

        Asura_Guid_Wrapper xGuid(ASURA_GUID_UNREGISTERED);
        if (xFPBNParams.m_xSniperPointGuid.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo(xGuid))
        {
            m_uSniperPointGuid = xGuid.m_uGuid;
            GetProjectBrain().SetCurrentSniperPointGuid(m_uSniperPointGuid);
        }
        else
        {
            bOk = false;
        }
    }

    if (!bOk)
    {
        SetInError(true);
    }
    SetFinished(true);

    return bOk;
}





// match: 0x01495BC0
void Sniper2_Behaviour_BTA_SetAtSniperPoint::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
