#include "Entity/PhysicalObject/Pickup/Sniper2_Pickup_Messages.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ServerEntity_Pickup.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"

// RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance (guess: the macro and its name are ours)
#define SNIPER2_NETMSG_OFFSET(xDummy, xMember) (reinterpret_cast<unsigned int>(&(xDummy).xMember) - reinterpret_cast<unsigned int>(&(xDummy)))













// match: 0x015CAF30
// Sniper2_Message_Pickup_ClientUpdate::FillPickup
void Sniper2_Message_Pickup_ClientUpdate::FillPickup(const Sniper2_ServerEntity_Pickup *pxPickup)
{
    PARENT::FillPhysicalObject(pxPickup);

    m_xAsuraPickupData.FillPickupObject(pxPickup);
}

// match: 0x015CAFD0
// Sniper2_Message_Pickup_ClientUpdate::RegisterFields
bool Sniper2_Message_Pickup_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == ASURA_MSG_CLIENTUPDATE)
    {
        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_Pickup_ClientUpdate));
        RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x015CB1D0
void Sniper2_Message_Pickup_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    PARENT::RegisterFields(pxNetMsg);

    Sniper2_Message_Pickup_ClientUpdate xDummy;

    pxNetMsg->RegisterIntFieldBits("m_xAsuraPickupData.m_uPickupFlags", Asura_FieldType_uint_bits, SNIPER2_NETMSG_OFFSET(xDummy, m_xAsuraPickupData.m_uPickupFlags), 32, 2, 1, Asura_Threshold_AnyChange);
}
