#include "Entity/PhysicalObject/PhysicsObject/Sniper2_PhysicsObject_Messages.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/PhysicsObject/Sniper2_ServerEntity_PhysicsObject.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"


















// match: 0x01594930
void Sniper2_Message_PhysicsObject_ClientUpdate::FillPhysicsObject(const Sniper2_ServerEntity_PhysicsObject *pxPhysicsObject)
{
    PARENT::FillPhysicalObject(pxPhysicsObject);

    m_bIgnoreForMoves = pxPhysicsObject->IsIgnoredForMoves();
    m_bIgnoreForCover = pxPhysicsObject->IsIgnoredForCover();
    m_bIgnoreForProne = pxPhysicsObject->IsIgnoredForProne();
}


// match: 0x01594A80
bool Sniper2_Message_PhysicsObject_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{

    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_PhysicsObject_ClientUpdate));
        RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x01594C70
void Sniper2_Message_PhysicsObject_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    PARENT::RegisterFields(pxNetMsg);

    Sniper2_Message_PhysicsObject_ClientUpdate xDummy;
    pxNetMsg->RegisterField("m_bIgnoreForMoves", Asura_FieldType_char, reinterpret_cast<unsigned int>(&xDummy.m_bIgnoreForMoves) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_bIgnoreForCover", Asura_FieldType_char, reinterpret_cast<unsigned int>(&xDummy.m_bIgnoreForCover) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_bIgnoreForProne", Asura_FieldType_char, reinterpret_cast<unsigned int>(&xDummy.m_bIgnoreForProne) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
}
