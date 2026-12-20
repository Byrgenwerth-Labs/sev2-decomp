#include "Entity/FMVController/Asura_ClientEntity_FMVController.h"
#include "Entity/FMVController/Asura_ServerEntity_FMVController.h"
#include "Entity/FMVController/Asura_ClientEntity_FMVSpeaker.h"
#include "Entity/FMVController/Asura_FMVController_Messages.h"
#include "FMV/Asura_VideoToTexture.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"




















// data: 0x01BA6114
Asura_Hashed_List<Asura_ClientEntity_FMVController> Asura_ClientEntity_FMVController::s_xList(2);







// match: 0x00F35100
// stop: VC9 -ZI temp layout ($T swap [ebp-0xd4] vs [ebp-0xe0], 5 bytes differ, same relocations)
Asura_ClientEntity_FMVController::Asura_ClientEntity_FMVController(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid)
    , Asura_ClientEntity_Activatable(usClassification, uGuid)
    , m_uFlags(0u)
    , m_bTriggered(false)
{
    m_fPlayedTime = -1.0f;
    m_uMixerChannel = 0u;
    m_uMixerPreset = 0u;
    m_pxVideoRenderer = new Asura_VideoToTexture;
    ASURA_ASSERT(m_pxVideoRenderer, "Asura_ClientEntity_FMVController::m_pxVideoRenderer is NULL!");
    m_xLinkedSpeakerGuids.Clear();
    Asura_Entity_Client::AddToUpdateableClientList(this);
    s_xList.AddToList(this, true);
}

// match: 0x00F35350
Asura_ClientEntity_FMVController::~Asura_ClientEntity_FMVController()
{
    Destroy();
    s_xList.RemoveFromList(this);
}

// match: 0x00F35430
void Asura_ClientEntity_FMVController::Destroy()
{
    m_xLinkedSpeakerGuids.Clear();
    DestroyFMVPlayer();
    m_bTriggered = false;
}

// match: 0x00F354A0
void Asura_ClientEntity_FMVController::DestroyFMVPlayer()
{
    if (m_pxVideoRenderer != NULL) {
        m_pxVideoRenderer->Destroy(false);
        m_pxVideoRenderer = NULL;
    }
}






















// match: 0x00F35510
void Asura_ClientEntity_FMVController::RecreateFMVPlayer()
{
    if (m_pxVideoRenderer == NULL) {

        m_pxVideoRenderer = new Asura_VideoToTexture;
        ASURA_ASSERT(m_pxVideoRenderer, "Asura_ClientEntity_FMVController::m_pxVideoRenderer is NULL!");
        m_pxVideoRenderer->SetPlayFlags(static_cast<Asura_VideoToTexture::ASURA_FMV_FLAGS>(m_uFlags));
        m_pxVideoRenderer->SetMixerChannel(m_uMixerChannel);
        m_pxVideoRenderer->SetMixerPreset(m_uMixerPreset);
        PostCreateInitialise();
    }
}





// match: 0x00F357A0
Asura_Entity *Asura_ClientEntity_FMVController::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ClientEntity_FMVController *pxNew = new Asura_ClientEntity_FMVController(86, uGuid);
    if (pxNew != NULL) {
        pxNew->ReadFromChunkStream(xStream);
        return pxNew;
    }
    return NULL;
}







// match: 0x00F358D0
void Asura_ClientEntity_FMVController::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    Asura_ClientEntity_Activatable::ReadFromChunkStream(xStream);








    ASURA_ASSERT((iVersion>=0) && (iVersion <= Asura_ServerEntity_FMVController::CURRENT_CHUNK_VERSION), "Asura_ClientEntity_FMVController: Invalid chunk version");
    if (iVersion >= 0) {
        xStream >> m_uFlags;
        xStream >> m_xFMVName;
        if (iVersion >= 1) {
            unsigned int uTotalGuids;
            xStream >> uTotalGuids;
            for (unsigned int uGuidCount = 0u; uGuidCount < uTotalGuids; uGuidCount++) {
                unsigned int uThisGuid;
                xStream >> uThisGuid;
                m_xLinkedSpeakerGuids.Push_Back(uThisGuid);
            }
        }
        if (iVersion >= 2) {
            xStream >> m_fPlayedTime;
            if (m_fPlayedTime > 0.0f) {
                m_bTriggered = true;
            }
        }
        if (iVersion >= 3) {
            xStream >> m_uMixerChannel;
            xStream >> m_uMixerPreset;
            m_pxVideoRenderer->SetMixerChannel(m_uMixerChannel);
            m_pxVideoRenderer->SetMixerPreset(m_uMixerPreset);
        }
        m_pxVideoRenderer->SetPlayFlags(static_cast<Asura_VideoToTexture::ASURA_FMV_FLAGS>(m_uFlags));
    }
}

























