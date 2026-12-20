#include "Entity/ActorController/Asura_ClientEntity_ActorController.h"
#include "Entity/ActorController/Asura_ServerEntity_ActorController.h"
#include "Core/Asura_HashedList.h"
#include "Network/Asura_Message.h"























// data: 0x01BA61B0
Asura_Hashed_List<Asura_ClientEntity_ActorController> Asura_ClientEntity_ActorController::s_xList(2);

// match: 0x00F3C790
Asura_ClientEntity_ActorController::Asura_ClientEntity_ActorController(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_Entity_Client(usClassification, uGuid), m_uPuppetGuid(999u)
{
    m_fLastUpdateTime = 0.0f;
    s_xList.AddToList(this, true);
}

// match: 0x00F3C900
Asura_ClientEntity_ActorController::~Asura_ClientEntity_ActorController()
{
    s_xList.RemoveFromList(this);
}

// match: 0x00F3C9B0
bool Asura_ClientEntity_ActorController::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL) {
        return false;
    }
    switch (pxMessage->GetMsgID()) {
    case 152: {
        const Asura_Msg_ActorController_ClientUpdate *pxData = static_cast<const Asura_Msg_ActorController_ClientUpdate *>(pxMessage->GetData());
        if (pxData != NULL) {
            pxData->AsuraActorController_ReadFromMessage(this, pxMessage->GetSentTime());
        }
        return true;
    }
    }
    return Asura_Entity::HandleMessage(pxMessage);
}
