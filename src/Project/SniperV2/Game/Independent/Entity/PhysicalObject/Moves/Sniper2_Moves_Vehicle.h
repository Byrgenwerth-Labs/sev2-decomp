#pragma once

#include "Entity/PhysicalObject/Moves/Asura_Moves.h"

class Asura_Movement_System;
class Asura_Msg_Move;

// pdbx: 0x15C93, 76 bytes, vtable 0x019E6698
class Sniper2_Move_Vehicle : public Asura_Move {
public:
    Sniper2_Move_Vehicle(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Asura_Move PARENT;
};
