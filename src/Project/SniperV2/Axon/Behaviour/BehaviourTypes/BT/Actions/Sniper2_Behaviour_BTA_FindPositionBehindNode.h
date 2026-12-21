#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTA_FindPositionBehindNode: out-of-line functions in Sniper2_Behaviour_BTA_FindPositionBehindNode.cpp (6)
// vtable: 0x019CC270
// pdbx: 0x17329, 72 bytes, vtable 0x019CC270
class Sniper2_Behaviour_BTA_FindPositionBehindNode : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_FindPositionBehindNode(Axon_Project_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    Axon_Project_Brain &GetProjectBrain();
private:
    /* 0x003C */ Axon_Project_Brain &m_xProjectBrain;
    /* 0x0040 */ unsigned int m_uNodeGuid;
    /* 0x0044 */ float m_fDistance;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
