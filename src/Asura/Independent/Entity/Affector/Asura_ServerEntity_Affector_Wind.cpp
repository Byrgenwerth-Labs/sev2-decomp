#include "Entity/Affector/Asura_ServerEntity_Affector_Wind.h"
#include "Affectors/Asura_Affector_Global.h"
#include "Affectors/Asura_Affector_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Affectors/Asura_Affector_Global_Directional.h"
































// data: 0x01BA29F8

Asura_Hashed_List<Asura_ServerEntity_Affector_Wind> Asura_ServerEntity_Affector_Wind::s_xList(2);















// match: 0x00DAADB0
// Asura_ServerEntity_Affector_Wind::Asura_ServerEntity_Affector_Wind
Asura_ServerEntity_Affector_Wind::Asura_ServerEntity_Affector_Wind(unsigned short usClassification, const unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
{
    m_iAffectorHandle = Asura_Affector_System::CreateGlobalAffector();

    s_xList.AddToList(this, true);
}









// match: 0x00DAAF30
// Asura_ServerEntity_Affector_Wind::~Asura_ServerEntity_Affector_Wind
Asura_ServerEntity_Affector_Wind::~Asura_ServerEntity_Affector_Wind()
{
    Asura_Affector_System::DestroyGlobalAffector(m_iAffectorHandle);

    s_xList.RemoveFromList(this);
}









// match: 0x00DAAFB0
// Asura_ServerEntity_Affector_Wind::MakeClientUpdateMessage
void Asura_ServerEntity_Affector_Wind::MakeClientUpdateMessage()
{
}













// match: 0x00DAAFF0
// Asura_ServerEntity_Affector_Wind::Create
Asura_Entity *Asura_ServerEntity_Affector_Wind::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_Affector_Wind(AsuraEntityClass_Affector_Wind, uGuid);
}








// match: 0x00DAB0A0
// Asura_ServerEntity_Affector_Wind::ReadFromChunkStream
void Asura_ServerEntity_Affector_Wind::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;


    xStream >> uVersion;

    if (uVersion > 1)
    {
        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }

    if (uVersion > 2)
    {
        ASURA_ASSERT(false, "Unexpected chunk version for global-affector entity.");
    }
    else
    {
        Asura_Affector_System::DestroyGlobalAffector(m_iAffectorHandle);
        m_iAffectorHandle = Asura_Affector_System::CreateGlobalAffector();

        if (m_iAffectorHandle == -1)
        {
            ASURA_ASSERT(false, "Failed to create global-affector for reading.");
        }
        else
        {
            Asura_Affector_Global *pxAffector = Asura_Affector_System::GetGlobalAffectorPointer(m_iAffectorHandle);

            pxAffector->ReadFromChunkStream(xStream);
        }
    }

    SetNeverUpdates(true);
}









// match: 0x00DAB280
// Asura_ServerEntity_Affector_Wind::WriteToChunkStream
void Asura_ServerEntity_Affector_Wind::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_Affector_Global *pxAffector = Asura_Affector_System::GetGlobalAffectorPointer(m_iAffectorHandle);

    xStream << 2u;

    Asura_Entity_Server::WriteToChunkStream(xStream);

    if (pxAffector == NULL)
    {
        ASURA_ASSERT(false, "Failed to find global-affector to write.");

        return;
    }
    pxAffector->WriteToChunkStream(xStream);

}









// match: 0x00DAB380
// Asura_ServerEntity_Affector_Wind::OnEntityActivate
void Asura_ServerEntity_Affector_Wind::OnEntityActivate()
{
    Asura_Entity_Server::OnEntityActivate();

    Asura_Affector_Global *pxAffector = Asura_Affector_System::GetGlobalAffectorPointer(m_iAffectorHandle);
    if (pxAffector == NULL)
    {
        ASURA_ASSERT(false, "Failed to find global-affector to activate.");
        return;
    }
    pxAffector->SetAsActive(true);
}









// match: 0x00DAB4C0
// Asura_ServerEntity_Affector_Wind::OnEntityDeactivate
void Asura_ServerEntity_Affector_Wind::OnEntityDeactivate()
{
    Asura_Entity_Server::OnEntityDeactivate();

    Asura_Affector_Global *pxAffector = Asura_Affector_System::GetGlobalAffectorPointer(m_iAffectorHandle);
    if (pxAffector == NULL)
    {
        ASURA_ASSERT(false, "Failed to find global-affector to deactivate.");
        return;
    }
    pxAffector->SetAsActive(false);
}









// match: 0x00DAB5A0
// Asura_ServerEntity_Affector_Wind::GetAffector
Asura_Affector_Global *Asura_ServerEntity_Affector_Wind::GetAffector()
{
    return Asura_Affector_System::GetGlobalAffectorPointer(m_iAffectorHandle);
}









// match: 0x00DAB600
// Asura_ServerEntity_Affector_Wind::GetAffector
const Asura_Affector_Global *Asura_ServerEntity_Affector_Wind::GetAffector() const
{
    return Asura_Affector_System::GetGlobalAffectorPointer(m_iAffectorHandle);
}
