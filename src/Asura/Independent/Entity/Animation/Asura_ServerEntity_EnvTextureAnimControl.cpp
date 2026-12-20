#include "Entity/Animation/Asura_ServerEntity_EnvTextureAnimControl.h"
#include "Animation/Asura_TextureAnimation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/StaticMessages/TextureAnimation/Asura_Message_TextureAnimation.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

#define ASURA_SERVERENTITY_ENVTEXTUREANIMCONTROL_VERSION_NUMBER 1

















// match: 0x00DABF20
Asura_ServerEntity_EnvTextureAnimControl::Asura_ServerEntity_EnvTextureAnimControl(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid), m_uAnimHash(0), m_uSequence(0)
{ m_fSpeed = 1.0f; SetAlwaysUpdateClient(false); }


// match: 0x00DAC110
Asura_Entity *Asura_ServerEntity_EnvTextureAnimControl::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_EnvTextureAnimControl(AsuraEntityClass_EnvTextureAnimControl, uGuid);
}
// match: 0x00DAC1C0
void Asura_ServerEntity_EnvTextureAnimControl::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    int iVersion = ASURA_SERVERENTITY_ENVTEXTUREANIMCONTROL_VERSION_NUMBER;
    xStream << iVersion;
    Asura_Entity_Server::WriteToChunkStream(xStream);
    xStream << m_uAnimHash;
    xStream << m_uSequence;
    xStream << m_fSpeed;
}





// match: 0x00DAC270
void Asura_ServerEntity_EnvTextureAnimControl::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    int iVersion = 0;
    xStream >> iVersion;
    ASURA_ASSERT(iVersion>=0 && iVersion <= ASURA_SERVERENTITY_ENVTEXTUREANIMCONTROL_VERSION_NUMBER, "Unknown chunk version");
    if (iVersion >= 1) {
        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }

    xStream >> m_uAnimHash;
    xStream >> m_uSequence;
    xStream >> m_fSpeed;

    SetNeverUpdates(true);
}




// match: 0x00DAC3D0
bool Asura_ServerEntity_EnvTextureAnimControl::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL)
        return false;

    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_TEXTUREANIMATION:
        {
            const Asura_Message_TextureAnimation *pxData = static_cast<const Asura_Message_TextureAnimation *>(pxMessage->GetData());

            ASURA_ASSERT(pxMessage->GetDataSize() == sizeof(Asura_Message_TextureAnimation), "serious error. data size has changed");

            ASURA_ASSERTF(m_uAnimHash, "Texture Animation Controller %d is recieving messages, but doesn't have a texture anim assigned to it.", GetGuid());
            if (pxData->GetChangeSequence()) {
                m_uSequence = pxData->GetSequence();
            }
            if (pxData->GetChangeSpeed()) {
                m_fSpeed = pxData->GetSpeed();
            }
            MakeClientUpdateMessage();
            return true;
        }
    }

    return Asura_Entity_Server::HandleMessage(pxMessage);
}














// match: 0x00DAC6D0
void Asura_ServerEntity_EnvTextureAnimControl::MakeClientUpdateMessage()
{
    if (m_uAnimHash == 0) {
        return;
    }

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ENVTEXTUREANIMATION, sizeof(Asura_Message_EnvironmentTextureAnimation), 0, NULL);
    Asura_Message_EnvironmentTextureAnimation *pxData = static_cast<Asura_Message_EnvironmentTextureAnimation *>(pxMessage->GetData());
    pxData->m_uAnimHash = m_uAnimHash;
    pxData->m_sSpeed = static_cast<short>(Asura_Maths::FloatToInt(m_fSpeed * 100.0f));
    pxData->m_ucSequence = static_cast<unsigned char>(m_uSequence);

    pxMessage->To = 8;
    pxMessage->From = GetGuid();

    Asura_Network::Send(pxMessage, true, true);
}




// match: 0x00DAC850
void Asura_ServerEntity_EnvTextureAnimControl::PostLoadInitialise()
{
    Asura_Entity_Server::PostLoadInitialise();
    MakeClientUpdateMessage();
}
