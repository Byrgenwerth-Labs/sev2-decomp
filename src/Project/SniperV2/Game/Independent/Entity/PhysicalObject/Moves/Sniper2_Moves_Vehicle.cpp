#include "Entity/PhysicalObject/Moves/Sniper2_Moves_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ServerVehicle_Truck.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"










// match: 0x015BCF20
Sniper2_Move_Vehicle::Sniper2_Move_Vehicle(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{

}


// match: 0x015BD0D0
bool Sniper2_Move_Vehicle::Start(const Asura_Msg_Move *pxStartMsg)
{
























    bool bRet = PARENT::Start(pxStartMsg);

    return bRet;
}


// match: 0x015BD130
void Sniper2_Move_Vehicle::Finish()
{
    PARENT::Finish();
}
