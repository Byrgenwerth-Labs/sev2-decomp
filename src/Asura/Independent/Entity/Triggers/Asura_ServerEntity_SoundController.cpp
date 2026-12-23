#include "Entity/Triggers/Asura_ServerEntity_SoundController.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Sound/Asura_Phonon.h"

































// data: 0x01BA4550
Asura_Hashed_List<Asura_ServerEntity_SoundController> Asura_ServerEntity_SoundController::s_xList(5, false);


// match: 0x00E89650
Asura_ServerEntity_SoundController::Asura_ServerEntity_SoundController(unsigned short usClassification, unsigned int uGuid, unsigned int uPhononGuid, bool bInitiallyActive)

    : Asura_ServerEntity_Activatable(usClassification, uGuid) {
    m_uPhononGuid = uPhononGuid;
    SetStartsActive(bInitiallyActive);

    s_xList.AddToList(this, true);
}

// match: 0x00E89830
Asura_ServerEntity_SoundController::Asura_ServerEntity_SoundController(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Activatable(usClassification, uGuid) {
    m_uPhononGuid = 999u;

    s_xList.AddToList(this, true);
}
// match: 0x00E898C0
Asura_ServerEntity_SoundController::~Asura_ServerEntity_SoundController()
{
    s_xList.RemoveFromList(this);
}
// match: 0x00E89930
Asura_Entity *Asura_ServerEntity_SoundController::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_SoundController(AsuraEntityClass_SoundController, uGuid);
}
// match: 0x00E899E0
void Asura_ServerEntity_SoundController::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_SoundController *pxEntity = new Asura_ServerEntity_SoundController(AsuraEntityClass_SoundController, uGuid);
    pxEntity->ReadFromChunkStream(xStream);
}

// match: 0x00E89AB0
void Asura_ServerEntity_SoundController::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);


    int iVersion;
    xStream >> iVersion;
    ASURA_ASSERT(iVersion <= ASURA_SERVERENTITY_SOUNDCONTROLLER_VERSION_NUMBER, "unknown sound controller version number");


    xStream >> m_uPhononGuid;




    if (iVersion >= 1) {


        xStream.Skip(sizeof(Asura_Vector_3));
    }

    SetNeverUpdates(true);
}
// match: 0x00E89C00
void Asura_ServerEntity_SoundController::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{







    Asura_ServerEntity_Activatable::WriteToChunkStream(xStream);


    Asura_Vector_3 xPosition;
    Asura_Phonon *pxPhonon = Asura_Phonon_System::GetPhonon(m_uPhononGuid);
    if (pxPhonon != NULL) {



















        xPosition = pxPhonon->GetPosition();










    } else {

        xPosition.Zero();
    }



    int iVersion = ASURA_SERVERENTITY_SOUNDCONTROLLER_VERSION_NUMBER;
    xStream << iVersion;
    xStream << m_uPhononGuid;
    xStream << xPosition;
}


// match: 0x00E89D80
bool Asura_ServerEntity_SoundController::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed()) return true;

    if (pxMessage != NULL) {

        switch (pxMessage->GetMsgID()) {

        default:

            return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);







        case ASURA_MSG_ACTIVATE:

            OnActivation();
            SetEntityActive(true);
            return true;


        case ASURA_MSG_DEACTIVATE:

            OnDeactivation();
            SetEntityActive(false);
            return true;






        case ASURA_MSG_TRIGGER:

            if (!IsActive()) {

                SetEntityActive(true);
            }
            OnTrigger();
            SetNeverUpdates(true);
            return true;
        }
    }

    return false;
}


// match: 0x00E89EF0
void Asura_ServerEntity_SoundController::OnActivation()

{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ACTIVATE, 0u, 0, NULL);
    Send(pxMessage, 2u);
}
// match: 0x00E89F60
void Asura_ServerEntity_SoundController::OnDeactivation()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_DEACTIVATE, 0u, 0, NULL);
    Send(pxMessage, 2u);
}
// match: 0x00E89FD0
void Asura_ServerEntity_SoundController::OnTrigger()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_TRIGGER, 0u, 0, NULL);
    Send(pxMessage, 2u);
}





// match: 0x00E8A040
Asura_ServerEntity_SoundController *Asura_ServerEntity_SoundController::GetControllerFromPhonon(unsigned int uPhononGuid)
{
    for (Asura_Hashed_List_It<Asura_ServerEntity_SoundController> xIterator(&s_xList, true); !xIterator.Done(); xIterator.Next()) {

        Asura_ServerEntity_SoundController *pxSoundController = xIterator.GetCurrent();
        if (pxSoundController->m_uPhononGuid == uPhononGuid) {

            return pxSoundController;
        }
    }
    return NULL;
}
