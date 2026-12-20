#include "Entity/Triggers/EffectVolume/Asura_ClientEntity_EffectVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Entity/Asura_Entity_Classification.h"















// data: 0x01BA4610
Asura_Hashed_List<Asura_ClientEntity_EffectVolume> Asura_ClientEntity_EffectVolume::s_xList(4);

// match: 0x00E948B0
Asura_ClientEntity_EffectVolume::Asura_ClientEntity_EffectVolume(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid)
    , Asura_Entity_Client(usClassification, uGuid)
{
    s_xList.AddToList(this, true);
}


// match: 0x00E949C0
Asura_ClientEntity_EffectVolume::~Asura_ClientEntity_EffectVolume()
{
    s_xList.RemoveFromList(this);
}
// match: 0x00E94A80
Asura_Entity *Asura_ClientEntity_EffectVolume::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL) {
        return NULL;
    }

    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {
        return NULL;
    }

    Asura_ClientEntity_EffectVolume *pxEffect = new Asura_ClientEntity_EffectVolume(AsuraEntityClass_EffectVolume, pxMessage->GetFromGuid());
    if (pxEffect != NULL) {
        pxEffect->HandleMessage(pxMessage);
    }

    return pxEffect;
}



// match: 0x00E94CB0
bool Asura_ClientEntity_EffectVolume::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_CLIENTCREATE:
    {
        Asura_Chunk_Memory_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
        ReadFromClientCreateStream(xStream);



        const int iBytesRemaining = xStream.GetMemorySize() - xStream.GetPosition();
        ASURA_ASSERTF(!iBytesRemaining, "Failed to read all data in client creation chunk for entity %d, %d bytes unread, this is bad, call a coder", GetGuid(), iBytesRemaining);
        return true;
    }
    }

    return Asura_Entity::HandleMessage(pxMessage);
}

// match: 0x00E94E90
void Asura_ClientEntity_EffectVolume::ReadFromClientCreateStream(Asura_Chunk_Stream &xStream)
{
    m_xData.ReadFromChunkStream(xStream);
}
