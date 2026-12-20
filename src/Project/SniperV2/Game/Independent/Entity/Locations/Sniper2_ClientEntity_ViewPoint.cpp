#include "Entity/Locations/Sniper2_ClientEntity_ViewPoint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"




















// data: 0x01E65D00
Asura_Hashed_List<Sniper2_ClientEntity_ViewPoint> Sniper2_ClientEntity_ViewPoint::s_xList(2);

// match: 0x01612CF0
Sniper2_ClientEntity_ViewPoint::Sniper2_ClientEntity_ViewPoint(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_Entity_Client(usClassification, uGuid), m_xPosition(Asura_Maths::ZeroVector3), m_xOrientation(Asura_Maths::IdentityMatrix3x3), m_bCanTrackPasserBy(false)
{
    s_xList.AddToList(this, true);
}

// match: 0x01612E20
Sniper2_ClientEntity_ViewPoint::~Sniper2_ClientEntity_ViewPoint()
{
    s_xList.RemoveFromList(this);
}







// match: 0x01612ED0
Asura_Entity *Sniper2_ClientEntity_ViewPoint::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Sniper2_ClientEntity_ViewPoint *pxViewPoint = new Sniper2_ClientEntity_ViewPoint(32780, uGuid);
    if (pxViewPoint != NULL) {
        pxViewPoint->ReadFromChunkStream(xStream);
        return pxViewPoint;
    }
    return NULL;
}

// match: 0x01613010
void Sniper2_ClientEntity_ViewPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion = -1;
    xStream >> iChunkVersion;
    Asura_Entity_Server::SkippedServerData xSkippedData;
    Asura_Entity_Server::SkipDataInChunkStream(xStream, &xSkippedData);
    SetBlueprintHashID(xSkippedData.m_uBlueprintHashID);
    SetBlueprintTypeHashID(xSkippedData.m_uBlueprintTypeHashID);
    xStream >> m_xPosition;
    xStream >> m_xOrientation;
    if (iChunkVersion >= 1) {
        int iReadIt;
        xStream >> iReadIt;
        m_bCanTrackPasserBy = iReadIt != 0;
    }
}
