#include "Axon_Behaviour_BTD_Speed.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Speed.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
































// match: 0x0184A040
Axon_Behaviour_BTD_Speed::Axon_Behaviour_BTD_Speed(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_SPEED, xBrain)
{
}
// match: 0x0184A170
bool Axon_Behaviour_BTD_Speed::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_SPEED) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0184A1F0
bool Axon_Behaviour_BTD_Speed::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    if (!GetChild()) {

        SetFinished(true);
        return true;

    } else if (GetChild()->Activate()) {

        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());
        return true;

    } else {

        SetFinished(true);
        SetInError(true);
        return false;
    }
}
// match: 0x0184A320
// stop: CRC: $LN +1: the then-branch on lines 89..90 is empty and its else starts on line 91 (its jmp and block record; exact CRC and line table that way); held for the ruling on empty blocks
void Axon_Behaviour_BTD_Speed::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_Speed::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1) {


        return;
    }
    float fDummy;
    xStream >> fDummy;

}
// match: 0x0184A480
void Axon_Behaviour_BTD_Speed::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x0184A4F0
void Axon_Behaviour_BTD_Speed::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (GetChild()) {

        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());

    } else {

        SetFinished(true);
    }
}

// match: 0x0184A5B0
void Axon_Behaviour_BTD_Speed::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);




    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "D: %s: %0.2f", GetParams().GetName(), GetSpeed());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}















// match: 0x0184A6C0
float Axon_Behaviour_BTD_Speed::GetSpeed() const
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTD_SPEED)) {


        const Axon_BehaviourParams_BTD_Speed &xSParams = static_cast<const Axon_BehaviourParams_BTD_Speed &>(xParams);

        float fSpeed = 0.5f;
        Asura_Any_Type xAnyType;
        if (xSParams.m_xSpeed.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo(fSpeed)) {

            return fSpeed;
        }
    }

    return 0.5f;
}
