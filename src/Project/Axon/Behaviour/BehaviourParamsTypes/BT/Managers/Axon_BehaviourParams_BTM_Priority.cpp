#include "Axon_BehaviourParams_BTM_Priority.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





























// match: 0x01871B10
Axon_BehaviourParams_BTM_Serial::Axon_BehaviourParams_BTM_Serial(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTM_SERIAL, uBehaviourType)
{

    m_iExecutionPolicy = Axon_Behaviour_BTM_Base::EXECUTE_UNTIL_FAILURE;
}
// match: 0x01871CE0
bool Axon_BehaviourParams_BTM_Serial::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTM_SERIAL) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01871D60
// stop: CRC: 1 $LN label short: a compiled-out block in the line gap 74..85, either an else of the last if or an if of its own (each gives the exact CRC); the PDB does not show which
void Axon_BehaviourParams_BTM_Serial::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTM_Serial::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);


    if (m_iExecutionPolicy == Axon_Behaviour_BTM_Base::EXECUTE_CONTINUOUSLY) {

        m_iExecutionPolicy = Axon_Behaviour_BTM_Base::EXECUTE_ALL;


        ASURA_ASSERTF(false, "Changed Serial manager '%s' to use EXECUTE_ALL execution scheme.\nYou will need to insert a looping decorator above this now.", GetName());
    }
    if (m_iExecutionPolicy == Axon_Behaviour_BTM_Base::EXECUTE_ONE) {

        m_iExecutionPolicy = Axon_Behaviour_BTM_Base::EXECUTE_UNTIL_FAILURE;

        ASURA_ASSERTF(false, "Changed Serial manager '%s' to use EXECUTE_UNTIL_FAILURE execution scheme.", GetName());
    }












}
// match: 0x01871FD0
void Axon_BehaviourParams_BTM_Serial::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
