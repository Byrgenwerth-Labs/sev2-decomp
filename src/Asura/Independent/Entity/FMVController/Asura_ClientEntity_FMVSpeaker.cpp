#include "Entity/FMVController/Asura_ClientEntity_FMVSpeaker.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"




















// data: 0x01BA6138
Asura_Hashed_List<Asura_ClientEntity_FMVSpeaker> Asura_ClientEntity_FMVSpeaker::s_xList(2);





// match: 0x00F37140
// Asura_ClientEntity_FMVSpeaker::Asura_ClientEntity_FMVSpeaker
Asura_ClientEntity_FMVSpeaker::Asura_ClientEntity_FMVSpeaker(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid)
    , Asura_ClientEntity_ActivatableWithPosition(usClassification, uGuid)
    , m_fInnerRange(0.0f)
    , m_fOuterRange(0.0f)
{
    Asura_Entity_Client::AddToUpdateableClientList(this);
    s_xList.AddToList(this, true);
}

// match: 0x00F37280
// Asura_ClientEntity_FMVSpeaker::~Asura_ClientEntity_FMVSpeaker
Asura_ClientEntity_FMVSpeaker::~Asura_ClientEntity_FMVSpeaker()
{
    s_xList.RemoveFromList(this);
}



// match: 0x00F37330
Asura_Entity *Asura_ClientEntity_FMVSpeaker::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ClientEntity_FMVSpeaker *pxNew = new Asura_ClientEntity_FMVSpeaker(AsuraEntityClass_FMVSpeaker, uGuid);
    if (pxNew != NULL) {
        pxNew->ReadFromChunkStream(xStream);
        return pxNew;
    }
    return NULL;
}






// match: 0x00F37460
// Asura_ClientEntity_FMVSpeaker::ReadFromChunkStream
void Asura_ClientEntity_FMVSpeaker::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    PARENT::ReadFromChunkStream(xStream);







    ASURA_ASSERT(iVersion>=0 && iVersion <= CURRENT_CHUNK_VERSION, "Asura_ClientEntity_FMVSpeaker: Invalid chunk version");
    if (iVersion >= 0) {
        xStream >> m_fInnerRange;
        xStream >> m_fOuterRange;
    }
}






// match: 0x00F375A0
// Asura_ClientEntity_FMVSpeaker::HandleMessage
bool Asura_ClientEntity_FMVSpeaker::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed()) {
        return true;
    }
    if (pxMessage != NULL) {
        return Asura_ClientEntity_Activatable::HandleMessage(pxMessage);
    }
    return false;
}






// match: 0x00F37630
// Asura_ClientEntity_FMVSpeaker::OnDestruction
void Asura_ClientEntity_FMVSpeaker::OnDestruction()
{
    Asura_ClientEntity_Activatable::OnDestruction();
}
