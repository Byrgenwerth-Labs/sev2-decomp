#include "Entity/Triggers/EffectVolume/Asura_ServerEntity_EffectVolume.h"
#include "Entity/Triggers/EffectVolume/Asura_EffectVolume_Effect.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Entity/Asura_Entity_Classification.h"

// data: 0x0195A370
const unsigned int Asura_ServerEntity_EffectVolume::s_uChunkVersion = 1;





















// data: 0x01BA465C
Asura_Hashed_List<Asura_ServerEntity_EffectVolume> Asura_ServerEntity_EffectVolume::s_xList(4);

// match: 0x00E99550
Asura_ServerEntity_EffectVolume::Asura_ServerEntity_EffectVolume(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
{
    s_xList.AddToList(this, true);
    SetNeverUpdateClient();
}

// match: 0x00E996E0
Asura_ServerEntity_EffectVolume::~Asura_ServerEntity_EffectVolume()
{
    s_xList.RemoveFromList(this);
}

// match: 0x00E99760
Asura_Entity *Asura_ServerEntity_EffectVolume::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_EffectVolume(AsuraEntityClass_EffectVolume, uGuid);
}

// match: 0x00E99810
void Asura_ServerEntity_EffectVolume::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    Asura_Chunk_Memory_Stream &xStream = Asura_Entity_Server::AcquireCreateStream();
    WriteToClientCreateStream(xStream);
    unsigned int uSize = xStream.GetPosition();
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_CLIENTCREATE, uSize, GetClassification(), xStream.GetStartAddress());
    if (pxMessage != NULL) {
        pxMessage->SetToGuid(2);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed) {
            pxMessage->UseGuaranteedDelivery();
        }
        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
}








// match: 0x00E99920
void Asura_ServerEntity_EffectVolume::CreateFromChunkStream(const unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_EffectVolume *pxTT = new Asura_ServerEntity_EffectVolume(AsuraEntityClass_EffectVolume, uGuid);
    ASURA_ASSERT(pxTT, "Failed to allocate memory for new ServerEntity_EffectVolume object.");
    if (pxTT != NULL) {
        pxTT->ReadFromChunkStream(xStream);
    }
}



// match: 0x00E99A50
void Asura_ServerEntity_EffectVolume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > s_uChunkVersion) {



        ASURA_ASSERTF(false, "Unknown chunk version %d for Server EffectVolume entity", uVersion);
        return;
    }
    Asura_Entity_Server::ReadFromChunkStream(xStream);
    m_xData.ReadFromChunkStream(xStream);
    SetNeverUpdates(true);
}

// match: 0x00E99BA0
void Asura_ServerEntity_EffectVolume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    Asura_Entity_Server::WriteToChunkStream(xStream);
    m_xData.WriteToChunkStream(xStream);
}

// match: 0x00E99C20
void Asura_ServerEntity_EffectVolume::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    m_xData.WriteToChunkStream(xStream);
}










// match: 0x00E99C80
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_EffectVolume_Effect *Asura_ServerEntity_EffectVolume::AddEffect(int iEffectType)
{
    Asura_EffectVolume_Effect *pxNewEffect = NULL;
    switch (iEffectType) {



    case ASURA_EFFECTVOLUME_EFFECT_FOG: {
        pxNewEffect = new Asura_EffectVolume_Effect_Fog;
        break;
    }



    case ASURA_EFFECTVOLUME_EFFECT_FSFX: {
        pxNewEffect = new Asura_EffectVolume_Effect_FSFX;
        break;
    }




    case ASURA_EFFECTVOLUME_EFFECT_HDRBLOOM: {
        pxNewEffect = new Asura_EffectVolume_Effect_HDRBloom;
        break;
    }




    case ASURA_EFFECTVOLUME_EFFECT_WEATHER: {
        pxNewEffect = new Asura_EffectVolume_Effect_Weather;
        break;
    }


    case ASURA_EFFECTVOLUME_EFFECT_SHELTER: {
        pxNewEffect = new Asura_EffectVolume_Effect_Shelter;
        break;
    }


    case ASURA_EFFECTVOLUME_EFFECT_PFX: {
        pxNewEffect = new Asura_EffectVolume_Effect_PFX;
        break;
    }



    default: {
        ASURA_ASSERT(false, "Unknown type of effect to add in Asura_ServerEntity_EffectVolume::AddEffect.");
        break;
    }
    }
    if (pxNewEffect != NULL) {
        m_xData.AddNewEffect(pxNewEffect);
    }
    return pxNewEffect;
}

// match: 0x00E9A060
void Asura_ServerEntity_EffectVolume::RemoveEffect(unsigned int uNumOfEffectToRemove)
{
    m_xData.RemoveEffect(uNumOfEffectToRemove);
}

// match: 0x00E9A0C0
Asura_EffectVolume_Effect *Asura_ServerEntity_EffectVolume::GetEffect(unsigned int uNumOfEffectToGet)
{
    return m_xData.GetEffect(uNumOfEffectToGet);
}

// match: 0x00E9A120
unsigned int Asura_ServerEntity_EffectVolume::GetNumOfEffects()
{
    return m_xData.GetNumOfEffects();
}
