#include "Entity/ActorController/Asura_ServerEntity_ActorController.h"
#include "Entity/ActorController/Asura_ClientEntity_ActorController.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_String.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Asura_EntityClass_Registry.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_NetMsg.h"

























// data: 0x01BA61D4
Asura_Hashed_List<Asura_ServerEntity_ActorController> Asura_ServerEntity_ActorController::s_xList(4);
Asura_HashTable<Asura_ServerEntity_ActorController> Asura_ServerEntity_ActorController::s_xControllersByPuppet(16);


// match: 0x00F3D350
Asura_ServerEntity_ActorController::Asura_ServerEntity_ActorController(unsigned short usClassification, unsigned int uGuid) : Asura_Entity_Server(usClassification, uGuid), m_uPuppetGuid(999u)
{
    s_xList.AddToList(this, true);
}
// match: 0x00F3D540
Asura_ServerEntity_ActorController::~Asura_ServerEntity_ActorController()
{
    s_xList.RemoveFromList(this);

    if (m_uPuppetGuid != 999u)
    {
        s_xControllersByPuppet.RemoveObjectByHashID(GetHashID());
    }
}
// match: 0x00F3D630
void Asura_ServerEntity_ActorController::MakeClientUpdateMessage()
{


    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Asura_Msg_ActorController_ClientUpdate), GetClassification(), NULL);
    if (pxMsg != NULL)
    {
        Asura_Msg_ActorController_ClientUpdate *pxData = static_cast<Asura_Msg_ActorController_ClientUpdate *>(pxMsg->GetData());
        pxData->AsuraActorController_WriteToMessage(this);

        Send(pxMsg, 2u);
    }
}
// match: 0x00F3D6E0
bool Asura_ServerEntity_ActorController::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL)
    {
        return false;
    }

    if (ShouldForwardMessageToPuppet(pxMessage))
    {
        Asura_Network::Forward(pxMessage, GetPuppetGuid(), 999u, false, true);
        return true;
    }

    return PARENT::HandleMessage(pxMessage);
}

// match: 0x00F3D7A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_ServerEntity_ActorController::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty)
    {
    case 0xC49CE204:
    {

        return PARENT::GetProperty(uProperty, xValue, xAdditionalData);
    }

    case 0x204B76EF:
    {
        const Asura_Entity_Server *pxPuppet = GetPuppet();
        if (pxPuppet != NULL) {

            xValue = Asura_GuidAndUserData(pxPuppet->GetGuid(), pxPuppet->GetClassification());

        } else {

            xValue = Asura_GuidAndUserData(999u, AsuraEntityClass_PhysicalObject);
        }
        return true;
    }

    default:
    {



        const Asura_Entity_Server *pxPuppet = GetPuppet();
        if (pxPuppet != NULL)
        {
            return pxPuppet->GetProperty(uProperty, xValue, xAdditionalData);
        }
        break;
    }
    }
    return false;
}


// match: 0x00F3D950
bool Asura_ServerEntity_ActorController::SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData)
{
    Asura_Entity_Server *pxPuppet = GetPuppet();
    if (pxPuppet != NULL) {

        return pxPuppet->SetProperty(uProperty, xValueToSet, xAdditionalData);

    } else {

        return false;
    }
}

// match: 0x00F3D9E0
void Asura_ServerEntity_ActorController::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    PARENT::EnumerateProperties(xEnumerator);





    xEnumerator.Enumerate(0x204B76EF, Asura_GuidAndUserData(999u, AsuraEntityClass_PhysicalObject), 3u, 1u, "Puppet", "The object created by this controller at run-time.");



    const Asura_EntityClass_Registration_Server *pxItem = Asura_EntityClass_Registry::GetServerRegistration(AsuraEntityClass_PhysicalObject);
    if (pxItem != NULL)
    {



        Asura_Entity *pxEntity = pxItem->CreateServer(999u);

        if (pxEntity != NULL)
        {
            Asura_ServerEntity_PhysicalObject *pxPhyObj = Asura_ServerEntity_PhysicalObject::FindEntity(pxEntity->GetGuid());
            if (pxPhyObj != NULL)
            {
                pxPhyObj->CreateAndInitialiseBrain();
            }

            pxEntity->EnumerateProperties(xEnumerator);
            pxEntity->SetAsDestroyed();
        }
    }
}

