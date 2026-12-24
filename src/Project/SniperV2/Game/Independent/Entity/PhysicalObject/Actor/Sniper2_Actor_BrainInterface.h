#pragma once

#include "Entity/PhysicalObject/Asura_PhysicalObject_BrainInterface.h"

class Asura_Vector_3;
class Sniper2_ClientEntity_Actor;
class Sniper2_ServerEntity_Actor;
class Sniper2_ServerEntity_Squad_Infantry;

// vtable: 0x019DEA68
// pdbx: 0x24DA9, 28 bytes, vtable 0x019DEA68
class Sniper2_Actor_BrainInterface : public Asura_PhysicalObject_BrainInterface {
public:
    typedef Asura_PhysicalObject_BrainInterface PARENT;
    Sniper2_Actor_BrainInterface(Sniper2_ServerEntity_Actor &xActor);
    virtual void GetLookDirection(Asura_Vector_3 &xDirection) const;
    virtual void SetLookDirection(const Asura_Vector_3 &xDirection);
    virtual void SetLookPosition(const Asura_Vector_3 &xPosition);
    virtual void SetPhysicsObjectType(const int iType);
    // match: 0x01453C10
    Sniper2_ClientEntity_Actor *GetClientActor() const { UpdateClient(); return m_pxClientActor; }
    Sniper2_ServerEntity_Squad_Infantry *GetSquad() const;
    bool IsFlinching() const;









    // match: 0x0144EFC0
    Sniper2_ServerEntity_Actor &GetActor() { return m_xActor; }
    // match: 0x01453D80
    const Sniper2_ServerEntity_Actor &GetActor() const { return m_xActor; }
protected:
    virtual void UpdateClient() const;
    /* 0x0014 */ Sniper2_ServerEntity_Actor &m_xActor;
    /* 0x0018 */ mutable Sniper2_ClientEntity_Actor *m_pxClientActor;
};
