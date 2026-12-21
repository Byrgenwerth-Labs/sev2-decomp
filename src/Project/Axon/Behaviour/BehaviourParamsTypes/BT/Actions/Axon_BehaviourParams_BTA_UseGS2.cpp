#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_UseGS2.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Guid.h"








































// match: 0x01861620
Axon_BehaviourParams_BTA_UseGS2::Axon_BehaviourParams_BTA_UseGS2(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_USE_GS2, uBehaviourType), m_xGS2Node(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_GS2Node), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_bCreateInline(false), m_bTeleportToNode(false)
{



}
// match: 0x01861850
bool Axon_BehaviourParams_BTA_UseGS2::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_USE_GS2) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x018618D0
void Axon_BehaviourParams_BTA_UseGS2::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_UseGS2::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 5) {

        m_xGS2Node.ReadFromChunkStream(xStream);
        xStream >> m_bCreateInline;
        xStream >> m_bTeleportToNode;

    } else if (uVersion == 4) {

        m_xGS2Node.ReadFromChunkStream(xStream);
        xStream >> m_bCreateInline;

    } else if (uVersion == 3) {

        m_xGS2Node.ReadFromChunkStream(xStream);

    } else if (uVersion == 2) {
        int i; unsigned int u;
        float f; bool b;
        xStream >> i;

        xStream >> u;
        xStream >> u;
        xStream >> u;

        xStream >> f;

        xStream >> b;

    } else if (uVersion == 1) {
        int i; unsigned int u;
        float f; bool b;
        xStream >> i;

        xStream >> u;
        xStream >> u;

        xStream >> f;

        xStream >> b;

    } else if (uVersion == 0) {
        unsigned int u;

        xStream >> u;
    }
}
// match: 0x01861C10
void Axon_BehaviourParams_BTA_UseGS2::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xGS2Node.WriteToChunkStream(xStream);
    xStream << m_bCreateInline;
    xStream << m_bTeleportToNode;
}
