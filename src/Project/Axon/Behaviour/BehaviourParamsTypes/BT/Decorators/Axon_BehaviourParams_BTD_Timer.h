#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A215AC
class Axon_BehaviourParams_BTD_Timer : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_Timer(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
























    // match: 0x01870590
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x018705E0
    static const char *GetTypeNameStatic() { return "Timer"; }
    /* 0x0020 */ Axon_MetaValue m_xMaxDuration;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
