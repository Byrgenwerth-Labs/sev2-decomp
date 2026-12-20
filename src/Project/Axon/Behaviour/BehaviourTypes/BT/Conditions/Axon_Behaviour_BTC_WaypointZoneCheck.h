#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// pdbx: 0x4C81, 76 bytes, vtable 0x01A19C98
class Axon_Behaviour_BTC_WaypointZoneCheck : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_WaypointZoneCheck(Axon_Brain &xBrain);
    virtual ~Axon_Behaviour_BTC_WaypointZoneCheck();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool CheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
private:
    /* 0x0044 */ unsigned int m_uFromPositionNearestWPID;
    /* 0x0048 */ unsigned int m_uToPositionNearestWPID;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
