#include "Entity/Affector/Asura_ServerEntity_Affector.h"
#include "Affectors/Asura_Affector.h"
#include "Affectors/Asura_Affector_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity_Classification.h"































// data: 0x01BA29D0

Asura_Hashed_List<Asura_ServerEntity_Affector> Asura_ServerEntity_Affector::s_xList(2);















// match: 0x00DA9C50
// Asura_ServerEntity_Affector::Asura_ServerEntity_Affector
Asura_ServerEntity_Affector::Asura_ServerEntity_Affector(unsigned short usClassification, const unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
{
    m_iAffectorHandle = Asura_Affector_System::CreateAffector();

    s_xList.AddToList(this, true);
}









// match: 0x00DA9DD0
// Asura_ServerEntity_Affector::~Asura_ServerEntity_Affector
Asura_ServerEntity_Affector::~Asura_ServerEntity_Affector()
{
    Asura_Affector_System::DestroyAffector(m_iAffectorHandle);

    s_xList.RemoveFromList(this);
}









// match: 0x00DA9E50
// Asura_ServerEntity_Affector::MakeClientUpdateMessage
void Asura_ServerEntity_Affector::MakeClientUpdateMessage()
{
}













// match: 0x00DA9E90
// Asura_ServerEntity_Affector::Create
Asura_Entity *Asura_ServerEntity_Affector::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_Affector(AsuraEntityClass_Affector, uGuid);
}








// match: 0x00DA9F40
// stop: CRC: bytes and referents exact; RTC-descriptor $LN labels one lower than the target's ($LN12..14 vs $LN13..15), source of the extra label not found
// Asura_ServerEntity_Affector::ReadFromChunkStream
void Asura_ServerEntity_Affector::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;


    xStream >> uVersion;
    if (uVersion > 2)
    {
        ASURA_ASSERT(false, "Unexpected chunk version for affector-entity.");
        return;
    }

    if (uVersion >= 2)
    {
        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }

    Asura_Affector_System::DestroyAffector(m_iAffectorHandle);
    m_iAffectorHandle = Asura_Affector_System::CreateAffector();

    if (m_iAffectorHandle == -1)
    {
        ASURA_ASSERT(false, "Failed to create affector for reading.");

        return;
    }
    {   Asura_Affector *pxAffector = Asura_Affector_System::GetAffectorPointer(m_iAffectorHandle);

        pxAffector->ReadFromChunkStream(xStream);
    }
}









// match: 0x00DAA110
// Asura_ServerEntity_Affector::WriteToChunkStream
void Asura_ServerEntity_Affector::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_Affector *pxAffector = Asura_Affector_System::GetAffectorPointer(m_iAffectorHandle);

    xStream << 2u;

    Asura_Entity_Server::WriteToChunkStream(xStream);

    if (pxAffector == NULL)
    {
        ASURA_ASSERT(false, "Failed to find affector to write.");

        return;
    }
    pxAffector->WriteToChunkStream(xStream);

}









// match: 0x00DAA210
// Asura_ServerEntity_Affector::OnEntityActivate
void Asura_ServerEntity_Affector::OnEntityActivate()
{
    Asura_Entity_Server::OnEntityActivate();

    Asura_Affector *pxAffector = Asura_Affector_System::GetAffectorPointer(m_iAffectorHandle);
    if (pxAffector == NULL)
    {
        ASURA_ASSERT(false, "Failed to find affector to activate.");
        return;
    }
    pxAffector->SetAsActive(true);
}









// match: 0x00DAA350
// Asura_ServerEntity_Affector::OnEntityDeactivate
void Asura_ServerEntity_Affector::OnEntityDeactivate()
{
    Asura_Entity_Server::OnEntityDeactivate();

    Asura_Affector *pxAffector = Asura_Affector_System::GetAffectorPointer(m_iAffectorHandle);
    if (pxAffector == NULL)
    {
        ASURA_ASSERT(false, "Failed to find affector to deactivate.");
        return;
    }
    pxAffector->SetAsActive(false);
}









// match: 0x00DAA430
// Asura_ServerEntity_Affector::GetAffector
Asura_Affector *Asura_ServerEntity_Affector::GetAffector()
{
    return Asura_Affector_System::GetAffectorPointer(m_iAffectorHandle);
}









// match: 0x00DAA490
// Asura_ServerEntity_Affector::GetAffector
const Asura_Affector *Asura_ServerEntity_Affector::GetAffector() const
{
    return Asura_Affector_System::GetAffectorPointer(m_iAffectorHandle);
}
