#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTA_SelectEmergePoint: out-of-line functions in Sniper2_Behaviour_BTA_SelectEmergePoint.cpp (8)
// pdbx: 0x17147, 112 bytes, vtable 0x019CDBA0
class Sniper2_Behaviour_BTA_SelectEmergePoint : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_SelectEmergePoint(Axon_Project_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    Axon_Project_Brain &GetProjectBrain();
private:
    /* 0x003C */ Axon_Project_Brain &m_xProjectBrain;
    /* 0x0040 */ Asura_Vector_3 m_xThreatPosition;
    /* 0x004C */ unsigned int m_uCoverNodeGuid;
    /* 0x0050 */ Asura_Vector_3 m_xEmergePosition;
    /* 0x005C */ Asura_Quat m_xEmergeOrientation;
    /* 0x006C */ bool m_bHasThreatPos;
    bool SelectEmergePoint();
    bool CalculateAnimsToUse();
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
