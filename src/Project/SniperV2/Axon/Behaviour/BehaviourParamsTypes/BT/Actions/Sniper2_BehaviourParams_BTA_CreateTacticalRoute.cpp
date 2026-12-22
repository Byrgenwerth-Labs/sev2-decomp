#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_CreateTacticalRoute.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Asura_Maths.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Knowledge/Sniper2_Knowledge.h"






















// match: 0x014AD420
Sniper2_BehaviourParams_BTA_CreateTacticalRoute::Sniper2_BehaviourParams_BTA_CreateTacticalRoute(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_CREATE_TACTICAL_ROUTE, uBehaviourType), m_xStartPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xDestinationPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_eRouteType(0)
{





}
// match: 0x014AD680
bool Sniper2_BehaviourParams_BTA_CreateTacticalRoute::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_CREATE_TACTICAL_ROUTE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014AD700
void Sniper2_BehaviourParams_BTA_CreateTacticalRoute::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_CreateTacticalRoute::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    m_xStartPosition.ReadFromChunkStream(xStream);
    m_xDestinationPosition.ReadFromChunkStream(xStream);

    xStream >> m_eRouteType;

}
// match: 0x014AD860
void Sniper2_BehaviourParams_BTA_CreateTacticalRoute::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xStartPosition.WriteToChunkStream(xStream);
    m_xDestinationPosition.WriteToChunkStream(xStream);

    xStream << m_eRouteType;
}
