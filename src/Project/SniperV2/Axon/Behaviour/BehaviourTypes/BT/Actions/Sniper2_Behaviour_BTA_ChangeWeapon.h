#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;
class Axon_Project_Brain;

// vtable: 0x019CBB78
// pdbx: 0x1737A, 64 bytes, vtable 0x019CBB78
class Sniper2_Behaviour_BTA_ChangeWeapon : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_ChangeWeapon(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    Axon_Project_Brain &GetProjectBrain() const;
    bool DoChangeWeapon() const;
    /* 0x003C */ int m_iChangeWeaponToType;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};














// match: 0x01485760
inline Axon_Project_Brain &Sniper2_Behaviour_BTA_ChangeWeapon::GetProjectBrain() const { return static_cast<Axon_Project_Brain &>(GetBrain()); }
