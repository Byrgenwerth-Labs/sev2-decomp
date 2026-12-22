#pragma once

#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"

class Sniper2_ClientEntity_PhysicalObject;

// vtable: 0x019DE3C8
class Sniper2_PhysicalObjectMovement_System : public Asura_Movement_System {
public:
    typedef Asura_Movement_System PARENT;
    // match: 0x01536590
    Sniper2_PhysicalObjectMovement_System(Sniper2_ClientEntity_PhysicalObject &xOwner)
        : PARENT(xOwner)
    {
    }
    // match: 0x01536630
    virtual bool IsControlledByAnyPlayer(const unsigned int uGUID) const { return false; }
    // match: 0x01536670
    virtual bool IsControlledByLocalPlayer(const unsigned int uGUID) const { return false; }
};
