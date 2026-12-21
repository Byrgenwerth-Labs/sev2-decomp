#pragma once

#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
class Asura_Message;
// vtable: 0x01950AC0
// vtable: 0x01950B78
// guess: Asura_ClientEntity_Lift: out-of-line functions in Asura_ClientEntity_Lift.cpp (4)
// pdbx: 0x160E7, 304 bytes
class Asura_ClientEntity_Lift : virtual public Asura_ClientEntity_PhysicalObject {
public:
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    int GetTravellingSoundHandle() const;
    void SetTravellingSoundHandle(int);
    int *GetTravellingSoundHandlePointer();
    int &GetTravellingSoundHandleReference();
protected:
    Asura_ClientEntity_Lift(unsigned short usClassification);
    virtual ~Asura_ClientEntity_Lift();
public:
    typedef Asura_ClientEntity_PhysicalObject PARENT;
private:
    /* 0x0004 */ int m_iTravellingSoundHandle;
};
