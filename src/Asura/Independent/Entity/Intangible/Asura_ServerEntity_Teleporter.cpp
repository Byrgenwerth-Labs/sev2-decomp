#include "Entity/Intangible/Asura_ServerEntity_Teleporter.h"
#include "Entity/Spawners/Asura_ServerEntity_TeleportDestination.h"
#include "Teleport/Asura_Teleport_Messages.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_TeleportEntity.h"
#include "Teleport/Asura_Teleport_System.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
































// data: 0x01BA2C40
Asura_Hashed_List<Asura_ServerEntity_Teleporter> Asura_ServerEntity_Teleporter::s_xList(4);















// match: 0x00DD0AA0
Asura_ServerEntity_Teleporter::Asura_ServerEntity_Teleporter(unsigned short usClassification, const unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , m_uFlags(0u)
    , m_fFadeOutDuration(0.25f)
    , m_fFadeInDuration(0.25f)
    , m_uFadeColour(0xFF000000)
{
    m_bPerformFade = 1;

    for (unsigned int u = 0u; u < 2u; u++) {

        m_auDestinationGuids[u] = 999u;
    }

    SetNeverUpdateClient();
    s_xList.AddToList(this, true);
}










// match: 0x00DD0CA0
Asura_ServerEntity_Teleporter::~Asura_ServerEntity_Teleporter()
{
    s_xList.RemoveFromList(this);
}














// match: 0x00DD0D10
Asura_Entity *Asura_ServerEntity_Teleporter::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_Teleporter(68, uGuid);
}










// match: 0x00DD0DC0
void Asura_ServerEntity_Teleporter::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uTELEPORT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Unexpected chunk-version for teleporter - aborting read.");
        return;
    }

    if (uVersion >= 1u) {

        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }

    Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
    xStream >> xBitfield;
    xStream >> m_fFadeOutDuration;
    xStream >> m_fFadeInDuration;
    xStream >> m_uFadeColour;




    unsigned int uNumDestinationGuids;
    xStream >> uNumDestinationGuids;

    for (unsigned int u = 0u; u < uNumDestinationGuids; u++) {

        if (u < 2u) {

            xStream >> m_auDestinationGuids[u];

        } else {

            unsigned int uDummy;
            xStream >> uDummy;
        }
    }

    for (unsigned int u = uNumDestinationGuids; u < 2u; u++) {

        m_auDestinationGuids[u] = 999u;
    }

    SetNeverUpdates(true);
}










// match: 0x00DD1050
void Asura_ServerEntity_Teleporter::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{


    xStream << uTELEPORT_CHUNK_VERSION;

    Asura_Entity_Server::WriteToChunkStream(xStream);


    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
    xBitfield.Add(m_bActive, 1u);
    xBitfield.Add(m_bPerformFade, 1u);
    xStream << xBitfield;
    xStream << m_fFadeOutDuration;
    xStream << m_fFadeInDuration;
    xStream << m_uFadeColour;




    const unsigned int uNumDestinationGuids = 2u;
    xStream << uNumDestinationGuids;
    for (unsigned int u = 0u; u < uNumDestinationGuids; u++) {

        xStream << m_auDestinationGuids[u];
    }
}










// match: 0x00DD11E0
bool Asura_ServerEntity_Teleporter::SetActive(const bool bActive)
{
    if (IsActive() == bActive) {

        return false;

    } else {

        m_bActive = bActive;
        return true;
    }
}










// match: 0x00DD12B0
bool Asura_ServerEntity_Teleporter::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {


    case ASURA_MSG_ACTIVATE:
        SetActive(true);
        return true;



    case ASURA_MSG_DEACTIVATE:
        SetActive(false);
        return true;



    case ASURA_MSGID_TELEPORT_ENTITY:
        if (IsActive()) {

            const Asura_Message_TeleportEntity *pxData = static_cast<const Asura_Message_TeleportEntity *>(pxMessage->GetData());

            if (pxData != NULL) {

                const unsigned int uGuidToTeleport = pxData->GetGuidToTeleport();
                const unsigned int uDestinationGuid = m_auDestinationGuids[0];


                Asura_Teleport_System::TeleportEntity(uGuidToTeleport, uDestinationGuid);
            }
        }
        return true;



    case ASURA_MSG_TRIGGER:
        if (IsActive()) {

            Asura_Message *pxTeleportMessage = Asura_Network::CreateMessage(ASURA_MSGID_BEGIN_PLAYER_TELEPORT, sizeof(Asura_Message_BeginPlayerTeleport), 0, NULL);


            if (pxTeleportMessage != NULL) {

                Asura_Message_BeginPlayerTeleport *pxData = static_cast<Asura_Message_BeginPlayerTeleport *>(pxTeleportMessage->GetData());

                if (pxData != NULL) {


                    pxData->Reset();

                    if (m_bPerformFade) {

                        pxData->SetFadeColour(m_uFadeColour);
                        pxData->SetFadeInDuration(m_fFadeInDuration);
                        pxData->SetFadeOutDuration(m_fFadeOutDuration);

                    } else {

                        pxData->SetFadeColour(0u);
                    }

                    for (unsigned int u = 0u; u < 2u; u++) {

                        const unsigned int uDestinationGuid = m_auDestinationGuids[u];
                        const Asura_ServerEntity_TeleportDestination *pxDestinationEntity = Asura_ServerEntity_TeleportDestination::FindEntity(uDestinationGuid);

                        if (pxDestinationEntity != NULL) {

                            const Asura_Vector_3 &xPosition = pxDestinationEntity->GetPosition();
                            const Asura_Quat &xOrientation = pxDestinationEntity->GetOrientation();


                            pxData->SetDestinationData(u, xPosition, xOrientation);
                        }
                    }
                }

                pxTeleportMessage->UseGuaranteedDelivery();
                Send(pxTeleportMessage, 8u);
            }
        }
        return true;


    default: break;
    }
    return Asura_Entity_Server::HandleMessage(pxMessage);


}
