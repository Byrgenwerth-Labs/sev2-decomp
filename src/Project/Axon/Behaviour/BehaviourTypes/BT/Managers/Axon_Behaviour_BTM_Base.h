#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/BT/Axon_Behaviour_BT_Base.h"

class Asura_Chunk_Stream;
class Axon_BehaviourParams;
class Axon_Brain;

// pdbx: 0x4DCC, 64 bytes, vtable 0x019D08B8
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
    Axon_Behaviour_BTM_Base(const unsigned int uBehaviourType, Axon_Brain &xBrain);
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
