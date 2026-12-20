#include "Entity/Spawners/Asura_ServerEntity_StartPoint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"


























// data: 0x01BA34BC
Asura_Hashed_List<Asura_ServerEntity_StartPoint> Asura_ServerEntity_StartPoint::s_xList(3);









// match: 0x00E68460
// Asura_ServerEntity_StartPoint::Asura_ServerEntity_StartPoint
Asura_ServerEntity_StartPoint::Asura_ServerEntity_StartPoint(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid), m_xPosition(Asura_Maths::ZeroVector3), m_xOrientation(Asura_Maths::IdentityMatrix3x3)
{


    SetNeverUpdateClient();
    SetNeverUpdates(true);

    Asura_ServerEntity_StartPoint::s_xList.AddToList(this, true);
}
// pdbx: overlap: the first line entry of Asura_ServerEntity_StartPoint::~Asura_ServerEntity_StartPoint is line 56, but line 53 is the first free one
// match: 0x00E685D0
// Asura_ServerEntity_StartPoint::~Asura_ServerEntity_StartPoint
Asura_ServerEntity_StartPoint::~Asura_ServerEntity_StartPoint()
{
    Asura_ServerEntity_StartPoint::s_xList.RemoveFromList(this);
} // pdbx: the closing brace's line entry is line 58

// match: 0x00E68640
// Asura_ServerEntity_StartPoint::Create
Asura_Entity *Asura_ServerEntity_StartPoint::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_StartPoint(41, uGuid);
}



// match: 0x00E686F0
// Asura_ServerEntity_StartPoint::WriteToChunkStream
void Asura_ServerEntity_StartPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const int iVersion = 2;

    xStream << iVersion;

    Asura_Entity_Server::WriteToChunkStream(xStream);


    xStream << m_xPosition;
    xStream << m_xOrientation;
}
// match: 0x00E68790
// Asura_ServerEntity_StartPoint::ReadFromChunkStream
void Asura_ServerEntity_StartPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion = -1;
    xStream >> iChunkVersion;
    if (iChunkVersion >= 1) {
        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }
    if (iChunkVersion > 2 || iChunkVersion < 0) {






        ASURA_ASSERT(0, "Unknown chunk buffer version for start point.\n");
        return;
    }

    xStream >> m_xPosition;
    xStream >> m_xOrientation;

    if (iChunkVersion <= 1) {
        unsigned int uDummyFlags = 0u;
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(uDummyFlags);
        xStream >> xFlagsBitfield;
        if (uDummyFlags != 0u) {
            SetStatusFromLoad(Asura_Entity::Status(true, false));
        }
    }
}

// pdbx: functions the PDB places in Asura_ServerEntity_StartPoint.obj whose lines are in other files (or that have none):
//   0x00E68CF0  Asura_Hashed_List<Asura_ServerEntity_StartPoint>::Asura_Hashed_List<Asura_ServerEntity_StartPoint>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:69
//   0x00E68E50  Asura_Hashed_List<Asura_ServerEntity_StartPoint>::~Asura_Hashed_List<Asura_ServerEntity_StartPoint>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:84
//   0x00E68FB0  Asura_Hashed_List<Asura_ServerEntity_StartPoint>::Clear  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:100
//   0x00E68970  Asura_Hashed_List<Asura_ServerEntity_StartPoint>::AddToList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:121
//   0x00E68BC0  Asura_Hashed_List<Asura_ServerEntity_StartPoint>::RemoveFromListIfPresent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:144
//   0x00E68B00  Asura_Hashed_List<Asura_ServerEntity_StartPoint>::RemoveFromList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:186
//   0x00E68520  Asura_ServerEntity_StartPoint::CanBeSavedToChunk  c:\sourcecode\asura_root\asura\independent\entity\spawners\asura_serverentity_startpoint.h:39
//   0x00E68560  Asura_ServerEntity_StartPoint::`scalar deleting destructor'  (no line entries)
//   0x018FD8C0  `dynamic atexit destructor for 'Asura_ServerEntity_StartPoint::s_xList''  (no line entries)
