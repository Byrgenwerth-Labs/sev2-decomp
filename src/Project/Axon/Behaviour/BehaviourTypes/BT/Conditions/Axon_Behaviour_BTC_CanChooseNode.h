#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// vtable: 0x01A17B48
class Axon_Behaviour_BTC_CanChooseNode : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_CanChooseNode(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool DoCheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    bool ChooseNode(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
    /* 0x0044 */ unsigned int m_uCachedResultGuid;
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
protected:





























    // match: 0x01831F70
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext) { return ChooseNode(eContext); }
};
