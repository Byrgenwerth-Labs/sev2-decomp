#include "Entity/FMVController/Asura_ServerEntity_FMVController.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/FMVController/Asura_ClientEntity_FMVController.h"
#include "Entity/FMVController/Asura_ServerEntity_FMVSpeaker.h"
#include "FMV/Asura_VideoToTexture.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"


















// data: 0x01BA615C
Asura_Hashed_List<Asura_ServerEntity_FMVController> Asura_ServerEntity_FMVController::s_xList(2, false);



// match: 0x00F380D0
Asura_ServerEntity_FMVController::Asura_ServerEntity_FMVController(unsigned short usClassification, unsigned int uGuid)
    : PARENT(usClassification, uGuid)
    , m_uFlags(0u)
    , m_fPlayedTime(-1.0f)
    , m_uMixerChannel(0u)
    , m_uMixerPreset(0u)
{
    s_xList.AddToList(this, true);
}




// match: 0x00F38220
Asura_ServerEntity_FMVController::~Asura_ServerEntity_FMVController()
{
    Asura_TemplateTree_ConstIterator<unsigned int, unsigned int, Asura_TemplateTree_FastCompareFunction31Bit> xIterator(m_xLinkedSpeakerGuids);
    while (!xIterator.Done()) {
        const unsigned int *puSpeakerGuid = xIterator.GetCurrent();
        if (puSpeakerGuid != NULL) {
            Asura_ServerEntity_FMVSpeaker *pxSpeaker = Asura_ServerEntity_FMVSpeaker::FindEntity(*puSpeakerGuid);
            if (pxSpeaker != NULL) {
                pxSpeaker->RemoveLinkedController(GetGuid());
            }
        }
        xIterator.Next();
    }

    s_xList.RemoveFromList(this);
}










// match: 0x00F383D0
Asura_Entity *Asura_ServerEntity_FMVController::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_FMVController(AsuraEntityClass_FMVController, uGuid);
}




// match: 0x00F38480
void Asura_ServerEntity_FMVController::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_FMVController *pxNew = new Asura_ServerEntity_FMVController(AsuraEntityClass_FMVController, uGuid);
    if (pxNew != NULL) {
        pxNew->ReadFromChunkStream(xStream);
    }
}




// match: 0x00F38550
// stop: relocation CRC 0x18CB4B81 vs 0xB31D98AD (data CRC and all instructions/referents identical; ucIgnore scope numbering)
void Asura_ServerEntity_FMVController::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);
    PARENT::WriteToChunkStream(xStream);

    xStream << m_uFlags;
    xStream << m_xFMVName;
    xStream << m_xLinkedSpeakerGuids.GetNumberOfNodes();

    Asura_TemplateTree_ConstIterator<unsigned int, unsigned int, Asura_TemplateTree_FastCompareFunction31Bit> xIterator(m_xLinkedSpeakerGuids);
    while (!xIterator.Done()) {
        const unsigned int *puSpeakerGuid = xIterator.GetCurrent();
        if (puSpeakerGuid != NULL) {
            Asura_ServerEntity_FMVSpeaker *pxSpeaker = Asura_ServerEntity_FMVSpeaker::FindEntity(*puSpeakerGuid);
            if (pxSpeaker != NULL) {
                xStream << *puSpeakerGuid;
            } else {
                xStream << static_cast<unsigned int>(ASURA_GUID_UNREGISTERED);

















                ASURA_ASSERTF(false, "FMV Controller linked to non-existent Speaker Guid [%u]", *puSpeakerGuid);
            }
        }
        xIterator.Next();
    }

    float fPlayedTime = -1.0f;
    Asura_ClientEntity_FMVController *pxClient = Asura_ClientEntity_FMVController::FindEntity(GetGuid());
    if (pxClient != NULL && pxClient->m_pxVideoRenderer != NULL) {
        fPlayedTime = pxClient->m_pxVideoRenderer->GetPlayedTimeInSeconds();
    }
    xStream << fPlayedTime;

    xStream << m_uMixerChannel;
    xStream << m_uMixerPreset;
}













// match: 0x00F38890
void Asura_ServerEntity_FMVController::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    PARENT::ReadFromChunkStream(xStream);








    ASURA_ASSERT((iVersion >= 0) && (iVersion <= CURRENT_CHUNK_VERSION), "Asura_ServerEntity_FMVController: Invalid chunk version");

    if (iVersion >= 0) {
        xStream >> m_uFlags;
        xStream >> m_xFMVName;

        if (iVersion >= 1) {
            unsigned int uTotalGuids;
            xStream >> uTotalGuids;
            for (unsigned int uGuidCount = 0u; uGuidCount < uTotalGuids; ++uGuidCount) {
                unsigned int uThisGuid;
                xStream >> uThisGuid;
                AddLinkedSpeaker(uThisGuid);
            }
        }

        if (iVersion >= 2) {
            xStream >> m_fPlayedTime;
        }

        if (iVersion >= 3) {
            xStream >> m_uMixerChannel;
            xStream >> m_uMixerPreset;
        }
    }
}













// match: 0x00F38AA0
// stop: relocation CRC 0x4F2D3E00 vs 0x441AB39A (data CRC and all instructions/referents identical; ucIgnore scope numbering)
bool Asura_ServerEntity_FMVController::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed()) {
        return true;
    }
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_FMV_CONTROLLER_PLAY:
            if (m_xFMVName.IsBlank()) {



                ASURA_ASSERT(false, "No FMV selected");
                return true;
            } else {
                Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
                return true;
            }
        case ASURA_MSG_FMV_CONTROLLER_STOP:
            Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
            return true;
        case ASURA_MSG_FMV_CONTROLLER_PLAY_COMPLETE:
            SendMessagesForEvent(13);
            return true;
        default:
            Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
            return PARENT::HandleMessage(pxMessage);
        }
    }
    return false;
}

















// match: 0x00F38C70
void Asura_ServerEntity_FMVController::AddLinkedSpeaker(unsigned int uGuid)
{
    if (uGuid == ASURA_GUID_UNREGISTERED) {
        return;
    }
    unsigned int *pxGuid = m_xLinkedSpeakerGuids.AddNode(uGuid);


    ASURA_ASSERTF(pxGuid, "Unable to add FMV Speaker Guid %u", uGuid);
    if (pxGuid != NULL) {
        *pxGuid = uGuid;
    }
}





// match: 0x00F38D70
void Asura_ServerEntity_FMVController::RemoveLinkedSpeaker(unsigned int uGuid)
{
    m_xLinkedSpeakerGuids.DeleteNode(uGuid);
}
