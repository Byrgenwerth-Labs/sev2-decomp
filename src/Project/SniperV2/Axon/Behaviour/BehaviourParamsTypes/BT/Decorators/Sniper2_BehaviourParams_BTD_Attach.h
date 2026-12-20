#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x019D3A34
class Sniper2_BehaviourParams_BTD_Attach : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Sniper2_BehaviourParams_BTD_Attach(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0020 */ Axon_MetaValue m_xObject;
    /* 0x0040 */ Axon_MetaValue m_xMarker;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};





















// match: 0x014B7390
inline const char *Sniper2_BehaviourParams_BTD_Attach::GetTypeName() const { return GetTypeNameStatic(); }
// match: 0x014B73E0
inline const char *Sniper2_BehaviourParams_BTD_Attach::GetTypeNameStatic() { return "Attach"; }
