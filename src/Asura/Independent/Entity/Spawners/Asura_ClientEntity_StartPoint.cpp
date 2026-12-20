#include "Entity/Spawners/Asura_ClientEntity_StartPoint.h"
#include "Entity/Spawners/Asura_ServerEntity_StartPoint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Network.h"
























// data: 0x01BA3498
Asura_Hashed_List<Asura_ClientEntity_StartPoint> Asura_ClientEntity_StartPoint::s_xList(2);




// match: 0x00E670B0
Asura_ClientEntity_StartPoint::Asura_ClientEntity_StartPoint(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid)
    , Asura_Entity_Client(usClassification, uGuid)
    , m_xPosition(Asura_Maths::ZeroVector3)
    , m_xOrientation(Asura_Maths::IdentityMatrix3x3)
{
    s_xList.AddToList(this, true);
}

// match: 0x00E671E0
Asura_ClientEntity_StartPoint::~Asura_ClientEntity_StartPoint()
{
    s_xList.RemoveFromList(this);
}


// match: 0x00E67290
Asura_Entity *Asura_ClientEntity_StartPoint::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ClientEntity_StartPoint *pxStartPoint = new Asura_ClientEntity_StartPoint(AsuraEntityClass_StartPoint, uGuid);
    if (pxStartPoint != NULL) {
        pxStartPoint->ReadFromChunkStream(xStream);
        return pxStartPoint;
    }
    return NULL;
}






// match: 0x00E673C0
void Asura_ClientEntity_StartPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion = -1;
    xStream >> iChunkVersion;

    if (iChunkVersion >= 1) {
        Asura_Entity_Server::SkippedServerData xSkippedData;
        Asura_Entity_Server::SkipDataInChunkStream(xStream, &xSkippedData);
        SetBlueprintHashID(xSkippedData.m_uBlueprintHashID);
        SetBlueprintTypeHashID(xSkippedData.m_uBlueprintTypeHashID);
    }








    if (iChunkVersion > 2 || iChunkVersion < 0) {
        ASURA_ASSERT(0, "Unknown chunk buffer version for start point.\n");
        return;
    }

    xStream >> m_xPosition;
    xStream >> m_xOrientation;

    if (iChunkVersion <= 1) {
        unsigned int uDummyFlags = 0;
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(uDummyFlags);
        xStream >> xFlagsBitfield;
        if (uDummyFlags != 0) {
            SetStatusFromLoad(Asura_Entity::Status(true, false));
        }
    }

    if (Asura_Network::IsServer()) {
        const Asura_ServerEntity_StartPoint *pxServerEntity = Asura_ServerEntity_StartPoint::FindEntity(GetGuid());



        ASURA_ASSERT(pxServerEntity, "failed to find corresponding server entity start point");
        if (pxServerEntity != NULL) {


            ASURA_ASSERT(pxServerEntity->GetPosition() == m_xPosition && pxServerEntity->GetOrientation() == m_xOrientation, "client and server start point entities don't match");
        }
    }
}
