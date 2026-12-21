#include "Entity/PhysicalObject/Asura_Entity_Pickup_Messages.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PickupObject.h"














// match: 0x00E1E370
// Asura_UpdateMsgData_PickupObject::FillPickupObject
void Asura_UpdateMsgData_PickupObject::FillPickupObject(const Asura_ServerEntity_PickupObject *pxPickupObject)
{
    m_uPickupFlags = pxPickupObject->m_uPickupFlags;
}
