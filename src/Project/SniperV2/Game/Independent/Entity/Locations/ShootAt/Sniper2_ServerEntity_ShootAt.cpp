#include "Entity/Locations/ShootAt/Sniper2_ServerEntity_ShootAt.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"






















// data: 0x01E65F0C
Asura_Hashed_List<Sniper2_ServerEntity_ShootAt> Sniper2_ServerEntity_ShootAt::s_xList(2);





// match: 0x01624B10
// Sniper2_ServerEntity_ShootAt::Sniper2_ServerEntity_ShootAt
Sniper2_ServerEntity_ShootAt::Sniper2_ServerEntity_ShootAt(unsigned short usClassification, const unsigned int uGuid)
    : Asura_ServerEntity_Node(usClassification, uGuid), m_bShootAtPlayer(false), m_bShootAtLinkedEntity(false), m_uLinkedShootAtEntity(999u)
{
    SetNeverUpdateClient();
    SetNeverUpdates(true);
    Sniper2_ServerEntity_ShootAt::s_xList.AddToList(this, true);
}



// match: 0x01624D00
// Sniper2_ServerEntity_ShootAt::Create
Asura_Entity *Sniper2_ServerEntity_ShootAt::Create(const unsigned int uGuid)
{
    return new Sniper2_ServerEntity_ShootAt(32796, uGuid);
}


// match: 0x01624DB0
// Sniper2_ServerEntity_ShootAt::~Sniper2_ServerEntity_ShootAt
Sniper2_ServerEntity_ShootAt::~Sniper2_ServerEntity_ShootAt()
{
    Sniper2_ServerEntity_ShootAt::s_xList.RemoveFromList(this);
}


// match: 0x01624E20
// Sniper2_ServerEntity_ShootAt::PostLoadInitialise
void Sniper2_ServerEntity_ShootAt::PostLoadInitialise()
{
    Asura_Entity_Server::PostLoadInitialise();
}


// match: 0x01624E70
// Sniper2_ServerEntity_ShootAt::WriteToChunkStream
void Sniper2_ServerEntity_ShootAt::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << 1;


    Asura_ServerEntity_Node::WriteToChunkStream(xStream);

    xStream << m_bShootAtPlayer;
    xStream << m_bShootAtLinkedEntity;
    xStream << m_uLinkedShootAtEntity;
}


// match: 0x01624F10
// Sniper2_ServerEntity_ShootAt::ReadFromChunkStream
void Sniper2_ServerEntity_ShootAt::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;

    xStream >> uVersion;


    Asura_ServerEntity_Node::ReadFromChunkStream(xStream);

    xStream >> m_bShootAtPlayer;
    xStream >> m_bShootAtLinkedEntity;
    xStream >> m_uLinkedShootAtEntity;
}

// pdbx: functions the PDB places in Sniper2_ServerEntity_ShootAt.obj whose lines are in other files (or that have none):
//   0x01625370  Asura_Hashed_List<Sniper2_ServerEntity_ShootAt>::Asura_Hashed_List<Sniper2_ServerEntity_ShootAt>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:69
//   0x016254D0  Asura_Hashed_List<Sniper2_ServerEntity_ShootAt>::~Asura_Hashed_List<Sniper2_ServerEntity_ShootAt>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:84
//   0x01625630  Asura_Hashed_List<Sniper2_ServerEntity_ShootAt>::Clear  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:100
//   0x01624FF0  Asura_Hashed_List<Sniper2_ServerEntity_ShootAt>::AddToList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:121
//   0x01625240  Asura_Hashed_List<Sniper2_ServerEntity_ShootAt>::RemoveFromListIfPresent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:144
//   0x01625180  Asura_Hashed_List<Sniper2_ServerEntity_ShootAt>::RemoveFromList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:186
//   0x01624BD0  Sniper2_ServerEntity_ShootAt::CanBeSavedToChunk  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\locations\shootat\sniper2_serverentity_shootat.h:36
//   0x01624C10  Sniper2_ServerEntity_ShootAt::IsFilledFromChunkBuffer  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\locations\shootat\sniper2_serverentity_shootat.h:37
//   0x01624C50  Sniper2_ServerEntity_ShootAt::HasClientEntities  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\locations\shootat\sniper2_serverentity_shootat.h:38
//   0x01624C90  Sniper2_ServerEntity_ShootAt::`scalar deleting destructor'  (no line entries)
//   0x0190F620  `dynamic atexit destructor for 'Sniper2_ServerEntity_ShootAt::s_xList''  (no line entries)
