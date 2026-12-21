#pragma once

#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
class Asura_Message;
// vtable: 0x01951738
// vtable: 0x019517F0
// guess: Asura_ClientEntity_PhysicsObject: out-of-line functions in Asura_ClientEntity_PhysicsObject.cpp (3)
// pdbx: 0x11A2B, 300 bytes
class Asura_ClientEntity_PhysicsObject : virtual public Asura_ClientEntity_PhysicalObject {
public:
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
protected:
    Asura_ClientEntity_PhysicsObject(unsigned short usClassification);
public:
    typedef Asura_ClientEntity_PhysicalObject PARENT;
};