// match: 0x00F35B50
// stop: byte-exact (389/389 bytes); relocation CRC differs (ours 0x3D4E3BBC vs 0x8216CA82)
void Asura_ClientEntity_FMVController::PostCreateInitialise()
{
    for (Asura_LinkList_ConstIt<unsigned int> xIt(m_xLinkedSpeakerGuids); !xIt.Done(); xIt.Next()) {
        unsigned int uGuid = *xIt.GetCurrent();
        Asura_ClientEntity_FMVSpeaker *pxSpeaker = Asura_ClientEntity_FMVSpeaker::FindEntity(uGuid);
        if (pxSpeaker != NULL) {
            Asura_VideoToTexture::SpeakerProperty xSpeakerProperty;
            xSpeakerProperty.m_fInnerRange = pxSpeaker->m_fInnerRange;
            xSpeakerProperty.m_fOuterRange = pxSpeaker->m_fOuterRange;
            xSpeakerProperty.m_xPosition = pxSpeaker->m_xPosition;
            m_pxVideoRenderer->CreateSpeaker(xSpeakerProperty);
        } else {







            ASURA_ASSERTF(false, "FMV Speaker doesn't exist (yet) [%d]", uGuid);
        }
    }
    Asura_Entity_Client::PostCreateInitialise();
}




// match: 0x00F35E00
// stop: byte-exact (604/604 bytes); relocation CRC differs (ours 0x8D34AB21 vs 0x9F503E5F)
bool Asura_ClientEntity_FMVController::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed()) {
        return true;
    }
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case 153:
            if (!m_bTriggered) {
                ProcessCreateMessage(static_cast<const Asura_Message_FMVController_ClientCreate *>(pxMessage->GetData()), pxMessage->GetSentTime());
            }
            return true;
        case ASURA_MSG_TRIGGER:
        case ASURA_MSG_FMV_CONTROLLER_PLAY:
            RecreateFMVPlayer();
            m_bTriggered = true;
            return true;
        case ASURA_MSG_UNTRIGGER:
        case ASURA_MSG_FMV_CONTROLLER_STOP:
            SendFMVCompleteMessage();
            DestroyFMVPlayer();
            m_bTriggered = false;
            return true;
        case ASURA_MSG_FMV_CONTROLLER_PLAY_COMPLETE:


















            ASURA_ASSERT(false, "FMV Controller client receiving a server message!");
            return true;
        }
        return Asura_ClientEntity_Activatable::HandleMessage(pxMessage);
    }
    return false;
}

// match: 0x00F36100
void Asura_ClientEntity_FMVController::ProcessCreateMessage(const Asura_Message_FMVController_ClientCreate *pxData, float fTime)
{

    m_xFMVName = pxData->m_szFMVName;
    m_uFlags = pxData->m_uFlags;
    m_fPlayedTime = pxData->m_fPlayedTime;
}

// match: 0x00F36180
void Asura_ClientEntity_FMVController::OnDestruction()
{
    Asura_ClientEntity_Activatable::OnDestruction();
}

// match: 0x00F361D0
void Asura_ClientEntity_FMVController::SendFMVCompleteMessage()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_FMV_CONTROLLER_PLAY_COMPLETE, 0u, 0, NULL);
    pxMessage->From = GetGuid();
    pxMessage->To = GetGuid();
    Asura_Network::Send(pxMessage, true, true);
}
















// match: 0x00F36290
// stop: 456/457 bytes exact; 1-byte jump-chain target at +0x127 (switch break target)
void Asura_ClientEntity_FMVController::Update()
{
    if (IsDestroyed()) {
        return;
    }
    if (m_pxVideoRenderer != NULL && m_bTriggered) {
        switch (m_pxVideoRenderer->GetPlayerState()) {
        case Asura_VideoToTexture::PLAYER_STATE_INITIALISED:
            {
                int iTex = Asura_Texture_Management::GetTextureIndex("/FMV_Output.bmp");
                if (iTex == -1) {










                    ASURA_ASSERTF(false, "/FMV_Output.bmp doesn't exist in texture library. Aborting \"%s\" playback.", m_xFMVName.GetString());
                    Destroy();
                } else {
                    bool bRet = m_pxVideoRenderer->Open(m_xFMVName.GetString(), iTex, 0);
                    if (bRet) {
                        if (m_fPlayedTime > 0.0f) {
                            m_pxVideoRenderer->SetPlayPosition(m_fPlayedTime);
                        }
                        m_pxVideoRenderer->Play();
                    }
                }
            }
            break;
        case Asura_VideoToTexture::PLAYER_STATE_COMPLETE:
        case Asura_VideoToTexture::PLAYER_STATE_ERROR:
            SendFMVCompleteMessage();
            DestroyFMVPlayer();
            m_bTriggered = false;
            break;
        }
    }
    Asura_Entity::Update();
}
