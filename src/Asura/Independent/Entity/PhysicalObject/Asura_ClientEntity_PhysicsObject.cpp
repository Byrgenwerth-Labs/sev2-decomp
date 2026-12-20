#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicsObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicsObject.h"
#include "Network/Asura_Message.h"
#include "Animation/Asura_Animation_System.h"






















// match: 0x00E1A060
// Asura_ClientEntity_PhysicsObject::Asura_ClientEntity_PhysicsObject
Asura_ClientEntity_PhysicsObject::Asura_ClientEntity_PhysicsObject(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED)
    , Asura_ClientEntity_PhysicalObject(usClassification)
{
}
// match: 0x00E1A170
// Asura_ClientEntity_PhysicsObject::HandleMessage
bool Asura_ClientEntity_PhysicsObject::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID()) {
    case ASURA_MSG_CLIENTUPDATE:
        {

            const Asura_MsgData_PhysicsObject_ClientUpdate *pxMsgData = static_cast<const Asura_MsgData_PhysicsObject_ClientUpdate *>(pxMsg->GetData());
            ProcessClientUpdate(pxMsgData, pxMsg->GetSentTime(), true, ASURA_MSG_CLIENTUPDATE);
            return true;
        }
    default:
        break;
    }



    return false;
}
// match: 0x00E1A230
// Asura_ClientEntity_PhysicsObject::Update
void Asura_ClientEntity_PhysicsObject::Update()
{

}
