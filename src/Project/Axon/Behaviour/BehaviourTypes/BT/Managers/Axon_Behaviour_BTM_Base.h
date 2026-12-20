#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/BT/Axon_Behaviour_BT_Base.h"

class Asura_Chunk_Stream;
class Axon_BehaviourParams;
class Axon_Brain;

// vtable: 0x019D08B8
class Axon_Behaviour_BTM_Base : public Axon_Behaviour_BT_Base {
public:
    enum ExecutionPolicy {
        EXECUTE_ONE = 0,
        EXECUTE_UNTIL_FAILURE = 1,
        EXECUTE_UNTIL_SUCCESS = 2,
        EXECUTE_ALL = 3,
        EXECUTE_CONTINUOUSLY = 4,
        NUM_EXECUTION_POLICIES = 5,
    };
    typedef Axon_Behaviour_BT_Base PARENT;
    // match: 0x014AA470
    Axon_Behaviour_BTM_Base(const unsigned int uBehaviourType, Axon_Brain &xBrain) : PARENT(uBehaviourType, xBrain), m_iExecutionPolicy(EXECUTE_UNTIL_FAILURE) {}
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual Axon_Behaviour::CanRunResult CanRun();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
protected:
    // match: 0x0184CD10
    int GetExecutionPolicy() const { return m_iExecutionPolicy; }
    static const char *s_aszExecutionStrings[5];
private:
    bool ShouldStopCanRunEvaluation(Axon_Behaviour::CanRunResult eChildResult, const bool bMoreChildrenToEvaluate) const;
    /* 0x003C */ int m_iExecutionPolicy;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
