#include "Entity/StaticMessages/PhysicalObject/Asura_Message_ApplyForce_Linear.h"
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





















// data: 0x01BA6288
Asura_Message_ApplyForce_Linear *Asura_Message_ApplyForce_Linear::s_pxApplyLinearForceMessage = NULL;

// data: 0x01BA6290
Asura_String Asura_Message_ApplyForce_Linear::s_xObjectNameString;


// match: 0x00F54EF0
// Asura_Message_ApplyForce_Linear::Initialise
void Asura_Message_ApplyForce_Linear::Initialise(Asura_StaticMessage *pxMessage)
{
    m_xOffsetFromCentreOfMass.Zero();
    m_uSourcePosObjectGuid = 999u;
    m_uExtraInfoBPHash = 0u;
    m_fHorizontalAngle = 0.0f;
    m_fVerticalAngle = 0.0f;

}


// match: 0x00F54F90
// Asura_Message_ApplyForce_Linear::ReadFromChunkStream
void Asura_Message_ApplyForce_Linear::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion)
    {
    case 0:
    {
        xStream >> m_xOffsetFromCentreOfMass.x;
        xStream >> m_xOffsetFromCentreOfMass.y;
        xStream >> m_xOffsetFromCentreOfMass.z;
        xStream >> m_uSourcePosObjectGuid;
        xStream >> m_uExtraInfoBPHash;
        m_fHorizontalAngle = 0.0f;
        m_fVerticalAngle = 0.0f;
        break;
    }
    case 1:
    {

        xStream >> m_xOffsetFromCentreOfMass.x;
        xStream >> m_xOffsetFromCentreOfMass.y;
        xStream >> m_xOffsetFromCentreOfMass.z;
        xStream >> m_uSourcePosObjectGuid;
        xStream >> m_uExtraInfoBPHash;
        xStream >> m_fHorizontalAngle;
        xStream >> m_fVerticalAngle;
        break;
    }
    default:
    {

        ASURA_ASSERTF(false, "Chunk error, invalid version %d for reading", uVersion);
        break;
    }
    }
}
