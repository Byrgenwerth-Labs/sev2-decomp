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
    Sniper2_ServerEntity_Actor &GetActor();
    const Sniper2_ServerEntity_Actor &GetActor() const;
    Sniper2_ClientEntity_Actor *GetClientActor() const;
    Sniper2_ServerEntity_Squad_Infantry *GetSquad() const;
    bool IsFlinching() const;
protected:
    virtual void UpdateClient() const;
    /* 0x0014 */ Sniper2_ServerEntity_Actor &m_xActor;
    /* 0x0018 */ mutable Sniper2_ClientEntity_Actor *m_pxClientActor;
};

// match: 0x0144EFC0
inline Sniper2_ServerEntity_Actor &Sniper2_Actor_BrainInterface::GetActor() { return m_xActor; }
// match: 0x01453D80
inline const Sniper2_ServerEntity_Actor &Sniper2_Actor_BrainInterface::GetActor() const { return m_xActor; }
// match: 0x01453C10
inline Sniper2_ClientEntity_Actor *Sniper2_Actor_BrainInterface::GetClientActor() const { UpdateClient(); return m_pxClientActor; }
