#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTA_ReloadWeapon: out-of-line functions in Sniper2_Behaviour_BTA_ReloadWeapon.cpp (11)
// pdbx: 0x17174, 68 bytes, vtable 0x019CD808
class Sniper2_Behaviour_BTA_ReloadWeapon : public Axon_Behaviour_BTA_Base {
public:
    enum ReloadUpdateState {
        UNSET = 0,
        RELOAD = 1,
        RELOADING = 2,
        RELOADED = 3,
    };
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_ReloadWeapon(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual bool Activate();
    virtual bool CanTerminate() const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    void RequestReload();
    Axon_Project_Brain &GetProjectBrain();
    const Axon_Project_Brain &GetProjectBrain() const;
    /* 0x003C */ Sniper2_Behaviour_BTA_ReloadWeapon::ReloadUpdateState m_eUpdateState;
    /* 0x0040 */ bool m_bReloaded;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
