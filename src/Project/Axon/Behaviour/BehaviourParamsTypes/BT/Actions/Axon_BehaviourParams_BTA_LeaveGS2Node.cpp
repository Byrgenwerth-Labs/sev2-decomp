#include "Axon_BehaviourParams_BTA_LeaveGS2Node.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Guid.h"

























// match: 0x0185C980
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Axon_BehaviourParams_BTA_LeaveGS2Node::Axon_BehaviourParams_BTA_LeaveGS2Node(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_LEAVE_GS2_NODE, uBehaviourType), m_xLinkGuid(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_GS2Spline), Axon_MetaValue::METATYPE_CONSTANT)
{

}
// match: 0x0185CBA0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Axon_BehaviourParams_BTA_LeaveGS2Node::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTA_LEAVE_GS2_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0185CC20
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Axon_BehaviourParams_BTA_LeaveGS2Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_LeaveGS2Node::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1u) {

        m_xLinkGuid.ReadFromChunkStream(xStream);
    }
}
// match: 0x0185CD70
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Axon_BehaviourParams_BTA_LeaveGS2Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xLinkGuid.WriteToChunkStream(xStream);
}
