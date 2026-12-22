#include "Axon_Behaviour_BTD_AlwaysSucceed.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"


























// match: 0x018424A0
Axon_Behaviour_BTD_AlwaysSucceed::Axon_Behaviour_BTD_AlwaysSucceed(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_SUCCEED, xBrain)
{
}
// match: 0x018425D0
bool Axon_Behaviour_BTD_AlwaysSucceed::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_SUCCEED) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01842650
void Axon_Behaviour_BTD_AlwaysSucceed::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_AlwaysSucceed::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, compiled-out block of the current version: the $LN labels count it, the lines 56..58 leave its gap and the CRC is exact only with it
    }
}
// match: 0x01842780
void Axon_Behaviour_BTD_AlwaysSucceed::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x018427F0
bool Axon_Behaviour_BTD_AlwaysSucceed::Activate()
{
    if (!Axon_Behaviour::Activate()) {


        SetInError(false);
        return false;
    }

    if (!GetChild()) {

        SetFinished(true);
        return true;

    } else if (GetChild()->Activate()) {

        SetFinished(GetChild()->IsFinished());
        return true;

    } else {

        SetFinished(true);
        return false;
    }
}

// match: 0x01842900
void Axon_Behaviour_BTD_AlwaysSucceed::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "D: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x018429F0
void Axon_Behaviour_BTD_AlwaysSucceed::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (!GetChild() || GetChild()->IsFinished()) {

        SetFinished(true);
    }
}
