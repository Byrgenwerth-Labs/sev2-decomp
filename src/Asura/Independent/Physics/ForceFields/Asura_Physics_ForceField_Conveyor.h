#pragma once

#include "Physics/ForceFields/Asura_Physics_ForceField.h"

class Asura_AVector3;
class Asura_OBB;

// pdbx: 0x1CE25, 112 bytes, vtable 0x01995988
class Asura_Physics_ForceField_Conveyor : public Asura_Physics_ForceField {
public:
    Asura_Physics_ForceField_Conveyor(const Asura_AVector3 &xVelocity, const Asura_OBB &xVolume);
    // match: 0x0113AB50
    // Asura_Physics_ForceField_Conveyor::~Asura_Physics_ForceField_Conveyor
    virtual ~Asura_Physics_ForceField_Conveyor() {}
    virtual void Update();
    virtual void DebugRender();
    const Asura_OBB &GetOBB() const;
    const Asura_AVector3 &GetVelocity() const;
    void SetOBB(const Asura_OBB &xVolume);
    void SetVelocity(const Asura_AVector3 &xVelocity);
protected:
    /* 0x0010 */ Asura_OBB m_xOBB;
    /* 0x0060 */ Asura_AVector3 m_xVelocity;
};
