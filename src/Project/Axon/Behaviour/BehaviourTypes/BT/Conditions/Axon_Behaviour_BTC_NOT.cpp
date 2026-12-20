#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_NOT.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"

























// match: 0x0183B5D0
Axon_Behaviour_BTC_NOT::Axon_Behaviour_BTC_NOT(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_NOT, xBrain)
{
}

// match: 0x0183B700
bool Axon_Behaviour_BTC_NOT::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_NOT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0183B780
void Axon_Behaviour_BTC_NOT::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_NOT::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x0183B8B0
void Axon_Behaviour_BTC_NOT::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x0183B920
bool Axon_Behaviour_BTC_NOT::Activate()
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

// match: 0x0183BA20
void Axon_Behaviour_BTC_NOT::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}


// match: 0x0183BB20
bool Axon_Behaviour_BTC_NOT::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    Axon_Behaviour *pxChild = GetChild();
    if (pxChild != NULL) {
        if (pxChild->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTC_BASE)) {
            Axon_Behaviour_BTC_Base *pxBTCChild = static_cast<Axon_Behaviour_BTC_Base *>(pxChild);
            return !pxBTCChild->DoCheckCondition(eContext);
        }
    }
    return false;
}
