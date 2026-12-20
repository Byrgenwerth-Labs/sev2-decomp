#pragma once

#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"

class Sniper2_ClientEntity_PhysicalObject;

// pdbx: 0x16273, 336 bytes, vtable 0x019DE3C8
class Sniper2_PhysicalObjectMovement_System : public Asura_Movement_System {
public:
    typedef Asura_Movement_System PARENT;
    Sniper2_PhysicalObjectMovement_System(Sniper2_ClientEntity_PhysicalObject &xOwner);
    virtual bool IsControlledByAnyPlayer(const unsigned int uGUID) const;
    virtual bool IsControlledByLocalPlayer(const unsigned int uGUID) const;
};
