#include "Entity/StaticMessages/PhysicalObject/Asura_Message_ApplyForce_Radial.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_String.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_HashIDs.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Core/Asura_Any_Type.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Colour.h"





















// data: 0x01BA62A0
Asura_Message_ApplyForce_Radial *Asura_Message_ApplyForce_Radial::s_pxApplyRadialForceMessage = NULL;

// data: 0x01BA62A4
Asura_String Asura_Message_ApplyForce_Radial::s_xObjectNameString;


// match: 0x00F551D0
// Asura_Message_ApplyForce_Radial::Initialise
void Asura_Message_ApplyForce_Radial::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uSourcePosObjectGuid = ASURA_GUID_UNREGISTERED;
    m_uExtraInfoBPHash = 0u;
}


// match: 0x00F55220
// Asura_Message_ApplyForce_Radial::ReadFromChunkStream
void Asura_Message_ApplyForce_Radial::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION)
    {
        xStream >> m_uSourcePosObjectGuid;
        xStream >> m_uExtraInfoBPHash;
    }
}
