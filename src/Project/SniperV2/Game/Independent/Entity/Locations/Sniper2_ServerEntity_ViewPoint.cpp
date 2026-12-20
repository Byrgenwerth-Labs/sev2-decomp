#include "Entity/Locations/Sniper2_ServerEntity_ViewPoint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"





















// data: 0x01E65D4C
Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint> Sniper2_ServerEntity_ViewPoint::s_xList(3);






// match: 0x01615A20
// Sniper2_ServerEntity_ViewPoint::Sniper2_ServerEntity_ViewPoint
Sniper2_ServerEntity_ViewPoint::Sniper2_ServerEntity_ViewPoint(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid), m_xPosition(Asura_Maths::ZeroVector3), m_xOrientation(Asura_Maths::IdentityMatrix3x3), m_bCanTrackPasserBy(false)
{
    SetNeverUpdates(true);
    SetNeverUpdateClient();

    Sniper2_ServerEntity_ViewPoint::s_xList.AddToList(this, true);
}
// pdbx: overlap: the first line entry of Sniper2_ServerEntity_ViewPoint::~Sniper2_ServerEntity_ViewPoint is line 46, but line 43 is the first free one
// match: 0x01615BA0
// Sniper2_ServerEntity_ViewPoint::~Sniper2_ServerEntity_ViewPoint
Sniper2_ServerEntity_ViewPoint::~Sniper2_ServerEntity_ViewPoint()
{
    Sniper2_ServerEntity_ViewPoint::s_xList.RemoveFromList(this);
} // pdbx: the closing brace's line entry is line 48
// pdbx: overlap: the first line entry of Sniper2_ServerEntity_ViewPoint::WriteToChunkStream is line 51, but line 50 is the first free one
// match: 0x01615C10
// Sniper2_ServerEntity_ViewPoint::WriteToChunkStream
void Sniper2_ServerEntity_ViewPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const int iVersion = 1;
    xStream << iVersion;
    Asura_Entity_Server::WriteToChunkStream(xStream);
    xStream << m_xPosition;
    xStream << m_xOrientation;
    xStream << static_cast<int>(m_bCanTrackPasserBy);
}


// match: 0x01615CC0
void Sniper2_ServerEntity_ViewPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion = -1;
    xStream >> iChunkVersion;
    Asura_Entity_Server::ReadFromChunkStream(xStream);
    if (iChunkVersion > 1 || iChunkVersion < 0) {





        ASURA_ASSERT(0, "Unknown chunk buffer version for view point.\n");
    }

    xStream >> m_xPosition;
    xStream >> m_xOrientation;

    if (iChunkVersion >= 1) {
        int iReadIt;
        xStream >> iReadIt;
        m_bCanTrackPasserBy = iReadIt != 0;
    }
}




// match: 0x01615E50
// Sniper2_ServerEntity_ViewPoint::Create
Asura_Entity *Sniper2_ServerEntity_ViewPoint::Create(unsigned int uGuid)
{
    return new Sniper2_ServerEntity_ViewPoint(32780, uGuid);
}

// pdbx: functions the PDB places in Sniper2_ServerEntity_ViewPoint.obj whose lines are in other files (or that have none):
//   0x016163C0  Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint>::Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:69
//   0x01616520  Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint>::~Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:84
//   0x01616680  Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint>::Clear  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:100
//   0x01615F00  Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint>::AddToList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:121
//   0x01616150  Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint>::RemoveFromListIfPresent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:144
//   0x01616090  Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint>::RemoveFromList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:186
//   0x01616280  Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint>::FindObject  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:193
//   0x01616370  Asura_Hashed_List<Sniper2_ServerEntity_ViewPoint>::GetHashIndex  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:227
//   0x01615AF0  Sniper2_ServerEntity_ViewPoint::CanBeSavedToChunk  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\locations\sniper2_serverentity_viewpoint.h:35
//   0x01615B30  Sniper2_ServerEntity_ViewPoint::`scalar deleting destructor'  (no line entries)
//   0x0190F210  `dynamic atexit destructor for 'Sniper2_ServerEntity_ViewPoint::s_xList''  (no line entries)
