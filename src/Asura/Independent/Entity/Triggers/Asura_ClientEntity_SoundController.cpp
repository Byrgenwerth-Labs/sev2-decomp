#include "Entity/Triggers/Asura_ClientEntity_SoundController.h"
#include "Entity/Triggers/Asura_ServerEntity_SoundController.h"
#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"
#include "Entity/Asura_Entity_System.h"
#include "Network/Asura_Message.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Sound/Asura_Phonon.h"






















// data: 0x01BA3594
Asura_Hashed_List<Asura_ClientEntity_SoundController> Asura_ClientEntity_SoundController::s_xList(4, false);

// match: 0x00E73140
// Asura_ClientEntity_SoundController::CreateFromChunkStream
Asura_Entity *Asura_ClientEntity_SoundController::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_Entity_System::SetNextClientGuid(uGuid);
    return new Asura_ClientEntity_SoundController(14, xStream);
}
// match: 0x00E73290
// Asura_ClientEntity_SoundController::Asura_ClientEntity_SoundController
Asura_ClientEntity_SoundController::Asura_ClientEntity_SoundController(unsigned short usClassification, unsigned int uGuid, unsigned int uPhononGuid, bool bInitiallyActive)
    : Asura_Entity(usClassification, uGuid)
    , Asura_Entity_Client(usClassification, uGuid)
    , m_uPhononGuid(uPhononGuid)
{
    if (bInitiallyActive)
    {
        ProcessActivationMessage();
    }
    else
    {
        ProcessDeactivationMessage();
    }

    s_xList.AddToList(this, true);
}



// match: 0x00E733C0
// Asura_ClientEntity_SoundController::Asura_ClientEntity_SoundController
Asura_ClientEntity_SoundController::Asura_ClientEntity_SoundController(unsigned short usClassification, Asura_Chunk_Stream &xStream)
    : Asura_Entity(usClassification, 999u)
    , Asura_Entity_Client(usClassification, 999u)
{
    Asura_Entity::Status xInitialStatus(false, false);
    Asura_ServerEntity_Activatable::ParseChunkStream(xStream, xInitialStatus, NULL, NULL);

    int iVersion;
    xStream >> iVersion;


    ASURA_ASSERT(iVersion <= ASURA_SERVERENTITY_SOUNDCONTROLLER_VERSION_NUMBER, "unknown sound controller version number");

    xStream >> m_uPhononGuid;

    Asura_Vector_3 xPosition;
    if (iVersion >= 1)
    {
        xStream >> xPosition;
    }

    if (iVersion >= 1)
    {
        SetPosition(xPosition);
    }

    if (xInitialStatus.IsActive())
    {
        ProcessActivationMessage();
    }
    else
    {
        ProcessDeactivationMessage();
    }

    s_xList.AddToList(this, true);
}

















// match: 0x00E73650
// Asura_ClientEntity_SoundController::~Asura_ClientEntity_SoundController
Asura_ClientEntity_SoundController::~Asura_ClientEntity_SoundController()
{
    s_xList.RemoveFromList(this);
}
// match: 0x00E73700
// Asura_ClientEntity_SoundController::HandleMessage
bool Asura_ClientEntity_SoundController::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID())
    {
    case 3:
        ProcessActivationMessage();
        return true;
    case 4:
        ProcessDeactivationMessage();
        return true;
    case 5:
        ProcessTriggerMessage();
        return true;
    default:
        return Asura_Entity_Client::HandleMessage(pxMessage);
    }
}
// match: 0x00E737E0
// Asura_ClientEntity_SoundController::ProcessActivationMessage
void Asura_ClientEntity_SoundController::ProcessActivationMessage()
{
    Asura_Phonon *pxPhonon = Asura_Phonon_System::GetPhonon(m_uPhononGuid);





    ASURA_ASSERT(pxPhonon, "Failed to find phonon.\nThis ought to have been resolved at the start of level export.");
    if (pxPhonon != NULL)
    {
        pxPhonon->Activate();
    }
}

// match: 0x00E73970
void Asura_ClientEntity_SoundController::ProcessDeactivationMessage()
{
    Asura_Phonon *pxPhonon = Asura_Phonon_System::GetPhonon(m_uPhononGuid);


    ASURA_ASSERT(pxPhonon, "Failed to find phonon.\nThis ought to have been resolved at the start of level export.");
    if (pxPhonon != NULL)
    {
        pxPhonon->Deactivate();
    }
}

// match: 0x00E73A40
void Asura_ClientEntity_SoundController::ProcessTriggerMessage()
{
    Asura_Phonon *pxPhonon = Asura_Phonon_System::GetPhonon(m_uPhononGuid);


    ASURA_ASSERT(pxPhonon, "Failed to find phonon.\nThis ought to have been resolved at the start of level export.");
    if (pxPhonon != NULL)
    {
        pxPhonon->Trigger();
    }
}



// match: 0x00E73B10
// Asura_ClientEntity_SoundController::Activate
void Asura_ClientEntity_SoundController::Activate(bool bActive)
{
    if (bActive)
    {
        ProcessActivationMessage();
    }
    else
    {
        ProcessDeactivationMessage();
    }
}
// match: 0x00E73B80
// Asura_ClientEntity_SoundController::SetPosition
void Asura_ClientEntity_SoundController::SetPosition(const Asura_Vector_3 &xPos)
{
    Asura_Phonon *pxPhonon = Asura_Phonon_System::GetPhonon(m_uPhononGuid);
    if (pxPhonon != NULL)
    {
        pxPhonon->SetPosition(xPos);
    }
}
