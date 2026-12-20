#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Blackboard;
class Asura_Chunk_Stream;

// pdbx: 0x7446, 36 bytes, vtable 0x01A207DC
class Axon_BehaviourParams_BTD_Blackboard : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_Blackboard(const unsigned int uBehaviourType);
    virtual ~Axon_BehaviourParams_BTD_Blackboard();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0020 */ Asura_Blackboard *m_pxBlackboard;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
