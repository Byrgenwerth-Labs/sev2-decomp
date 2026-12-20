#include "Axon_Behaviour_BTC_OR.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
























// match: 0x0183BBE0
Axon_Behaviour_BTC_OR::Axon_Behaviour_BTC_OR(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_OR, xBrain)
{
}

// match: 0x0183BD10
bool Axon_Behaviour_BTC_OR::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_OR) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x0183BD90
void Axon_Behaviour_BTC_OR::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_OR::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x0183BEC0
void Axon_Behaviour_BTC_OR::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x0183BF30
bool Axon_Behaviour_BTC_OR::Activate()
{
    if (!PARENT::Activate()) {
        return false;
    }

    Axon_Behaviour *pxChild = GetChild();
    while (pxChild != NULL) {
        if (!pxChild->Activate()) {
            return false;
        }
        if (pxChild->IsInError()) {
            SetInError(true);
            return false;
        }
        if (pxChild->IsFinished()) {
            SetFinished(true);
            return true;
        }
        pxChild = pxChild->GetSibling();
    }

    return true;
}

// match: 0x0183C030
void Axon_Behaviour_BTC_OR::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x0183C130
bool Axon_Behaviour_BTC_OR::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    Axon_Behaviour *pxChild = GetChild();
    while (pxChild != NULL) {
        if (pxChild->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTC_BASE)) {
            Axon_Behaviour_BTC_Base *pxBTCChild = static_cast<Axon_Behaviour_BTC_Base *>(pxChild);
            if (pxBTCChild->DoCheckCondition(eContext)) {
                return true;
            }
        }
        pxChild = pxChild->GetSibling();
    }
    return false;
}
