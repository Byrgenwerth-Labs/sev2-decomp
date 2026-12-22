#include "Axon_Behaviour_BTC_HasThreat.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Font_System.h"


// data: 0x01E6AFA5
bool Axon_Behaviour_BTC_HasThreat::s_bHasThreat = false;


























// match: 0x01838470
Axon_Behaviour_BTC_HasThreat::Axon_Behaviour_BTC_HasThreat(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_HAS_THREAT, xBrain)
{

    if (!Asura_CommandConsole::CmdExists(L"AI.Actor.SetHasThreat")) {

        Asura_CommandConsole::AddCmd(L"AI.Actor.SetHasThreat", ConsoleCmd_SetHasThreat)
            .SetRemoveType(Asura_CommandConsole::REMOVE_AT_RESET);
    }


}
// match: 0x01838590
bool Axon_Behaviour_BTC_HasThreat::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_HAS_THREAT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01838610
// stop: CRC: $LN +1: an empty `if (uVersion == uCURRENT_CHUNK_VERSION) { }` on lines 69..71 gives the exact CRC and line table (an else has no room: the return is on line 64); held for the ruling on empty blocks
void Axon_Behaviour_BTC_HasThreat::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_HasThreat::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);




}
// match: 0x01838740
void Axon_Behaviour_BTC_HasThreat::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}

// match: 0x018387B0
void Axon_Behaviour_BTC_HasThreat::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x018388B0
bool Axon_Behaviour_BTC_HasThreat::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    return s_bHasThreat;
}
// match: 0x018388F0
bool Axon_Behaviour_BTC_HasThreat::ConsoleCmd_SetHasThreat(bool bHasThreat, bool bInterrogate, bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"AI.Actor.SetHasThreat");

    } else {

        if (!bInterrogate) {

            s_bHasThreat = bHasThreat;
        }

        Asura_CommandConsole::Printf("Has Threat: %s", s_bHasThreat ? "On" : "Off");
    }

    return true;
}
