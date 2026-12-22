#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_MoveData_Animation.h"
class Asura_Vector_3;
class Sniper2_ClientEntity_Actor;
// vtable: 0x019E24E4
class Sniper2_Actor_Movement_System : public Asura_Movement_System {
public:
    typedef Asura_Movement_System PARENT;
    Sniper2_Actor_Movement_System(Sniper2_ClientEntity_Actor &xOwner);
    // match: 0x015683F0
    Sniper2_ClientEntity_Actor &GetActorOwner() { return m_xOwner; }
    // match: 0x015A4A90
    const Sniper2_ClientEntity_Actor &GetActorOwner() const { return m_xOwner; }
    virtual bool IsControlledByAnyPlayer(const unsigned int uGUID) const;
    virtual bool IsControlledByLocalPlayer(const unsigned int uGUID) const;
    bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const;
    const Sniper2_Actor_AnimStateData *GetCurrentAnimStateOverride() const;
    bool ShouldResetBlendedMovementTimer() const;
    void HandleAnimFlags(unsigned int uAllAnimsFlags);
    void RequestMoveFinish();
    static void ShutdownPrimeSearchMoves();
private:
    /* 0x0150 */ Sniper2_ClientEntity_Actor &m_xOwner;
};
