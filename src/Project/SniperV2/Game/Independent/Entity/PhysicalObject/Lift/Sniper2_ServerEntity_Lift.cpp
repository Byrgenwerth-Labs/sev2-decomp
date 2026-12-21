#include "Entity/PhysicalObject/Lift/Sniper2_ServerEntity_Lift.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Network/Asura_Guid.h"




























// data: 0x01E64560
Asura_Hashed_List<Sniper2_ServerEntity_Lift> Sniper2_ServerEntity_Lift::s_xList(4, false);

// match: 0x01591CE0
Sniper2_ServerEntity_Lift::Sniper2_ServerEntity_Lift(unsigned short usClassification, unsigned int uGUID)
    : Asura_Entity_Server(usClassification, uGUID)
    , Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED)
    , PARENT_ASURA(usClassification)
    , PARENT(usClassification, uGUID)
{
    s_xList.AddToList(this, true);


}

// match: 0x01591EB0
Sniper2_ServerEntity_Lift::~Sniper2_ServerEntity_Lift()
{
    s_xList.RemoveFromList(this);
}

// match: 0x01591FC0
bool Sniper2_ServerEntity_Lift::HandleMessage(const Asura_Message *pxMsg)
{
    return PARENT_ASURA::HandleMessage(pxMsg) || PARENT::HandleMessage(pxMsg);
}

// match: 0x01592070
void Sniper2_ServerEntity_Lift::Update()
{
    PARENT_ASURA::Update();
    PARENT::Update();
}

// match: 0x015920E0
void Sniper2_ServerEntity_Lift::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= ChunkData::CURRENT_VERSION, "Unsupported chunk version");

    PARENT_ASURA::ReadFromChunkStream(xStream);
    PARENT::ReadFromChunkStream(xStream);


}

// match: 0x01592200
void Sniper2_ServerEntity_Lift::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<unsigned int>(ChunkData::CURRENT_VERSION);

    PARENT_ASURA::WriteToChunkStream(xStream);
    PARENT::WriteToChunkStream(xStream);


}
// match: 0x01592290
void Sniper2_ServerEntity_Lift::MakeClientUpdateMessage()
{
    PARENT_ASURA::MakeClientUpdateMessage();
}
