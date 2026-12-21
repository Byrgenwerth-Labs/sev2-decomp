#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_LookAt.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
class Asura_Chunk_Stream;
class Asura_Vector_3;
class Axon_Brain;
class Axon_Project_Brain;











// vtable: 0x019CCA08
// pdbx: 0x24E0E, 108 bytes, vtable 0x019CCA08
class Sniper2_Behaviour_BTA_LookAt : public Axon_Behaviour_BTA_LookAt {
public:
    typedef Axon_Behaviour_BTA_LookAt PARENT;
    Sniper2_Behaviour_BTA_LookAt(Axon_Brain &xBrain);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PerFrameUpdate(const float fTimeslice);
    bool TestLookAtPositionForProximity(Asura_Vector_3 &xLookAtPosition);

    // match: 0x0148C180
    // Sniper2_Behaviour_BTA_LookAt::GetProjectBrain
    Axon_Project_Brain &GetProjectBrain() { return static_cast<Axon_Project_Brain &>(GetBrain()); }
    /* 0x0050 */ Asura_Vector_3 m_xCachedPosition;
    /* 0x005C */ Asura_Vector_3 m_xProjectedPosition;
    /* 0x0068 */ bool m_bPositionTooClose;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1000;
};
