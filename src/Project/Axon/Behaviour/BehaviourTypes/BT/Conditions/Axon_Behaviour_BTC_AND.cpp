#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_AND.h"

#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "Rendering/Asura_Font_System.h"


























// match: 0x01830CB0
Axon_Behaviour_BTC_AND::Axon_Behaviour_BTC_AND(Axon_Brain &xBrain) : PARENT(AXON_BEHAVIOUR_TYPE_BTC_AND, xBrain)
{
}
// match: 0x01830DE0
bool Axon_Behaviour_BTC_AND::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_AND) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01830E60
void Axon_Behaviour_BTC_AND::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_AND::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x01830F90
void Axon_Behaviour_BTC_AND::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01831000
bool Axon_Behaviour_BTC_AND::Activate()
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










// match: 0x01831100
void Axon_Behaviour_BTC_AND::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}


// match: 0x01831200
bool Axon_Behaviour_BTC_AND::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    Axon_Behaviour *pxChild = GetChild();
    if (pxChild == NULL) {
        return false;
    }

    while (pxChild != NULL) {
        if (pxChild->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTC_BASE)) {
            Axon_Behaviour_BTC_Base *pxBTCChild = static_cast<Axon_Behaviour_BTC_Base *>(pxChild);
            if (!pxBTCChild->DoCheckCondition(eContext)) {
                return false;
            }
        }
        pxChild = pxChild->GetSibling();
    }

    return true;
}
