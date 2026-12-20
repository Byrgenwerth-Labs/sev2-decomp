#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x7DEF, 44 bytes, vtable 0x01A1CFF0
class Axon_BehaviourParams_BTA_Dbg_OutputToLog : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_Dbg_OutputToLog(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsDebugOnlyNode() const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0020 */ Asura_String m_xString;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
