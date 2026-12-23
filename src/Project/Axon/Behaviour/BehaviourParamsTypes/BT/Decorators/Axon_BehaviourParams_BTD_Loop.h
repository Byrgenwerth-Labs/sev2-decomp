#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

// guess: Axon_BT_DecoratorLoopMode and Axon_BT_DecoratorExitMode: their type records directly precede this class,
// which has m_iLoopMode and m_iExitMode
// pdbx: 0x7408, 4 bytes
enum Axon_BT_DecoratorLoopMode {
    AXON_BT_DLM_NUM_TIMES = 0,
    AXON_BT_DLM_MAX_DURATION = 1,
    AXON_BT_DLM_END_ENUM = 2,
};

// pdbx: 0x740A, 4 bytes
enum Axon_BT_DecoratorExitMode {
    AXON_BT_DEM_EXIT_ON_FAILURE = 0,
    AXON_BT_DEM_EXIT_ON_SUCCESS = 1,
    AXON_BT_DEM_EXIT_ON_NEITHER = 2,
    AXON_BT_DEM_END_ENUM = 3,
};

// vtable: 0x01A20DE0
class Axon_BehaviourParams_BTD_Loop : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_Loop(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x0186D980
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0186D9D0
    static const char *GetTypeNameStatic() { return "Loop"; }
    /* 0x0020 */ int m_iLoopMode;
    /* 0x0024 */ int m_iExitMode;
    /* 0x0028 */ int m_iNumLoops;
    /* 0x002C */ float m_fDuration;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
