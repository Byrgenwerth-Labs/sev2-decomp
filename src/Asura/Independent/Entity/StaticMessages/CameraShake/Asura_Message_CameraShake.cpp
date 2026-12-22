#include "Entity/StaticMessages/CameraShake/Asura_Message_CameraShake.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_GUID.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Camera/Asura_Camera.h"
#include "Collections/Asura_Iterator_BinaryTreeData.h"
#include "Camera/Asura_Frustum_Planes.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Entity/Asura_Entity.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Core/Asura_Graph.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_StaticMessageBlock.h"

























// match: 0x00F528B0
// Asura_Message_CameraShake::Initialise
void Asura_Message_CameraShake::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uShake = 0;
    m_uSourceGuid = ASURA_GUID_UNREGISTERED;
}


// match: 0x00F52900
// Asura_Message_CameraShake::ReadFromChunkStream
void Asura_Message_CameraShake::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION) {

        xStream >> m_uShake;
        xStream >> m_uSourceGuid;
    }
}
