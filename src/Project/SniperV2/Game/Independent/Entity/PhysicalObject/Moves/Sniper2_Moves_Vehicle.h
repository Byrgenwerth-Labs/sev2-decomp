#pragma once

#include "Entity/PhysicalObject/Moves/Asura_Moves.h"

class Asura_Movement_System;
class Asura_Msg_Move;

// vtable: 0x019E6698
class Sniper2_Move_Vehicle : public Asura_Move {
public:
    Sniper2_Move_Vehicle(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    typedef Asura_Move PARENT;


























    // match: 0x015BCF90
    virtual const char *GetName() const { return "Sniper2_Move_Vehicle"; }
    // match: 0x015BCFD0
    static unsigned int GetStaticHash() { return 0x88DCE25A; }
};
