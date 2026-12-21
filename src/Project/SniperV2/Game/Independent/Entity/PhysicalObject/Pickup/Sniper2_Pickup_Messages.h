#pragma once

#include "Entity/PhysicalObject/Asura_Entity_Pickup_Messages.h"
#include "Entity/PhysicalObject/Sniper2_PhysicalObject_Messages.h"

class Asura_NetMsg;
class Sniper2_ServerEntity_Pickup;







































// pdbx: 0x15F77, 64 bytes
class Sniper2_Message_Pickup_ClientUpdate : public Sniper2_Message_PhysicalObject_ClientUpdate {
public:
    typedef Sniper2_Message_PhysicalObject_ClientUpdate PARENT;
    void FillPickup(const Sniper2_ServerEntity_Pickup *pxPickup);
    // match: 0x015CA490
    const Asura_UpdateMsgData_PickupObject &GetAsuraPickupData() const { return m_xAsuraPickupData; }
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x015CB140
    static unsigned char GetNumFields() { return Asura_UpdateMsgData_PickupObject::GetNumFields() + PARENT::GetNumFields(); }
private:
    /* 0x003C */ Asura_UpdateMsgData_PickupObject m_xAsuraPickupData;
};
