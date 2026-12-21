#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;
class Sniper2_InventoryItem_Projectile;

// guess: Sniper2_Behaviour_BTA_ThrowGrenade: out-of-line functions in Sniper2_Behaviour_BTA_ThrowGrenade.cpp (12)
// pdbx: 0x170B5, 76 bytes, vtable 0x019CE5D8
class Sniper2_Behaviour_BTA_ThrowGrenade : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_ThrowGrenade(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual bool CanTerminate() const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    unsigned int GetCurrentGrenadeCount();
    bool UpdatePointers();
    Axon_Project_Brain &GetProjectBrain();
    const Axon_Project_Brain &GetProjectBrain() const;
    /* 0x003C */ Sniper2_InventoryItem_Projectile *m_pxGrenade;
    /* 0x0040 */ bool m_bCanTerminate;
    /* 0x0041 */ bool m_bGrenadeThrowRequested;
    /* 0x0044 */ float m_fTimer;
    /* 0x0048 */ bool m_bTimerSet;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
