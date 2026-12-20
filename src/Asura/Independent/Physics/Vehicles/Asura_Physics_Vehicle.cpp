#include "Asura_Physics_Vehicle.h"












// data: 0x01BD19C4
unsigned int Asura_Physics_Vehicle::s_uNextGuid = 0;
// data: 0x01BD19C8
Asura_Hashed_List<Asura_Physics_Vehicle> Asura_Physics_Vehicle::s_xVehicleList(2, false);
