#include "Sniper2_Moves_Vehicle.h"















// match: 0x015BCF20
// Sniper2_Move_Vehicle::Sniper2_Move_Vehicle
Sniper2_Move_Vehicle::Sniper2_Move_Vehicle(Asura_Movement_System &xParentSystem)
    : Asura_Move(xParentSystem, Sniper2_Move_Vehicle::GetStaticHash())
{
}

// match: 0x015BD0D0
// Sniper2_Move_Vehicle::Start
bool Sniper2_Move_Vehicle::Start(const Asura_Msg_Move *pxStartMsg)
{
    bool bRet = Asura_Move::Start(pxStartMsg);
    return bRet;
}


























// match: 0x015BD130
// Sniper2_Move_Vehicle::Finish
void Sniper2_Move_Vehicle::Finish()
{
    Asura_Move::Finish();
}
