#include "Entity/Spawners/Asura_ServerEntity_TeleportDestination.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"





























// data: 0x01BA34E0
Asura_Hashed_List<Asura_ServerEntity_TeleportDestination> Asura_ServerEntity_TeleportDestination::s_xList(4);















// match: 0x00E690F0
// Asura_ServerEntity_TeleportDestination::Asura_ServerEntity_TeleportDestination
Asura_ServerEntity_TeleportDestination::Asura_ServerEntity_TeleportDestination(unsigned short usClassification, const unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
{
    SetNeverUpdateClient();
    Asura_ServerEntity_TeleportDestination::s_xList.AddToList(this, true);
}









// match: 0x00E69290
// Asura_ServerEntity_TeleportDestination::~Asura_ServerEntity_TeleportDestination
Asura_ServerEntity_TeleportDestination::~Asura_ServerEntity_TeleportDestination()
{
    Asura_ServerEntity_TeleportDestination::s_xList.RemoveFromList(this);
}














// match: 0x00E69300
// Asura_ServerEntity_TeleportDestination::Create
Asura_Entity *Asura_ServerEntity_TeleportDestination::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_TeleportDestination(69, uGuid);
}









// match: 0x00E693B0
// Asura_ServerEntity_TeleportDestination::ReadFromChunkStream
void Asura_ServerEntity_TeleportDestination::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;


    xStream >> uVersion;

    if (uVersion > 1u) {

        ASURA_ASSERT(false, "Unexpected chunk version found for teleport destination.");
    }
    if (uVersion >= 1u) {

        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }
    xStream >> m_xPosition;
    xStream >> m_xOrientation;

    SetNeverUpdates(true);
}









// match: 0x00E69500
// Asura_ServerEntity_TeleportDestination::WriteToChunkStream
void Asura_ServerEntity_TeleportDestination::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << 1u;

    Asura_Entity_Server::WriteToChunkStream(xStream);

    xStream << m_xPosition;
    xStream << m_xOrientation;
}

// pdbx: functions the PDB places in Asura_ServerEntity_TeleportDestination.obj whose lines are in other files (or that have none):
//   0x00E69910  Asura_Hashed_List<Asura_ServerEntity_TeleportDestination>::Asura_Hashed_List<Asura_ServerEntity_TeleportDestination>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:69
//   0x00E69A70  Asura_Hashed_List<Asura_ServerEntity_TeleportDestination>::~Asura_Hashed_List<Asura_ServerEntity_TeleportDestination>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:84
//   0x00E69BD0  Asura_Hashed_List<Asura_ServerEntity_TeleportDestination>::Clear  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:100
//   0x00E69590  Asura_Hashed_List<Asura_ServerEntity_TeleportDestination>::AddToList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:121
//   0x00E697E0  Asura_Hashed_List<Asura_ServerEntity_TeleportDestination>::RemoveFromListIfPresent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:144
//   0x00E69720  Asura_Hashed_List<Asura_ServerEntity_TeleportDestination>::RemoveFromList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:186
//   0x00E691A0  Asura_ServerEntity_TeleportDestination::HasClientEntities  c:\sourcecode\asura_root\asura\independent\entity\spawners\asura_serverentity_teleportdestination.h:56
//   0x00E691E0  Asura_ServerEntity_TeleportDestination::CanBeSavedToChunk  c:\sourcecode\asura_root\asura\independent\entity\spawners\asura_serverentity_teleportdestination.h:58
//   0x00E69220  Asura_ServerEntity_TeleportDestination::`scalar deleting destructor'  (no line entries)
//   0x018FD910  `dynamic atexit destructor for 'Asura_ServerEntity_TeleportDestination::s_xList''  (no line entries)
