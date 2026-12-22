#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_AlwaysFail.h"

#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "Rendering/Asura_Font_System.h"


























// match: 0x01841E70
Axon_Behaviour_BTD_AlwaysFail::Axon_Behaviour_BTD_AlwaysFail(Axon_Brain &xBrain) : PARENT(AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_FAIL, xBrain)
{
}
// match: 0x01841FA0
bool Axon_Behaviour_BTD_AlwaysFail::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_FAIL) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01842020
void Axon_Behaviour_BTD_AlwaysFail::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_AlwaysFail::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, compiled-out block of the current version: the $LN labels count it, the lines 56..58 leave its gap and the CRC is exact only with it
    }
}
// match: 0x01842150
void Axon_Behaviour_BTD_AlwaysFail::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x018421C0
bool Axon_Behaviour_BTD_AlwaysFail::Activate()
{
    if (!PARENT::Activate()) {
        SetInError(true);
        return false;
    }

    if (GetChild() == NULL) {
        SetFinished(true);
        SetInError(true);
        return true;
    } else {
        if (GetChild()->Activate()) {
            SetFinished(GetChild()->IsFinished());
            SetInError(GetChild()->IsFinished());
            return true;
        } else {
            SetFinished(true);
            SetInError(true);
            return false;
        }
    }
}






// match: 0x01842310
void Axon_Behaviour_BTD_AlwaysFail::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "D: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x01842400
void Axon_Behaviour_BTD_AlwaysFail::Update(const float fTimeslice)
{
    PARENT::Update(fTimeslice);

    if (GetChild() == NULL || GetChild()->IsFinished()) {
        SetFinished(true);
        SetInError(true);
    }
}
