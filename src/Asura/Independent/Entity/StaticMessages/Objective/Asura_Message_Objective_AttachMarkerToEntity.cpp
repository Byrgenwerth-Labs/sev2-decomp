#include "Entity/StaticMessages/Objective/Asura_Message_Objective_AttachMarkerToEntity.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PlatformMaths.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Animation/Asura_PlatformHierarchy.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Animation/Asura_Hierarchy.h"
#include "Core/Asura_StaticBVH.h"

// data: 0x01BA62EC
Asura_Message_Objective_AttachMarkerToEntity *Asura_Message_Objective_AttachMarkerToEntity::s_pxData;
// data: 0x01BA62F0
Asura_Dialog *Asura_Message_Objective_AttachMarkerToEntity::s_pxEventMarkerDialog;






















// match: 0x00F57D70
void Asura_Message_Objective_AttachMarkerToEntity::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uEntity = 999u;



}
// match: 0x00F57DC0
void Asura_Message_Objective_AttachMarkerToEntity::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uEntity;
    }
}