// match: 0x00F3DBA0
void Asura_ServerEntity_ActorController::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion;
    xStream >> uChunkVersion;

    if (uChunkVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERT(false, "Asura_ServerEntity_ActorController::ReadFromChunkStream - bad chunk version");
        return;
    }

    PARENT::ReadFromChunkStream(xStream);



    xStream >> m_uPuppetGuid;
}
// match: 0x00F3DCD0
void Asura_ServerEntity_ActorController::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uPuppetGuid;
}
// match: 0x00F3DD50
void Asura_ServerEntity_ActorController::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();







    if (!s_xControllersByPuppet.FindObjectByHashID(GetHashID()))
    {
        unsigned int uCopy = m_uPuppetGuid;
        m_uPuppetGuid = 999u;
        ChangePuppetGuid(uCopy);
    }
}
// match: 0x00F3DE00
bool Asura_ServerEntity_ActorController::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return (usClassification == AsuraEntityClass_ActorController) ? true : PARENT::IsBaseOrDerivativeOf(usClassification);
}
// match: 0x00F3DE80
void Asura_ServerEntity_ActorController::ChangePuppetGuid(const unsigned int uGuid)
{
    if (m_uPuppetGuid != 999u)
    {
        s_xControllersByPuppet.RemoveObjectByHashID(GetHashID());
    }

    m_uPuppetGuid = uGuid;

    if (m_uPuppetGuid != 999u)
    {

        ASURA_ASSERT(!s_xControllersByPuppet.FindObjectByHashID( uGuid ), "Asura_ServerEntity_ActorController::ChangePuppetGuid - puppet already being controlled");
        s_xControllersByPuppet.AddObject(this);
    }
}
// match: 0x00F3DF90
Asura_Entity *Asura_ServerEntity_ActorController::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_ActorController(AsuraEntityClass_ActorController, uGuid);
}




































// match: 0x00F3E040
bool Asura_ServerEntity_ActorController::ShouldForwardMessageToPuppet(const Asura_Message *pxMessage) const
{
    switch (pxMessage->GetMsgID())
    {
    case ASURA_MSG_AXON_CREATE_GOAL:
    case ASURA_MSG_AXON_SET_PAUSED:
    case ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE:
    case ASURA_MSG_AXON_GS2_ANIM_SEQUENCE_DATA:
    case ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE:
    case ASURA_MSG_AXON_GS2_SET_NODE_PARAMS:
    case ASURA_MSGID_TELEPORT_ENTITY:
    case ASURA_MSG_AXON_GS2_TAKE_LINK:
    case ASURA_MSG_AXON_GS2_LEAVE_NODE:
    case ASURA_MSG_AXON_GS2_EXIT_GAMESCENE:
    case ASURA_MSG_AXON_GS2_SET_LINK_WEIGHT:
    case ASURA_MSG_AXON_GS2_ANIM_CHANGE:
    case ASURA_MSG_AXON_GS2_USE_NODE:
    case ASURA_MSG_ATTACHMENT_CREATE:
    case ASURA_MSG_ATTACHMENT_DESTROY:
    case ASURA_MSG_ATTACHMENT_DETACH:
    case ASURA_MSG_ATTACHMENT_HIDE:
    case ASURA_MSG_ATTACHMENT_UNHIDE:
    case ASURA_MSG_ATTACHMENT_CONTAINER_CHANGESTATE:
    case ASURA_MSG_AXON_GS2_ATTRACTOR_PULSE:
    case ASURA_MSG_AXON_GS2_ATTRACTOR_CANCEL:

        return true;

    default:

        return false;
    }
}







// match: 0x00F3E1B0
bool Asura_Msg_ActorController_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    ASURA_ASSERT(usMsgID == ASURA_MSG_CLIENTUPDATE, "Asura_Msg_ActorController_ClientUpdate::RegisterFields - wrong msg ID");
    ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "Asura_Msg_ActorController_ClientUpdate::RegisterFields - already exists");

    if (usMsgID == ASURA_MSG_CLIENTUPDATE)
    {
        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, GetNumFields(), sizeof(Asura_Msg_ActorController_ClientUpdate));
        RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x00F3E3A0
void Asura_Msg_ActorController_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Asura_Msg_ActorController_ClientUpdate xDummy;
    pxNetMsg->RegisterField("m_uPuppetGuid", Asura_FieldType_Guid, reinterpret_cast<unsigned int>(&xDummy.m_uPuppetGuid) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
}

// match: 0x00F3E450
void Asura_Msg_ActorController_ClientUpdate::AsuraActorController_WriteToMessage(const Asura_ServerEntity_ActorController *pxController)
{
    m_uPuppetGuid = pxController->GetPuppetGuid();
}
// match: 0x00F3E4B0
void Asura_Msg_ActorController_ClientUpdate::AsuraActorController_ReadFromMessage(Asura_ClientEntity_ActorController *pxController, const float fSentTime) const
{
    if (fSentTime > pxController->GetLastUpdateTime())
    {
        pxController->SetLastUpdateTime(fSentTime);
        pxController->ChangePuppetGuid(m_uPuppetGuid);
    }
}
